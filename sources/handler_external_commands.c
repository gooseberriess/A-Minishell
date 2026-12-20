#include<limits.h>

#include "minishell.h"
#include "app_strings.h"
#include "helpers.h"

#define MAX_EXPECTED_PATHS 1000

// This function converts all the paths in the $PATH variable into a list of paths.
static int tokenize_paths(const char *path, char *tokenized_paths[100])
{
    int idx_path = 0;
    int tmp_tokpath_idx = 0;
    char temp_tokenized_path[PATH_MAX] = {0};
    int tokenized_paths_count = 0;

    // Loop through the path as along as the NULL character is not encountered and also
    // the tokenized_paths_count is less than MAX_EXPECTED_PATHS
    while (path[idx_path]!='\0' && tokenized_paths_count< MAX_EXPECTED_PATHS)
    {
        // If a character in path is ':' then:
        if (path[idx_path]==':')
        {
            temp_tokenized_path[tmp_tokpath_idx] = '\0'; // Set the last index of temp_tokenized_path to '\0'.
            // Allocate space in the heap which equals the length of temp_tokenized_path and copy
            // the contents of temp_tokenized_path to that location. Then, pass the pointer to the first
            // character of that location to tokenized_paths[tokenized_paths_count].
            tokenized_paths[tokenized_paths_count] = strdup(temp_tokenized_path);

            // Set the memory location temp_tokenized_path to zeroes.
            memset(temp_tokenized_path,0,PATH_MAX);

            // Reset the tmp_tokpath_idx to zero.
            tmp_tokpath_idx = 0;

            // Increment tokenized_paths_count by 1.
            ++tokenized_paths_count;
        }
        else
        {
            if (tmp_tokpath_idx<PATH_MAX)
            {
                temp_tokenized_path[tmp_tokpath_idx] = path[idx_path]; // Copy the contents of path to temp_tokenized_path.
                tmp_tokpath_idx++; // Increment tmp_tokpath_idx by 1.
            }
        }
        idx_path++; // Increment idx_path by 1.
    }

    if (tmp_tokpath_idx > 0 && tokenized_paths_count < MAX_EXPECTED_PATHS)
    {
        temp_tokenized_path[tmp_tokpath_idx] = '\0'; // Set the last index of temp_tokenized_path to NULL character.
        tokenized_paths[tokenized_paths_count] = strdup(temp_tokenized_path);
        tokenized_paths_count++;
    }

    tokenized_paths[tokenized_paths_count] = nullptr;

    return tokenized_paths_count;
}

// Check if an external command that the user has provided is actually existent.
_Bool is_external_command(const char *input)
{
    char *path = getenv("PATH");
    if (path == nullptr)
    {
        FATAL_ERROR(ERR_UNABLE_TO_READ_ENV_PATH);
    }

    // This portion of this function will ensure that only the first word of input is retrieved.
    int idx_of_space = strcspn(input," "); // Find the index of space in the input
    char transformed_input[idx_of_space]; // Create a character array whose size is the index of input.
    strncpy(transformed_input,input,idx_of_space); // Copy the part of input upto idx_of_space to transformed input.

    char *tokenized_paths[100];
    char tmp_path[PATH_MAX] = {0};
    tokenize_paths(path,tokenized_paths);

    for (int i=0;tokenized_paths[i]!=nullptr;i++)
    {
        // Combine the first word of the input with the full path from the tokenized_paths.
        snprintf(tmp_path,PATH_MAX,"%s/%s",tokenized_paths[i],transformed_input);
        if (access(tmp_path,X_OK)==0)
        {
            clear_tokenized_strings(tokenized_paths,100);
            return true;
        }
    }

    clear_tokenized_strings(tokenized_paths,100);
    return false;
}

static int build_arguments_from_string(const char *cmd_str,char *arguments[MAX_ARGS]) {
    // Allocate space for the array of pointers (plus 1 for the final Nullptr)
    //char **arguments = malloc((MAX_ARGS + 1) * sizeof(char *));
    //if (!arguments)
        //return nullptr;

    // Duplicate the source string so modify safely in memory
    char *cmd_copy = strdup(cmd_str);
    if (!cmd_copy) {
        free(arguments);
        return -1;
    }

    int argc = 0;
    char *p = cmd_copy;

    // Scan the string character by character
    while (*p && argc < MAX_ARGS) {
        // Skip leading whitespace spaces or tabs
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;

        if (*p == '"') {
            // Handling Quoted Argument
            p++; // Move past the opening quote
            arguments[argc++] = p; // Mark the start of the argument

            // Find the closing quote
            while (*p && *p != '"') p++;
            if (*p == '"') {
                *p = '\0'; // Replace closing quote with null-terminator to seal this argument
                p++;       // Move character pointer forward
            }
        } else {
            // Handling Space-Separated Arguments
            arguments[argc++] = p; // Mark the start of the argument

            // Find the next space or tab
            while (*p && *p != ' ' && *p != '\t') p++;
            if (*p) {
                *p = '\0'; // Replace space with null-terminator to seal this argument
                p++;       // Move character pointer forward
            }
        }
    }

    // Finish the arguments with nullptr.
    arguments[argc] = nullptr;

    return argc;
}

_Bool handler_external_commands(ShellState *state, const char *input)
{
    char *args[MAX_ARGS];
    char *tokenized_paths[100];
    char *path = getenv("PATH");
    int return_status = 0;


    build_arguments_from_string(input,args); // Retrieve all the arguments from the 'input'. It also consists binary name.
    tokenize_paths(path,tokenized_paths);

    pid_t pid = fork(); // Create a fork.

    // If this is run in the forked process, execute the following:
    if (pid==0)
    {
        char tmp_path[PATH_MAX] = {0};

        // Check for the external command's binary in all paths in $PATH. If it is available in any of those paths,
        // then execute the mathcing binary in that path.
        for (int i=0;tokenized_paths[i]!=nullptr && i<MAX_ARGS;i++)
        {
            snprintf(tmp_path,PATH_MAX,"%s/%s",tokenized_paths[i],args[0]);
            if (access(tmp_path,X_OK)==0)
            {
                execv(tmp_path,args); // Execute the binary.
            }
        }

        // If the command couldn't be executed simply exit the forked process by showing an error message.
        FATAL_ERROR(ERR_UNABLE_TO_EXECUTE_EXTERNAL_COMMAND);

    }

    // If the fork did not work, the exit the shell with an error.
    if (pid<0)
    {
        FATAL_ERROR(ERR_FORK_ERROR);
    }

    state->pid_child_process = pid; // Set the child process pid to the value of the child process's pid.

    waitpid(pid,&return_status,WUNTRACED); // Wait for the forked process to return and also record its exit status.

    if (WIFSTOPPED(return_status))
    {
        state->last_command_status = STOPPED_BY_USER;
        printf("Command stopped (PID = %d)",pid);
    }

    if (WIFSIGNALED(return_status))
    {
        state->last_command_status = TERMINATED_BY_USER;
        printf("\n");
    }

    if (WIFEXITED(return_status))
    {
        state->last_command_status = WEXITSTATUS(return_status);
    }

    state->pid_child_process = 0; // Reset the value of child process pid to 0 because there is no child process running.
    // Clear all the strings that were tokenized.
    clear_tokenized_strings(tokenized_paths,MAX_ARGS);


    return true;
}

_Bool handler_binary(ShellState *state, const char *input)
{
    char *tokenized_arguments[MAX_ARGS];
    int return_status = 0;
    build_arguments_from_string(input,tokenized_arguments);

    if (access(tokenized_arguments[0],X_OK)!=0)
    {
        printf("The path '%s' does not exist.",tokenized_arguments[0]);
    }

    pid_t pid = fork();

    if (pid==0)
    {
        execv(tokenized_arguments[0],tokenized_arguments);
        FATAL_ERROR(ERR_UNABLE_TO_EXECUTE_BINARY);
    }

    if (pid<0)
    {
        FATAL_ERROR(ERR_FORK_ERROR);
    }

    state->pid_child_process = pid; // Set the child process pid's value to the pid of the child process currently being run.
    waitpid(pid,&return_status,WUNTRACED);

    if (WIFSTOPPED(return_status))
    {
        state->last_command_status = STOPPED_BY_USER;
        printf("Process with pid :%d is stopped.",pid);
    }

    if (WIFSIGNALED(return_status))
    {
        state->last_command_status = TERMINATED_BY_USER;
        printf("\n");
    }

    if (WIFEXITED(return_status))
    {
        state->last_command_status = WEXITSTATUS(return_status);
    }

    state->pid_child_process = 0; // Reset the child process pid to 0 because there is no child process running.
    fflush(stdout);

    return true;
}
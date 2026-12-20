#include <limits.h>

#include "minishell.h"
#include "app_strings.h"
#include "builtin_commands.h"
#include "helpers.h"

static _Bool intercept_query_of_special_variables(ShellState *state,Variable **variable,const char *variable_name)
{

    // If the user provides the variable '$', get the last program's exit status.
    if (strlen(variable_name)==0)
    {
        // Allocate the memory.
        *variable = calloc(1,sizeof(variable));
        if (*variable==nullptr)
        {
            FATAL_ERROR(ERR_MEM_ISSUE);
        }

        strcpy((*variable)->lhs,""); // Assign the lhs as "".
        sprintf((*variable)->rhs,"%d",state->last_command_status); // Assign the rhs as last_command_status.
        (*variable)->temporary_variable = true; // Set temporary_variable as true because this variable is temporary.
        return true;
    }

    // If the user provides the variable as '$$', then find the pid of the minishell and return it.
    if (strlen(variable_name)==1 && variable_name[0]=='$')
    {
        // Allocate the memory.
        *variable = calloc(1,sizeof(variable));
        if (*variable==nullptr)
        {
            FATAL_ERROR(ERR_MEM_ISSUE);
        }
        pid_t pid = getpid(); // Get the pid of minishell.
        strcpy((*variable)->lhs,"$"); // Assign the lhs to "$".
        snprintf((*variable)->rhs,sizeof(pid),"%d",pid); // Assign the rhs as the pid.
        (*variable)->temporary_variable = true; // Set the temporary_variable as true because this variable is temporary.
        return true;
    }

    // If the user provides the variable $SHELL, return the path of the minishell.
    if (strlen(variable_name)>1 && strcmp(variable_name,"SHELL")==0)
    {
        *variable = calloc(1,sizeof(Variable));
        if (variable==nullptr)
        {
            FATAL_ERROR(ERR_MEM_ISSUE);
        }

        strcpy((*variable)->lhs,"SHELL");
        get_current_program_path((*variable)->rhs);
        (*variable)->temporary_variable = true;

        return true;
    }

    return false;
}
void display_informational_message(char *message)
{
    printf("%s",message);
}

void amend_environment_variables(ShellState *state,Variable env_var)
{

    Variable *env_var_temp = nullptr;

    // Check if the number of environment variables is zero. If it is zero, then there is no environment variables currently,
    // so add the currently parsed one to this array (and also this will become the first one in the list).
    if (state->env_count==0)
    {
        env_var_temp = calloc(1,sizeof(Variable)); // Allocate space.
        if (env_var_temp==nullptr)
        {
            ERROR(ERR_MEM_ISSUE);
        }

        strcpy(env_var_temp->lhs,env_var.lhs); // Copy the parsed lhs to the one in the list.
        strcpy(env_var_temp->rhs,env_var.rhs); // Copy the parsed rhs to the one in the list.
        env_var_temp->temporary_variable = false; // Set the temporary variable to 'false' because this is not a temporary variable.

        state->environment_variables = env_var_temp; // Make it part of the shell state.
        state->env_count++; // Increment the environment variables count.

        return;
    }

    // If this portion is executed, it means there is already environment variables in the shell state.

    /*
     * For UPDATING existing environment variables.
     */

    for (int i=0;i<state->env_count;i++)
    {
        env_var_temp = state->environment_variables+i;
        if (strcmp(env_var_temp->lhs,env_var.lhs)==0)
        {
            strcpy(env_var_temp->rhs, env_var.rhs);
            return;
        }
    }

    /*
     * For ADDING new environment variables.
     */

    // Since there are already environment variables, we must resize the existing list.
    env_var_temp = realloc(state->environment_variables,(state->env_count+2)*sizeof(Variable));

    if (env_var_temp==nullptr)
    {
        FATAL_ERROR(ERR_MEM_ISSUE);
    }

    memset((env_var_temp+state->env_count)->lhs,'\0',LHS_LENGTH); // Clear the existing memory.
    memset((env_var_temp+state->env_count)->rhs,'\0',RHS_LENGTH); // Clear the existing memory.
    strcpy((env_var_temp+state->env_count)->lhs,env_var.lhs); // Copy the parsed lhs to the one in the list.
    strcpy((env_var_temp+state->env_count)->rhs,env_var.rhs); // Copy the parsed rhs to the one in the list.
    (env_var_temp + state->env_count)->temporary_variable = false; // Set the temporary variable to 'false' because it is not a temporary variable.

    state->environment_variables = env_var_temp; // Make it a part of the environment variables list in the shell state.
    state->env_count++; // Increment the count of the environment variables.
}

void display_error_message(char *message,_Bool quit)
{
    if (quit)
    {
        printf("FATAL ERROR: %s",message);
        exit(-1);
    }

    printf("%s",message);
}

void clear_terminal_screen()
{
    printf("\e[2J\e[H");
    fflush(stdout);
}

void print_exit_text()
{
    printf("\n");
    printf(SUCCESS_EXIT_MESSAGE "\n");
    getchar();
}

void set_shell_prompt(ShellState *state,char *prompt)
{
    if (state==nullptr)
    {
        ERROR(ERR_SHELL_NOT_INITIALIZED);
        return;
    }

    size_t len = strlen(prompt);

    state->prompt = calloc(len+1, sizeof(char));
    strcpy(state->prompt,prompt);
}

void get_environment_variable(ShellState *state,Variable **variable,const char *variable_name)
{
    // If state is nullptr then return this function with the *variable assigned with nullptr.
    if (state==nullptr)
    {
        *variable=nullptr;
        return;
    }

    if (intercept_query_of_special_variables(state,variable,variable_name))
    {
        return;
    }

    // If the state's environment variable count is less than or equal to 0, then return this function with *variable assigned nullptr.
    if (state->env_count<=0)
    {
        *variable=nullptr;
        return;
    }

    // Search the environment variables for matching name with variable_name. If it is found, return a pointer to that in *variable.
    for (int i=0;i<state->env_count;i++)
    {
        if (strcmp((state->environment_variables+i)->lhs,variable_name)==0)
        {
            *variable = (state->environment_variables)+i;
            return;
        }
    }

    // If the variable being searched for is not found, assign *variable with nullptr.
    *variable = nullptr;
}

_Bool is_builtin_command(const char *command)
{
    char command_name[strlen(command)+1];
    size_t i = 0;

    for (i=0;(command[i]!='\0' && command[i]!=' ');i++)
    {
        command_name[i] = command[i];
    }

    command_name[i] = '\0';


    for (unsigned long int i=0;i<(sizeof(builtin_commands_list)/sizeof(builtin_commands_list[0]));i++)
    {
        if (strcmp(builtin_commands_list[i],command_name)==0)
        {
            return true;
        }
    }

    return false;
}

int init_shell_state(ShellState **state)
{
    if (*state!=nullptr)
    {
        FATAL_ERROR(ERR_STATE_NOT_NULL);
    }

    *state = calloc(1, sizeof(ShellState));

    if (*state == nullptr)
    {
        FATAL_ERROR(ERR_MEM_ISSUE);
    }


    // Initialize the members that is on the heap.
    set_shell_prompt(*state,DEFAULT_SHELL_PROMPT);

    (*state)->env_count = 0;
    (*state)->is_maintain_shell=true;
    (*state)->last_command_status = DEFAULT_STATUS;
    (*state)->pid_child_process = 0;

    // Set the current working directory
    char current_working_directory[PATH_MAX];
    if (getcwd(current_working_directory,PATH_MAX)==NULL)
    {
        FATAL_ERROR(ERR_UNKNOWN_ERROR);
    }

    if (strlen(current_working_directory)>(RHS_LENGTH-1))
    {
        FATAL_ERROR(ERR_LONG_PATH);
    }

    // Set the current working directory variable.
    {
        Variable cwd_var;
        strcpy(cwd_var.lhs,"PWD");
        strcpy(cwd_var.rhs,current_working_directory);
        amend_environment_variables(*state,cwd_var);
    }

    // Set the shell path
    {
        char shell_path[PATH_MAX];
        get_current_program_path(shell_path);

        if (strlen(shell_path)>(RHS_LENGTH-1))
        {
            FATAL_ERROR(ERR_SHELL_PATH_TOO_LONG);
        }

        Variable shell_path_var;
        strcpy(shell_path_var.lhs,"PATH");
        strcpy(shell_path_var.rhs,shell_path);
        amend_environment_variables(*state,shell_path_var);
    }



    return 0;
}

void destroy_shell_state(ShellState **state)
{
    if (*state == nullptr)
    {
        ERROR(ERR_SHELL_NOT_INITIALIZED);
        return;
    }

    // Deallocate the prompt
    free((*state)->prompt);

    // Deallocate the environment variables.
    if ((*state)->env_count>0)
    {
        for (long int i=0;i<(*state)->env_count-1;i++)
        {
            free((*state)->environment_variables+i);
        }
    }

    free(*state);
}
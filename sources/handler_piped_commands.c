#include "minishell.h"
#include "app_strings.h"

_Bool handler_piped_commands(ShellState *state, const char *input)
{
    char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
    long int no_of_commands = populate_commands(input, commands);

    if (no_of_commands == 0) return false;
    if (no_of_commands < 0)
    {
        ERROR(ERR_UNKNOWN_ERROR);
        return false;
    }

    int previous_read_fd = 0;

    pid_t child_pids[MAX_COMMANDS];

    for (long int i = 0; i < no_of_commands; i++)
    {
        int fd[2]; // Create space fo the read and write end of the pipe.

        if (i < no_of_commands - 1)
        {
            if (pipe(fd) == -1)
            {
                FATAL_ERROR("Pipe creation failed");
            }
        }

        pid_t pid = fork(); // Fork the process


        if (pid < 0) // If pid is less than 0, the fork has failed.
        {
            FATAL_ERROR(ERR_FORK_ERROR);
        }
        else if (pid == 0)
        {
            dup2(previous_read_fd, STDIN_FILENO);

            if (i < no_of_commands - 1)
            {
                dup2(fd[1], STDOUT_FILENO);
                close(fd[0]);
                close(fd[1]);
            }

            // If the command is a built-in command, execute that, otherwise, pass that command to
            // the handler for external commands.
            if (handler_builtin_commands(state, commands[i]) == false)
            {
                handler_external_commands(state, commands[i]);
            }

            exit(0);
        }
        else
        {
            child_pids[i] = pid;

            if (i < no_of_commands - 1)
            {
                close(fd[1]);
            }

            previous_read_fd = fd[0];
        }
    }

    // Wait for all the children to end.
    for (long int i = 0; i < no_of_commands; i++)
    {
        waitpid(child_pids[i], nullptr, WUNTRACED);
    }

    return true;
}
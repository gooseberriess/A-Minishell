#include "minishell.h"
#include "builtin_commands.h"
#include "helpers.h"

char *builtin_commands_list[TOTAL_BUILTIN_COMMANDS] = {"echo", "cd", "pwd", "exit","mkdir","rmdir"};

void builtin_echo(BuiltInCommand command)
{

    if (command.is_argument_present)
    {
        printf("%s",command.arguments); // If a rhs is present, print it.
    }
    else
    {
        printf(" "); // If a rhs is not present, just print a space.
    }
}

void builtin_cd(ShellState *state, BuiltInCommand command)
{
    const char *home = nullptr;
    // If a rhs is present, try to change the directory to the path in the rhs. Otherwise, show an error.


    if (command.is_argument_present)
    {
        // //Check if path only contains a directory.
        // _Bool more_than_one_directory = true;
        // for (size_t i=0;i<strlen(command.arguments);i++)
        // {
        //     if (command.arguments[i]=='/' || command.arguments[i]==' ')
        //     {
        //         more_than_one_directory = false;
        //         break;
        //     }
        // }
        // if (more_than_one_directory)
        // {
        //     char program_path[1024];
        //     get_current_program_path(program_path);
        //     sprintf(program_path,"%s/%s",program_path,command.arguments);
        //     printf("%s",program_path);
        // }

        int path_type = is_path_directory(command.arguments);

        if (chdir(command.arguments)==0)
        {
            printf("Directory changed to %s.",command.arguments);
        }
        else
        {
            printf("Unable to change to %s.\n",command.arguments);

            if (path_type == 2)
            {
                printf("Path not a directory.");
            }
            return;
        }
    }
    // If a rhs is not present, try to change the directory to the user's home directory. If that is not possible, show
    // an error.
    else
    {
        home = getenv("HOME");

        if (home == NULL)
        {
            printf("Unable to change to the home directory.");
            return;
        }
        else
        {
            if (chdir(home)==0)
            {
                printf("Directory changed to %s",home);
            }
            else
            {
                printf("Unable to change to the home directory.");
                return;
            }
        }
    }

    Variable *env_var;
    get_environment_variable(state, &env_var,"PWD");
    strcpy(env_var->rhs,command.is_argument_present?command.arguments:home);
}

void builtin_pwd(ShellState *state)
{
    Variable *env_var;
    get_environment_variable(state,&env_var,"PWD");
    printf("%s",env_var->rhs);
}

void builtin_mkdir(ShellState *state,BuiltInCommand command)
{
    if (!command.is_argument_present)
    {
        printf("mkdir: missing operand\n");
        printf("Try 'mkdir --help for more information.");
        return;
    }

    mode_t permission = 0777;
    char *args[64];
    tokenize_arguments(command.arguments,args);
    int idx_permission = get_indexof_args(args,"-s");
    int idx_startof_path = 0;

    if (idx_permission!=-1)
    {
        char perm[100];
        strcpy(perm,args[idx_permission+1]);
        permission = (mode_t)strtol(perm,nullptr,8);
        idx_startof_path = idx_permission+1;
    }

    if (mkdir(args[idx_startof_path],permission)==-1)
    {
        printf("Unable to create directory %s",args[idx_startof_path]);
    }

}

void builtin_rmdir(BuiltInCommand command)
{
    if (rmdir(command.arguments)==0)
    {
        printf("Directory deleted successfully.");
    }
    else
    {
        printf("Error deleting the directory %s",command.arguments);
    }
}
#include "minishell.h"
#include "builtin_commands.h"

static long int get_command_index(const char *input)
{
    for (long int i=0;i<sizeof(builtin_commands_list)/sizeof(builtin_commands_list[0]);i++)
    {
        if (strcmp(builtin_commands_list[i],input)==0)
        {
            return i;
        }
    }

    return -1;
}

static void print_placeholder_message()
{
    printf("Command accepted.");
}

static BuiltInCommand build_builtin_command(const char *input)
{
    size_t input_idx = 0;

    BuiltInCommand built_in_command = {{0},{0},false};

    for (size_t i=0;(input[i]!=' ' && i<MAX_COMMAND_LENGTH);i++,input_idx++)
    {
        built_in_command.name[i] = input[input_idx];
    }

    input_idx++;

    for (size_t i=0;(input[input_idx]!='\0' && i<MAX_COMMAND_LENGTH);i++,input_idx++)
    {
        built_in_command.is_argument_present = true;
        built_in_command.arguments[i] = input[input_idx];
    }

    return built_in_command;
}

_Bool handler_builtin_commands(ShellState *state, const char *input)
{
    // Extract the command and the arguments from the input.
    BuiltInCommand built_in_command = build_builtin_command(input);

    // Check if the command is present in the builtin commands list. If it is present, it's index will be present in
    // 'cmd_idx'. Otherwise, 'cmd_idx' will be -1.
    long int cmd_idx = get_command_index(built_in_command.name);

    // A flag to check if a valid command was found.
    _Bool is_command_found = false;


    switch (cmd_idx)
    {
        //default:
        case -1:
            break;
        case 0:
            builtin_echo(built_in_command);
            is_command_found = true;
            break;
        case 1:
            builtin_cd(state,built_in_command);
            is_command_found = true;
            break;
        case 2:
            builtin_pwd(state);
            is_command_found = true;
            break;
        case 3:
            state->is_maintain_shell = false;
            is_command_found = true;
            break;
        case 4:
            builtin_mkdir(state,built_in_command);
            is_command_found = true;
            break;
        case 5:
            builtin_rmdir(built_in_command);
            is_command_found = true;
            break;
    }

    return is_command_found;

}
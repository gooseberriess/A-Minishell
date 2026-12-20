#include "minishell.h"
#include "helpers.h"
#include "app_strings.h"

typedef enum
{
    NIL_COMMAND,
    PIPED_COMMANDS,
    ASSIGNMENT,
    BUILTIN_COMMAND,
    EXTERNAL_COMMAND,
    BINARY
}CommandType;

static void resolve_variables(ShellState *state, char **resolved_input, const char *input)
{
    // A temporary pointer variable that points to a location where the 'input' is resolved.
    char *resolved_user_input = calloc(strlen(input+1),sizeof(char));

    size_t input_idx = 0; // The index tracker for input string.
    size_t resl_input_idx = 0; // The index tracker for the resolved input string.

    size_t resl_capacity = strlen(input) + 1;

    if (resolved_user_input==nullptr)
    {
        FATAL_ERROR(ERR_MEM_ISSUE);
    }

    // Run this loop until the last character is encountered.
    //for (size_t input_idx =0, resl_idx=0; input[input_idx] != '\0'; input_idx++)
    while (input[input_idx]!='\0')
    {
        // If the '$' sign is encountered in 'input', then execute the following:
        if (input[input_idx]=='$')
        {
            // A temporary variable to store the variable name.
            char extracted_var_name[LHS_LENGTH] = {0};

            // Increment the input index by 1, so that we go past the '$' character.
            input_idx++;

            // This is the index variable that will be used to traverse through the variable name that will be extracted from 'input'.
            size_t ext_var_name_idx = 0;

            // Loop through the input until either one of these is encountered : '\0' , ' ', '"", '|'. If these characters are not encountered,
            // then copy whatever is there in 'input' at the current index to 'extracted_var_name', which is were we store the variable name that
            // is found in the 'input'.
            while (input[input_idx]!='\0' && input[input_idx]!=' ' && input[input_idx]!='"' && input[input_idx]!='|')
            {
                extracted_var_name[ext_var_name_idx] = input[input_idx]; // Copy contents of 'input' to 'extracted_var_name'.
                ext_var_name_idx++; // Increment the index counter of 'ext_var_name'.
                input_idx++; // Increment the index counter of 'input'.
            }

            // This is the location where the rhs of the variable name we are searching for will be stored.
            Variable *var = nullptr;

            // Get the environment variable referred to by 'extracted_var_name'.
            get_environment_variable(state,&var,extracted_var_name);

            // If var is nullptr, that variable name is not found, so simply skip an iteration.
            if (var==nullptr)
                continue;

            // Check if after copying the rhs to the 'resolved_user_input', the capacity of this buffer would be exceeded.
            // If it does, resize the buffer.
            if (resl_input_idx+strlen(extracted_var_name)+1 >= resl_capacity)
            {
                resl_capacity = resl_input_idx+strlen(var->rhs)+1;
                char *tmp = realloc(resolved_user_input,resl_capacity*sizeof(char));

                if (tmp==nullptr)
                {
                    free(resolved_user_input);
                    FATAL_ERROR(ERR_MEM_ISSUE);
                }
                resolved_user_input = tmp;
            }

            // Now attach the rhs to 'resolved_user_input'.
            strcpy(&resolved_user_input[resl_input_idx],var->rhs);

            // The index of 'resolved_user_input' must now be increased by the length of the rhs that was just attached in the
            // previous statement.
            resl_input_idx  = resl_input_idx + strlen(var->rhs);

            // If this variable was a temporary variable, free that variable.
            if (var->temporary_variable)
            {
                free(var);
            }
        }
        else
        {
            if (resl_input_idx+2 > resl_capacity)
            {
                resl_capacity = resl_capacity+2;
                char *tmp = realloc(resolved_user_input,resl_capacity*sizeof(char));

                if (tmp==nullptr)
                {
                    free(resolved_user_input);
                    FATAL_ERROR(ERR_MEM_ISSUE);
                }

                resolved_user_input = tmp;
            }
            // Copy whatever is there in input to resolved_user_input.
            resolved_user_input[resl_input_idx] = input[input_idx];

            resl_input_idx++;
            input_idx++;
        }
    }

    // Copy the pointer to the memory location of resolved_user_input to resolved_input.
    *resolved_input = resolved_user_input;
}

_Bool dispatch_action(ShellState *state, const char *input)
{
    // If the state is null, then it is not initialized. So stop and return false.
    if (state == nullptr)
    {
        ERROR(ERR_SHELL_NOT_INITIALIZED);
        return false;
    }

    // If the input null or if the string is empty, then there is no input to process. So stop abd return.
    if (input == nullptr || input[0] == '\0')
    {
        ERROR(ERR_SHELL_NOT_INITIALIZED);
        return false;
    }

    char *resolved_user_input = nullptr;
    resolve_variables(state,&resolved_user_input,input);

    /*
     * STAGE 1: Input Interpretation : Identify if the instruction is a command or an assignment.
     */

    _Bool is_quote = false;
    CommandType command_type = NIL_COMMAND;

    // Scan the input completely and determine the instruction that user passed to shell.
    for (size_t i = 0; resolved_user_input[i] != '\0'; i++)
    {
        // If a quote is found, then until encountering another, all future characters are not commands.
        if (resolved_user_input[i] == '"')
        {
            is_quote = !is_quote; // Toggle the quote detector flag.
        } else if (is_quote == false)
        {
            if (resolved_user_input[i] == '|')
            {
                command_type = PIPED_COMMANDS; // It's a pipeline!
                break; // Stop scanning immediately, pipe wins.
            }

            if (resolved_user_input[i] == '=' && command_type == 0)
            {
                command_type = ASSIGNMENT; // It's an assignment (unless we find a pipe later)
            }
        }
    }

    // If the input is not determined to be commands separated by pipes or assignment, then test if the input is
    // a builtin command.
    if (command_type == NIL_COMMAND)
    {
        if (is_builtin_command(input))
        {
            command_type = BUILTIN_COMMAND;
        }
    }

    // If the input is not a builtin command, then test if it is an external command.
    if (command_type == NIL_COMMAND)
    {
        if (is_external_command(input))
        {
            command_type = EXTERNAL_COMMAND;
        }
    }

    // Check if the input is a path to a binary
    if (command_type == NIL_COMMAND)
    {
        if (is_what_path(input)>0)
        {
            command_type = BINARY;
        }
    }

     /*
      * STAGE 2: Routing : Transfer the program control to the appropriate handler.
      */

    switch (command_type)
    {
        case PIPED_COMMANDS:
            if (handler_piped_commands(state,resolved_user_input)==false)
                break;
            free(resolved_user_input);
        return true;

        case ASSIGNMENT:
            if (handler_assignment(state,resolved_user_input)==false)
                break;
            free(resolved_user_input);
            return true;

        case BUILTIN_COMMAND:
            handler_builtin_commands(state,resolved_user_input);
            free(resolved_user_input);
            return true;
        case EXTERNAL_COMMAND:
            handler_external_commands(state,resolved_user_input);
            free(resolved_user_input);
            return true;
        case BINARY:
            handler_binary(state,resolved_user_input);
            free(resolved_user_input);
            return true;

        case NIL_COMMAND:
        default:
            break;

    }

    // If the function enters this point, then it means, the command could not be parsed. So print the unknown command error.
    UNKNOWN_COMMAND(input);

    free(resolved_user_input);
    return false;
}
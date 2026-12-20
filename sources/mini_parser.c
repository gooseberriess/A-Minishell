#include <string.h>
#include <ctype.h>
#include <stdio.h>

#include "minishell.h"
#include "app_strings.h"

#define PARSE_SUCCESS        (0)  // Perfectly parsed (e.g., abc=123)
#define ERR_MISSING_EQUALS  (-1)  // No '=' character found at all
#define ERR_INVALID_LHS     (-2)  // Spaces or bad characters found on the left side
#define ERR_INVALID_RHS     (-3)  // Spaces or bad characters found on the right side



long int populate_commands(const char *input_command, char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH])
{
    if (input_command == nullptr)
        return -1;

    if (input_command[0] == '\0')
        return 0;

    size_t cur_idx = 0; // Current command index
    size_t com_idx = 0;
    long int no_of_commands = 0; // Total no of commands parsed
    char current_command[MAX_COMMAND_LENGTH]; // Array where the current command is stored.

    _Bool encountered_first_quote = false;
    _Bool start_removing_spaces = false;

    memset(current_command, '\0', MAX_COMMAND_LENGTH);
    while (com_idx < MAX_COMMAND_LENGTH)
    {
        // If a quote is encountered in the input command set 'encountered_first_quote'.
        // If a quote is encountered again in the input unset 'encountered_first_quote'.
        if (input_command[com_idx] == '"')
        {
            encountered_first_quote = !encountered_first_quote;
        }

        // If start_removing_spaces is true and if the current character in the command is a space, increment com_idx and then skip an iteration.
        if (start_removing_spaces == true)
        {
            if (isspace(input_command[com_idx]))
            {
                ++com_idx;
                continue;
            }

            start_removing_spaces = false;
        }

        // If the pipe symbol is encountered, then transfer the characters read until now to 'current_command'.
        if (encountered_first_quote == false && input_command[com_idx] == '|')
        {
            start_removing_spaces = true;
            strcpy(commands[no_of_commands], current_command);
            no_of_commands++;
            memset(current_command, '\0', MAX_COMMAND_LENGTH);
            cur_idx = 0;
            com_idx++;
            continue;
        }

        if (input_command[com_idx] == '\0')
        {
            strcpy(commands[no_of_commands], current_command);
            no_of_commands++;
            return no_of_commands;
        }

        current_command[cur_idx] = input_command[com_idx];
        com_idx++;
        cur_idx++;
    }

    return -2; // Too many characters.
}

int interpret_assignment_expression(const char *expression, char *lhs, char *rhs)
{
    // 1. Locate the '=' character using strchr
    const char *equals_ptr = strchr(expression, '=');
    if (equals_ptr == nullptr)
    {
        return -1; // ERR_MISSING_EQUALS
    }

    // 2. Calculate lengths of LHS and RHS
    int lhs_len = equals_ptr - expression;
    int rhs_len = strlen(equals_ptr + 1);

    // 3. Extract and validate LHS (Check for spaces)
    strncpy(lhs, expression, lhs_len);
    lhs[lhs_len] = '\0';
    for (int i = 0; i < lhs_len; i++)
    {
        if (isspace(lhs[i]))
        {
            return -2; // ERR_INVALID_LHS
        }
    }

    // 4. Extract and validate RHS (Check for spaces)
    strcpy(rhs, equals_ptr + 1);
    for (int i = 0; i < rhs_len; i++)
    {
        if (isspace(rhs[i]))
        {
            return -3; // ERR_INVALID_RHS
        }
    }

    return 0; // PARSE_SUCCESS
}

// _Bool dispatch_action(const char *input,ShellState *state)
// {                                                   // |
//     size_t inp_idx = 0;                             // |
//     _Bool is_found_quote = false;                   // |----------------------> Only variables inside state is changed, so no double pointer.
//
//
//     // If the shell state is not initialized, then show an error and return false.
//     if (state==nullptr)
//     {
//         ERROR(ERR_SHELL_NOT_INITIALIZED);
//         return false;
//     }
//
//     // Loop through each character in the input until the null character is found:
//     while (input[inp_idx]!='\0')
//     {
//         switch (input[inp_idx])
//         {
//             case '"': // If a quote is found, then toggle is_found_quote.
//             {
//                 is_found_quote = !is_found_quote;
//                 break;
//             }
//             case '=':
//             {
//                 if (is_found_quote==false)
//                 {
//                     char lhs[LHS_LENGTH];
//                     char rhs[LHS_LENGTH];
//                     interpret_assignment_expression(input,lhs,rhs);
//
//                     if (state->env_count==0)
//                     {
//                         Variable *env_var = calloc(1,sizeof(Variable));
//                         if (env_var==nullptr)
//                         {
//                             ERROR(ERR_MEM_ISSUE);
//                         }
//
//                         strcpy(env_var->lhs,lhs);
//                         strcpy(env_var->rhs,rhs);
//
//                         state->environment_variables = env_var;
//                         state->env_count++;
//                         break;
//                     }
//
//                     Variable *env_var = realloc(state->environment_variables,(state->env_count+2)*sizeof(Variable));
//
//                     memset((env_var+state->env_count)->lhs,'\0',2048);
//                     memset((env_var+state->env_count)->rhs,'\0',2048);
//                     strcpy((env_var+state->env_count)->lhs,lhs);
//                     strcpy((env_var+state->env_count)->rhs,rhs);
//
//                     if (env_var==nullptr)
//                     {
//                         ERROR(ERR_MEM_ISSUE);
//                     }
//
//                     state->environment_variables = env_var;
//                     state->env_count++;
//                 }
//
//                 break;
//             }
//             case '|':
//             {
//                 char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH];
//                 if (is_found_quote==false)
//                 {
//                     populate_commands(input,commands);
//                 }
//             }
//
//             default:
//                 //printf("Nothing !!");
//                 break;
//         }
//
//         inp_idx++;
//     }
//
//
//     return true;
// }



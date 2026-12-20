#include "minishell.h"
#include "app_strings.h"

_Bool handler_assignment(ShellState *state, const char *input)
{
    char lhs[RHS_LENGTH]; // The left hand side of the assignment expression is stored here.
    char rhs[RHS_LENGTH]; // The right hand side of the assignment expression is stored here.

    // Run the assignment parser through the user's input and extract the lhs and rhs.
    if (interpret_assignment_expression(input,lhs,rhs)<0)
    {
        return false;
    }

    Variable env_var;

    strcpy(env_var.lhs,lhs);
    strcpy(env_var.rhs,rhs);

    amend_environment_variables(state,env_var);

    // for (long int i=0;i<state->env_count;i++)
    // {
    //     Variable *env_tmp = state->environment_variables+i;
    //     printf("%s = %s\n",env_tmp->lhs,env_tmp->rhs);
    // }

    // Check if the shell prompt variable was being modified.
    // If the shell prompt variable was modified, then invoke set_shell_prompt().
    if (strcmp(env_var.lhs,"PS")==0)
    {
        set_shell_prompt(state,env_var.rhs);
    }

    return true;
}
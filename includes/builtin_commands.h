#ifndef MINISHELL_PROJECT_BUILTIN_COMMANDS_H
#define MINISHELL_PROJECT_BUILTIN_COMMANDS_H

#define TOTAL_BUILTIN_COMMANDS 6
extern char *builtin_commands_list[TOTAL_BUILTIN_COMMANDS];

void builtin_echo(BuiltInCommand command);
void builtin_cd(ShellState *state,BuiltInCommand command);
void builtin_pwd(ShellState *state);
void builtin_mkdir(ShellState *state,BuiltInCommand command);
void builtin_rmdir(BuiltInCommand command);
#endif //MINISHELL_PROJECT_BUILTIN_COMMANDS_H

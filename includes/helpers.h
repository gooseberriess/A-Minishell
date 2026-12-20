#ifndef MINISHELL_PROJECT_HELPERS_H
#define MINISHELL_PROJECT_HELPERS_H
#include <stdio.h>

void get_substring(char *source, char *dest, ssize_t start, ssize_t end);
void get_current_program_path(char *path);
void clear_tokenized_strings(char *strings[],int max_size);
int tokenize_arguments(char *arguments,char *tokenized_arguments[64]);
int get_indexof_args(char *tokenized_arguments[64],const char *argument);
int is_what_path(const char *path);
int is_path_directory(const char *path);

#endif //MINISHELL_PROJECT_HELPERS_H

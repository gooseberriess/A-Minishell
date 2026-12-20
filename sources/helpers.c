#include <string.h>
#include <limits.h>

#include "helpers.h"
#include "minishell.h"

#include <unistd.h>

// A function that retrieves the path of minishell binary.
void get_current_program_path(char *path)
{
    ssize_t length = readlink("/proc/self/exe",path,PATH_MAX);

    if (length!=-1)
    {
        path[length] = '\0';
    }
}

// A function to clear tokenized arguments.
void clear_tokenized_strings(char *tokenized_strings[],int max_size)
{
    for (int i=0;i<max_size;i++)
    {
        if (tokenized_strings[i]==nullptr)
            return;
        free(tokenized_strings[i]);
    }
}

int tokenize_arguments(char *arguments,char *tokenized_arguments[64])
{
    int count = 0; // A counter that keeps track of arguments
    int i = 0; // A counter that keeps track of the position on the arguments string.

    // If arguments[i] is a null character and also as long as the count is under MAX_ARGS-1:
    while (arguments[i] != '\0' && count < MAX_ARGS - 1)
    {
        // If arguments[i] is either a white-space or a tab-space:
        while (arguments[i] == ' ' || arguments[i] == '\t')
        {
            i++; // Increment the argument string counter.
        }

        // If the null character is encountered on the arguments string, then there is no more arguments to parse, so break out of the main loop.
        if (arguments[i] == '\0')
        {
            break;
        }

        /* tokenized_arguments is a list of pointers to strings. So copy the memory address of the first character of arguments[i] and put it in
         * tokenized_arguments.*/
        tokenized_arguments[count] = &arguments[i];
        count++; // Increment the counter that keeps track of arguments.

        // If any character in arguments is a NULL character, a whitespace or a tab-space, then increment counter that keeps track of arguments.
        while (arguments[i] != '\0' && arguments[i] != ' ' && arguments[i] != '\t')
        {
            i++;
        }

        // If a null character is not found, then make the ith index a null character and increment the index.
        if (arguments[i] != '\0')
        {
            arguments[i] = '\0';

            i++;
        }
    }

    tokenized_arguments[count] = nullptr; // The last element of tokenized_arguments is nullptr.

    return count; // Return the number of arguments in the array.
}

int get_indexof_args(char *tokenized_arguments[64],const char *argument)
{
    int i = 0;
    while (tokenized_arguments[i]!=nullptr && i<64)
    {
        if (strcmp(tokenized_arguments[i],argument)==0)
        {
            return i;
        }

        ++i;
    }

    return -1;
}

int is_what_path(const char *path)
{
    // 0 -> Not a path
    // 1 -> Absolute
    // 2 -> Relative

    if (path==nullptr || strlen(path)==0)
        return 0;

    int what_path = 0;
    for (int i=0;i<strlen(path);i++)
    {
        if (i==0 && path[i]=='/')
        {
            what_path = 1;
        }
        if (i==1 && path[i-1]=='.')
        {
            what_path = 2;
        }

        if (path[i]==' ' || (path[i]=='/' && path[i+1]=='/'))
        {
            what_path = 0;
            break;
        }
    }

    return what_path;
}

int is_path_directory(const char *path)
{
    struct stat path_stat;
    if (stat(path,&path_stat)!=0)
    {
        return 0; // Non-existent path
    }

    if (S_ISDIR(path_stat.st_mode))
    {
        return 1; // Is a directory.
    }

    return 2; // Could be binary.

}
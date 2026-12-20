#ifndef MINISHELL_PROJECT_APP_STRINGS_H
#define MINISHELL_PROJECT_APP_STRINGS_H

// regular messages
#define DEFAULT_SHELL_PROMPT "minishell"
#define BUILD_RND_NUM "2189"

// error messages

#define ERR_MEM_ISSUE "Could not allocate memory."
#define ERR_SHELL_NOT_INITIALIZED "The shell is not initialized."
#define ERR_READING_USER_INPUT "An error occurred while reading input from the user."
#define ERR_STATE_NOT_NULL "The shell state is not null or already initialized."
#define ERR_UNKNOWN_ERROR "Unknown error occurred. An error code may be shown."
#define ERR_LONG_PATH "This shell cannot continue because the working path is too long."
#define ERR_SHELL_PATH_TOO_LONG "The executable path of 'minishell' is too long."
#define ERR_UNABLE_TO_READ_ENV_PATH "Unable to read the environment variable PATH."
#define ERR_UNABLE_TO_EXECUTE_EXTERNAL_COMMAND "The specified command could not be executed."
#define ERR_FORK_ERROR "Unable to fork."
#define ERR_UNABLE_TO_EXECUTE_BINARY "The specified binary could not be executed."
#define ERR_PIPE_ERROR "Unable to create pipe."

// Program texts

#define SUCCESS_EXIT_MESSAGE "Press enter to exit...."

#endif //MINISHELL_PROJECT_APP_STRINGS_H

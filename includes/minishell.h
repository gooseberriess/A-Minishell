#ifndef MINISHELL_PROJECT_MINISHELL_H
#define MINISHELL_PROJECT_MINISHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
#include <errno.h>

// Define constants
#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64
#define MAX_JOBS 64
//#define DEBUG
#define MAX_COMMANDS 16
#define MAX_COMMAND_LENGTH 256
#define LHS_LENGTH 1024
#define RHS_LENGTH 1024

// // Job control structures
// typedef struct Job {
//     int job_id;
//     pid_t pid;
//     char command[MAX_INPUT_SIZE];
//     struct Job *next;
// } Job;


typedef struct
{
    long count; // Total number of commands that are currently present.
    /*
     *Meaning:
     * commands[1024][1024]
     *            ^    ^
     *            |    |
     *            |    |
     *            |    The MAXIMUM LENGTH of a command is 1024 and not anymore than that.
     *            |
     *            The MAXIMUM COMMANDS that can be accommodated is 1024 and not any more than that.
     *
     */
    char commands[1024][1024];
}Command;

typedef struct
{
    char name[MAX_COMMAND_LENGTH];
    char arguments[MAX_COMMAND_LENGTH];
    _Bool is_argument_present;
}BuiltInCommand;

typedef enum
{
    DEFAULT_STATUS = -900,
    TERMINATED_BY_USER = -10,
    STOPPED_BY_USER = -9
};


typedef struct
{
    char lhs[LHS_LENGTH]; // The identifier on the Left Hand Side of the assignment.
    char rhs[RHS_LENGTH]; // The literal on the Right Hand Side of the assignment.
    _Bool temporary_variable;
}Variable;


typedef struct
{
    _Bool is_maintain_shell; // The value of this variable determines if the shell prompt will be shown again or if this program must exit.
    volatile sig_atomic_t pid_child_process; // This stores the pid of the currently executing child process.
    char *prompt; // This stores the prompt that minishell must display to the user.
    long int env_count; // This stores the number of environment variables held by this shell.
    int last_command_status; // This stores the status of the last executed child process.
    Variable *environment_variables; // This is a list of environment variables held in this shell.

}ShellState;


// // Function declarations
// void init_shell();
// void main_loop();
// void parse_command(char *input, char **args);
// int execute_command(char **args);
// int is_builtin_command(char **args);
// void handle_builtin_command(char **args);
// void handle_redirection_and_piping(char **args);
// void signal_handler(int sig);
// void init_signal_handlers();
// void add_job(pid_t pid, char *command);
// void remove_job(pid_t pid);
// void list_jobs();
// void bring_job_to_foreground(int job_id);
// void send_job_to_background(int job_id);


// string display functions
void display_informational_message(char *message);
void display_error_message(char *message,_Bool quit);

#define INFORMATION(message) display_informational_message()
#ifdef DEBUG
#define FATAL_ERROR(message) { \
                             printf("File : %s\n",__FILE__); \
                             printf("Line : %d\n",__LINE__); \
                             display_error_message(message,true); \
                            }

#define ERROR(message)    {\
                         printf("File: %s\n",__FILE__); \
                         printf("Line : %d\n",__LINE__); \
                         display_error_message(message,false); \
                         }
#else
#define FATAL_ERROR(message)
#define ERROR(message)
#endif

// Prints the error message if the command is unknown. It finds out the index of the space character or null character (whichever comes first)
// and only prints upto that index.
#define UNKNOWN_COMMAND(command) {  int idx_of_space_or_null = strcspn(command," ");  \
                                        printf("\'%.*s\' is not an internal or external command.\n",idx_of_space_or_null,command);\
                                 }


// Shell Functions
int init_shell_state(ShellState **state);
void destroy_shell_state(ShellState **state);
void set_shell_prompt(ShellState *state, char *name);
void clear_terminal_screen();
void print_exit_text();
void get_environment_variable(ShellState *state,Variable **variable, const char *name);
void amend_environment_variables(ShellState *state,Variable env_var);
_Bool is_builtin_command(const char *command);
_Bool is_external_command(const char *command);


// User Input Processing Functions
long int populate_commands(const char *input_command, char commands[MAX_COMMANDS][MAX_COMMAND_LENGTH]);
int interpret_assignment_expression(const char *expression, char *lhs, char *rhs);

_Bool handler_assignment(ShellState *state, const char *input);
_Bool handler_piped_commands(ShellState *state,const char *input);

_Bool handler_builtin_commands(ShellState *state, const char *input);
_Bool handler_external_commands(ShellState *state, const char *input);
_Bool handler_binary(ShellState *state, const char *input);

_Bool dispatch_action(ShellState *state, const char *command);

// Signals Management

void setup_signals_management();


#endif //MINISHELL_PROJECT_MINISHELL_H

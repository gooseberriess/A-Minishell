#include "minishell.h"

extern ShellState *shell_state;

static void sigint_handler(int signo)
{
    if (shell_state != nullptr)
    {
        //printf("Signal Received.");
        if (shell_state->pid_child_process == 0)
        {
            //printf("No program running.");
            //printf("\n" BOLD_GREEN "%s" "_" BUILD_RND_NUM ":~] " RESET, shell_state->prompt);
            fflush(stdout);
        }
    }
}

static void sigtstp_handler(int signo)
{
    if (shell_state!=nullptr)
    {
        if (shell_state->pid_child_process == 0)
        {
            //printf("\n" BOLD_GREEN "%s" "_" BUILD_RND_NUM ":~] " RESET, shell_state->prompt);
            fflush(stdout);
        }
    }
}

void setup_signals_management()
{
    // Sigint handler creation.
    struct sigaction sa_sigint;
    sa_sigint.sa_handler = sigint_handler;
    sigemptyset(&sa_sigint.sa_mask);
    sa_sigint.sa_flags = SA_RESTART;

    // Sigstp handler creation.
    struct sigaction sa_sigtstp;
    sa_sigtstp.sa_handler = sigtstp_handler;
    sigemptyset(&sa_sigtstp.sa_mask);
    sa_sigtstp.sa_flags = SA_RESTART;

    // Attach the Signal with their respective handler structures.
    sigaction(SIGINT, &sa_sigint, nullptr);
    sigaction(SIGTSTP, &sa_sigtstp, nullptr);

}
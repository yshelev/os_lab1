#include "core.h"
#include <signal.h>

static volatile sig_atomic_t g_running = 1;

static void handle_sigint(int sig) {
    (void)sig;
    g_running = 0;
}

int main(void) {
    signal(SIGINT, handle_sigint);
    run(&g_running); 
}

/*
 * Day 01 - Process Basics
 * Topic   : fork(), getpid(), getppid(), wait()
 * Concept : Parent creates a child process. Both run concurrently.
 *
 * Compile : gcc process_basic.c -o process_basic
 * Run     : ./process_basic
 *
 * Expected Output:
 *   [Parent] PID=1001  My child's PID=1002
 *   [Child]  PID=1002  Parent's PID=1001
 *   [Child]  Doing some work...
 *   [Child]  Exiting with status 0
 *   [Parent] Child finished! Exit status=0
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   /* fork(), getpid(), getppid() */
#include <sys/wait.h> /* wait()                      */

int main(void)
{
    pid_t child_pid;
    int   status;

    /* fork() creates an exact copy of the current process.
     * Return value:
     *   > 0  → we are the PARENT  (value = child's PID)
     *   = 0  → we are the CHILD
     *   < 0  → fork failed
     */
    child_pid = fork();

    if (child_pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    /* ── CHILD PROCESS ─────────────────────────────── */
    if (child_pid == 0) {
        printf("[Child]  PID=%d  Parent\'s PID=%d\n",
               getpid(), getppid());
        printf("[Child]  Doing some work...\n");
        sleep(1);                   /* simulate work    */
        printf("[Child]  Exiting with status 0\n");
        exit(0);                    /* child exits here */
    }

    /* ── PARENT PROCESS ─────────────────────────────── */
    printf("[Parent] PID=%d  My child\'s PID=%d\n",
           getpid(), child_pid);

    /* wait() blocks parent until child finishes */
    wait(&status);

    if (WIFEXITED(status))
        printf("[Parent] Child finished! Exit status=%d\n",
               WEXITSTATUS(status));

    return 0;
}

/*
 * Day 02 - Threads Basics
 * Topic   : pthread_create(), pthread_join(), passing args
 * Concept : A single process creates multiple threads. All threads
 *           share the SAME memory space (unlike processes from fork()).
 *
 * Compile : gcc thread_basic.c -o thread_basic -lpthread
 * Run     : ./thread_basic
 *
 * Expected Output (order of thread execution may vary):
 *   [Main]    Creating 3 threads...
 *   [Thread 1] Running... (TID may differ)
 *   [Thread 2] Running...
 *   [Thread 3] Running...
 *   [Thread 1] Finished work
 *   [Thread 2] Finished work
 *   [Thread 3] Finished work
 *   [Main]    All threads joined. Exiting.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>   /* POSIX thread functions */
#include <unistd.h>    /* sleep()                */

#define NUM_THREADS 3

/* Function that each thread will run.
 * pthread_create requires this exact signature:
 *   void* function(void* arg)
 */
void *thread_function(void *arg)
{
    int thread_num = *(int *)arg;   /* recover the int we passed in */

    printf("[Thread %d] Running... (TID=%lu)\n",
           thread_num, (unsigned long)pthread_self());

    sleep(1);   /* simulate some work */

    printf("[Thread %d] Finished work\n", thread_num);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    int i;

    printf("[Main]    Creating %d threads...\n", NUM_THREADS);

    /* Create each thread */
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;   /* unique id passed to each thread */

        int ret = pthread_create(&threads[i],          /* thread handle   */
                                  NULL,                  /* default attrs  */
                                  thread_function,        /* function to run */
                                  &thread_ids[i]);        /* argument        */

        if (ret != 0) {
            perror("pthread_create failed");
            exit(EXIT_FAILURE);
        }
    }

    /* Wait for all threads to finish before main() exits.
     * Without join, main() might exit and kill all threads early!
     */
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[Main]    All threads joined. Exiting.\n");

    return 0;
}

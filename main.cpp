#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>
#include <stdbool.h>

// Shared variables using C11 atomics
atomic_bool flag[2] = {false, false};
atomic_int turn = 0;
int shared_counter = 0; // The critical resource

void* process_task(void* arg) {
    int i = *(int*)arg;
    int j = 1 - i;

    for (int count = 0; count < 100000; count++) {
        // Entry Section: Peterson's Lock
        atomic_store(&flag[i], true);
        atomic_store(&turn, j);

        while (atomic_load(&flag[j]) && atomic_load(&turn) == j) {
            // Busy wait (spin)
        }

        // Critical Section
        shared_counter++;

        // Exit Section: Peterson's Unlock
        atomic_store(&flag[i], false);

        // Remainder Section
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id0 = 0, id1 = 1;

    // Create two threads representing two processes
    pthread_create(&t1, NULL, process_task, &id0);
    pthread_create(&t2, NULL, process_task, &id1);

    // Wait for both threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final counter value: %d\n", shared_counter);
    printf("Expected value: 200000\n");

    return 0;
}
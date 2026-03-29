#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_TASKS 50000
#define POOL_SIZE 4

// --- Shared Data for Pool ---
int tasks_remaining = NUM_TASKS;
pthread_mutex_t lock;

// The actual work (very fast, to highlight overhead)
void perform_task() {
    int x = 1 + 1;
}

// --- STRATEGY 1: Thread Per Task ---
void* wrapper_per_task(void* arg) {
    perform_task();
    return NULL;
}

// --- STRATEGY 2: Worker Thread (Pool Logic) ---
void* worker_thread(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        if (tasks_remaining > 0) {
            tasks_remaining--;
            pthread_mutex_unlock(&lock);
            // Do the task OUTSIDE the lock to allow parallelism
            perform_task();
        } else {
            // No more tasks, thread can retire
            pthread_mutex_unlock(&lock);
            break;
        }
    }
    return NULL;
}

double get_time_diff(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main() {
    struct timespec start, end;
    pthread_t threads[NUM_TASKS];
    
    printf("--- C Pthread Performance ({%d} tasks) ---\n", NUM_TASKS);

    // ==========================================
    // TEST 1: Create a new thread for EVERY task
    // ==========================================
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < NUM_TASKS; i++) {
        // Create, Run, Destroy immediately
        pthread_create(&threads[i], NULL, wrapper_per_task, NULL);
        // We join immediately here to simulate sequential spawning overhead,
        // or we could store them all. Storing 50k pthread_t handles is memory heavy,
        // so we often join in batches or immediately in naive implementations.
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_no_pool = get_time_diff(start, end);
    printf("Time (Thread-Per-Task): %.4f seconds\n", time_no_pool);


    // ==========================================
    // TEST 2: Reuse 4 threads (Thread Pool)
    // ==========================================
    tasks_remaining = NUM_TASKS;
    pthread_mutex_init(&lock, NULL);
    pthread_t pool[POOL_SIZE];

    clock_gettime(CLOCK_MONOTONIC, &start);

    // 1. Create the workers once
    for (int i = 0; i < POOL_SIZE; i++) {
        pthread_create(&pool[i], NULL, worker_thread, NULL);
    }

    // 2. Wait for workers to finish all tasks
    for (int i = 0; i < POOL_SIZE; i++) {
        pthread_join(pool[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_pool = get_time_diff(start, end);
    printf("Time (Thread Pool):     %.4f seconds\n", time_pool);

    // ==========================================
    // RESULTS
    // ==========================================
    printf("\nSpeedup: %.1fx faster with Pool\n", time_no_pool / time_pool);

    pthread_mutex_destroy(&lock);
    return 0;
}

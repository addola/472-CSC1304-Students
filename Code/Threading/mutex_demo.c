#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Configuration
#define NUM_THREADS 5
#define INCREMENTS_PER_THREAD 100000

// Shared Variable
int counter = 0;

// The Mutex (must be initialized globally or dynamically)
pthread_mutex_t lock;

// --- UNSAFE FUNCTION ---
// Threads race to read/write 'counter' without protection.
void* increment_unsafe(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        // The race condition happens here.
        // C translates 'counter++' into assembly: LOAD, ADD, STORE.
        // Context switches break this sequence.
        counter++;
    }
    return NULL;
}

// --- SAFE FUNCTION ---
// Threads must acquire the lock before entering.
void* increment_safe(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        
        // 1. Acquire Lock
        // If another thread has it, this thread sleeps until it's free.
        pthread_mutex_lock(&lock);
        
        // 2. Critical Section
        counter++;
        
        // 3. Release Lock
        // Wake up the next waiting thread.
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// Helper to run the test logic
void run_test(const char* test_name, void* (*worker_func)(void*)) {
    pthread_t threads[NUM_THREADS];
    counter = 0; // Reset counter

    printf("Starting: %s\n", test_name);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        // pthread_create(thread_pointer, attributes, function, argument)
        if (pthread_create(&threads[i], NULL, worker_func, NULL) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    // Join threads (wait for them to finish)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Check results
    int expected = NUM_THREADS * INCREMENTS_PER_THREAD;
    printf("Expected: %d\n", expected);
    printf("Actual:   %d\n", counter);

    if (counter == expected) {
        printf("Result:   SUCCESS\n");
    } else {
        printf("Result:   FAILURE (Missing %d increments)\n", expected - counter);
    }
    printf("--------------------------------------\n");
}

int main() {
    // Initialize the mutex before use
    if (pthread_mutex_init(&lock, NULL) != 0) {
        perror("Mutex init failed");
        return 1;
    }

    printf("--- C Pthread Mutex Demo ---\n\n");

    // 1. Run Unsafe Test
    run_test("Unsafe (No Mutex)", increment_unsafe);

    // 2. Run Safe Test
    run_test("Safe (With Mutex)", increment_safe);

    // Clean up
    pthread_mutex_destroy(&lock);

    return 0;
}

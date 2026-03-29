#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t binary_sem; // The semaphore variable

void* thread_function(void* arg) {
    // WAIT operation (P): Decrement value. 
    // If value is 0, thread blocks here.
    printf("Thread %ld is waiting to enter critical section...\n", (long)arg);
    sem_wait(&binary_sem);

    // CRITICAL SECTION START
    printf("Thread %ld entered Critical Section.\n", (long)arg);
    
    // Simulate some work (shared resource access)
    sleep(6); 
    
    printf("Thread %ld is leaving Critical Section.\n", (long)arg);
    // CRITICAL SECTION END

    // POST operation (V): Increment value.
    // This signals that the resource is free for the next thread.
    sem_post(&binary_sem);
    
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Initialize semaphore
    // 0 = pshared (0 means shared between threads of the same process)
    // 1 = initial value (1 makes it a binary semaphore/mutex)
    sem_init(&binary_sem, 0, 1);

    pthread_create(&t1, NULL, thread_function, (void*)1);
    pthread_create(&t2, NULL, thread_function, (void*)2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&binary_sem);
    return 0;
}

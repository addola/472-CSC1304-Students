#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t counting_sem;

void* worker(void* arg) {
    long id = (long)arg;
    
    printf("Worker %ld is trying to acquire a connection...\n", id);
    
    // WAIT: Decrements count. 
    // If count > 0, proceed. If count == 0, block.
    sem_wait(&counting_sem);

    // RESOURCE ACCESS
    printf("Worker %ld ACQUIRED a connection! (Working...)\n", id);
    sleep(5); // Simulate holding the connection for 2 seconds
    printf("Worker %ld RELEASING connection.\n", id);

    // POST: Increments count.
    // Allows a waiting thread to acquire the resource.
    sem_post(&counting_sem);
    
    return NULL;
}

int main() {
    pthread_t threads[5];
    
    // Initialize semaphore with value 2
    // This allows 2 threads to access the resource simultaneously
    sem_init(&counting_sem, 0, 2);

    // Create 5 threads
    for(long i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, worker, (void*)i);
    }

    // Wait for all threads to finish
    for(int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&counting_sem);
    return 0;
}

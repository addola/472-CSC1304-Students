import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

public class ThreadPoolDemo {

    private static final int NUM_TASKS = 10000;
    private static final int THREADS_IN_POOL = 20;
    // A tiny task that burns a few CPU cycles
    private static void performTask() {
        Math.pow(123.456, 789.012); 
    }

    public static void main(String[] args) throws InterruptedException {
        System.out.println("--- Java Thread Pool Performance ---");
        System.out.println("Processing " + NUM_TASKS + " tasks.\n");

        // --- TEST 1: Thread-Per-Task (The "Bad" Way) ---
        long start = System.nanoTime();
        
        Thread[] threads = new Thread[NUM_TASKS];
        for (int i = 0; i < NUM_TASKS; i++) {
            threads[i] = new Thread(ThreadPoolDemo::performTask);
            threads[i].start();
        }
        
        // Wait for all to finish
        for (Thread t : threads) {
            t.join();
        }
        
        long durationWithNewThreads = System.nanoTime() - start;
        System.out.printf("Time (New Threads):  %.4f seconds\n", durationWithNewThreads / 1e9);

        // --- TEST 2: Thread Pool (The "Good" Way) ---
        start = System.nanoTime();
        
        // Create a pool with 8 re-usable threads
        ExecutorService pool = Executors.newFixedThreadPool(THREADS_IN_POOL);
        
        for (int i = 0; i < NUM_TASKS; i++) {
            pool.submit(ThreadPoolDemo::performTask);
        }
        
        pool.shutdown();
        pool.awaitTermination(1, TimeUnit.HOURS);
        
        long durationWithPool = System.nanoTime() - start;
        System.out.printf("Time (Thread Pool):  %.4f seconds\n", durationWithPool / 1e9);

        // --- Result ---
        double ratio = (double) durationWithNewThreads / durationWithPool;
        System.out.printf("\nSpeedup: %.1fx faster with Thread Pool\n", ratio);
    }
}

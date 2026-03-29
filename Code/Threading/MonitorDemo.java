import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

class Counter {
    private int count = 0;

    // Reset for the next test
    public void reset() {
        this.count = 0;
    }

    public int getCount() {
        return this.count;
    }

    /**
     * UNSAFE METHOD
     * Multiple threads can enter this method at the exact same time.
     * Race condition occurs here:
     * Thread A reads count (5)
     * Thread B reads count (5)
     * Thread A writes (6)
     * Thread B writes (6) -> We lost an increment!
     */
    public void incrementUnsafe() {
        count++; 
    }

    /**
     * SAFE METHOD (Synchronized)
     * The 'synchronized' keyword acts as a Mutex.
     * When Thread A enters this method, it "locks" the Counter object.
     * Thread B must wait outside until Thread A finishes.
     */
    public synchronized void incrementSafe() {
        count++;
    }
}

public class MutexDemo {

    // Configuration
    private static final int NUM_THREADS = 10;
    private static final int INCREMENTS_PER_THREAD = 10000;
    private static final int EXPECTED_COUNT = NUM_THREADS * INCREMENTS_PER_THREAD;

    public static void main(String[] args) throws InterruptedException {
        Counter counter = new Counter();

        System.out.println("--- Java Mutex / Synchronization Demo ---\n");

        // 1. Run the Unsafe Test
        runTest("Non-Synchronized (Unsafe)", counter, false);

        // Reset counter for the next test
        counter.reset();

        // 2. Run the Safe Test
        runTest("Synchronized (Safe)", counter, true);
    }

    private static void runTest(String testName, Counter counter, boolean useSafeMethod) throws InterruptedException {
        System.out.println("Running: " + testName);
        
        // Create a thread pool to manage our threads
        ExecutorService executor = Executors.newFixedThreadPool(NUM_THREADS);
        
        long startTime = System.currentTimeMillis();

        // Submit tasks to the thread pool
        for (int i = 0; i < NUM_THREADS; i++) {
            executor.submit(() -> {
                for (int j = 0; j < INCREMENTS_PER_THREAD; j++) {
                    if (useSafeMethod) {
                        counter.incrementSafe();
                    } else {
                        counter.incrementUnsafe();
                    }
                }
            });
        }

        // shut down the executor and wait for all tasks to finish
        executor.shutdown();
        executor.awaitTermination(1, TimeUnit.MINUTES);
        
        long endTime = System.currentTimeMillis();

        // Results
        int actualCount = counter.getCount();
        System.out.println("Expected: " + EXPECTED_COUNT);
        System.out.println("Actual:   " + actualCount);
        
        if (actualCount == EXPECTED_COUNT) {
            System.out.println("Result:   SUCCESS");
        } else {
            System.out.println("Result:   FAILURE (Lost " + (EXPECTED_COUNT - actualCount) + " updates)");
        }
        System.out.println("Time:     " + (endTime - startTime) + "ms");
        System.out.println("------------------------------------------\n");
    }
}

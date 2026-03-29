import threading
import time
from concurrent.futures import ThreadPoolExecutor

NUM_TASKS = 10000  # Lower count for Python as it's slower

def tiny_task():
    # Simulate a small amount of work
    return 1 + 1

def run_thread_per_task():
    threads = []
    for _ in range(NUM_TASKS):
        t = threading.Thread(target=tiny_task)
        t.start()
        threads.append(t)
    for t in threads:
        t.join()

def run_thread_pool():
    # A pool of 8 threads handling the queue
    with ThreadPoolExecutor(max_workers=8) as executor:
        for _ in range(NUM_TASKS):
            executor.submit(tiny_task)

if __name__ == "__main__":
    print(f"--- Python Thread Pool Benchmark ({NUM_TASKS} tasks) ---")

    # Measure Thread-Per-Task
    start = time.time()
    run_thread_per_task()
    duration_new = time.time() - start
    print(f"Time (New Threads): {duration_new:.4f}s")

    # Measure Thread Pool
    start = time.time()
    run_thread_pool()
    duration_pool = time.time() - start
    print(f"Time (Thread Pool): {duration_pool:.4f}s")

    print(f"Speedup: {duration_new / duration_pool:.1f}x")

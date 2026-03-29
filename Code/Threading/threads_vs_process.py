import threading
import multiprocessing
import time
import os

# Configuration
NUM_WORKERS = 1000  # Number of threads/processes to create

def do_nothing():
    """
    A minimal task. We want to measure the overhead of 
    creation/destruction, not the execution time of the task.
    """  
    pass

def run_threads():
    """
    Creates and runs NUM_WORKERS threads.
    """
    threads = []
    start_time = time.time()

    # 1. Create and Start
    for _ in range(NUM_WORKERS):
        t = threading.Thread(target=do_nothing)
        t.start()
        threads.append(t)

    # 2. Join (Wait for completion)
    for t in threads:
        t.join()

    return time.time() - start_time

def run_processes():
    """
    Creates and runs NUM_WORKERS processes.
    On Linux, this uses the fork() system call under the hood.
    """
    processes = []
    start_time = time.time()

    # 1. Create and Start
    for _ in range(NUM_WORKERS):
        p = multiprocessing.Process(target=do_nothing)
        p.start()
        processes.append(p)

    # 2. Join (Wait for completion)
    for p in processes:
        p.join()

    return time.time() - start_time

if __name__ == "__main__":
    # Ensure we are using 'fork' start method (default on Linux)
    # just to be explicit about what we are testing.
    try:
        multiprocessing.set_start_method('fork')
    except RuntimeError:
        pass # Context already set

    print(f"--- Benchmarking Overhead (N={NUM_WORKERS}) ---\n")

    # --- Test Threads ---
    print(f"Starting {NUM_WORKERS} Threads...")
    thread_time = run_threads()
    print(f"Threads Finished. Time: {thread_time:.4f} seconds\n")

    # --- Test Processes ---
    print(f"Starting {NUM_WORKERS} Processes (calling fork)...")
    print("This might take a moment...")
    process_time = run_processes()
    print(f"Processes Finished. Time: {process_time:.4f} seconds\n")

    # --- Comparison ---
    ratio = process_time / thread_time
    print("-" * 30)
    print(f"Results Summary:")
    print(f"Threads:   {thread_time:.4f}s")
    print(f"Processes: {process_time:.4f}s")
    print("-" * 30)
    print(f"Processes were {ratio:.1f}x slower to create than threads.")

import threading
import time
import random

# --- Configuration ---
NUM_THREADS = 10        # Number of people trying to count
INCREMENTS = 10000      # How many times each person counts
EXPECTED_TOTAL = NUM_THREADS * INCREMENTS

# Shared Global Variable
counter = 0

# The Mutex (Lock)
lock = threading.Lock()

def increment_unsafe():
    """
    Simulates a race condition with random timing.
    The error count will vary every time you run this.
    """
    global counter
    for _ in range(INCREMENTS):
        # 1. READ
        current_val = counter
        
        # 2. CHAOS (Random Sleep)
        # We pause randomly to force the OS to switch threads 
        # at the worst possible moment.
        if random.random() < 0.001:
            time.sleep(0.0001)
            
        # 3. WRITE
        counter = current_val + 1

def increment_safe():
    """
    Uses a Mutex to protect the operation.
    Even with the random chaos inside, data remains correct.
    """
    global counter
    for _ in range(INCREMENTS):
        # LOCK: Only one thread can enter this block at a time
        
        #with defines __enter__ & __exit__ code.
        # Entry: lock.acquire()
        # Exit: lock.release()
        with lock:
            current_val = counter
            
            # Even if we sleep here, we HOLD the lock.
            # No one else can touch 'counter' until we wake up and finish.
            if random.random() < 0.001:
                time.sleep(0.0001)
                
            counter = current_val + 1
        # UNLOCK (Automatic due to 'with' statement)

def run_test(test_name, worker_func):
    global counter
    counter = 0  # Reset counter before starting
    
    print(f"--- Running {test_name} ---")
    
    threads = []
    start_time = time.time()
    
    # Create and start threads
    for _ in range(NUM_THREADS):
        t = threading.Thread(target=worker_func)
        threads.append(t)
        t.start()
        
    # Wait for all threads to finish
    for t in threads:
        t.join()
        
    duration = time.time() - start_time
    
    print(f"Expected: {EXPECTED_TOTAL}")
    print(f"Actual:   {counter}")
    
    if counter == EXPECTED_TOTAL:
        print("Result:   ✅ SUCCESS (Perfect Match)")
    else:
        diff = EXPECTED_TOTAL - counter
        print(f"Result:   ❌ FAILURE (Lost {diff} updates)")
        
    print(f"Duration: {duration:.4f} seconds\n")

if __name__ == "__main__":
    print(f"Comparison: {NUM_THREADS} threads counting to {INCREMENTS} each.\n")
    
    # 1. The Broken Version (Variable Errors)
    run_test("Unsafe Test (No Mutex)", increment_unsafe)
    
    # 2. The Fixed Version (Always Correct)
    run_test("Safe Test (With Mutex)", increment_safe)

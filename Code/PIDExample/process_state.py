#!/usr/bin/env python3
import time
import os
import sys

def get_process_state(pid):
    """
    Reads the process state from /proc/<pid>/status.
    Returns the state code and description, or None if process doesn't exist.
    """
    try:
        with open(f"/proc/{pid}/status", "r") as f:
            for line in f:
                if line.startswith("State:"):
                    # Example line: "State:\tS (sleeping)"
                    parts = line.split("\t")
                    if len(parts) >= 2:
                        return parts[1].strip()
        return None
    except FileNotFoundError:
        return None  # Process no longer exists
    except Exception as e:
        print(f"Error reading process state: {e}")
        return None

def monitor_process(pid, interval=1.0):
    """
    Monitors the process state and prints whenever it changes.
    """
    last_state = None
    print(f"Monitoring PID {pid} every {interval} seconds... (Press Ctrl+C to stop)")

    try:
        while True:
            state = get_process_state(pid)
            if state is None:
                if last_state is not None:
                    print(f"[PID {pid}] Process terminated.")
                break

            if state != last_state:
                print(f"[PID {pid}] State changed: {state}")
                last_state = state

            time.sleep(interval)
    except KeyboardInterrupt:
        print("\nMonitoring stopped by user.")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <PID>")
        sys.exit(1)

    try:
        pid = int(sys.argv[1])
        if pid <= 0:
            raise ValueError
    except ValueError:
        print("Error: PID must be a positive integer.")
        sys.exit(1)

    if not os.path.exists(f"/proc/{pid}"):
        print(f"Error: No process with PID {pid} found.")
        sys.exit(1)

    monitor_process(pid)

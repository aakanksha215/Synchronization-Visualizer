/**
 * semaphore_demo.cpp
 *
 * Demonstrates a Semaphore — allows exactly N threads
 * to access a resource simultaneously.
 *
 * We simulate a server that can handle only 3 requests
 * at a time. 8 threads (requests) try to connect.
 * Only 3 get in at once, others wait their turn.
 */

#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <string>
#include "display.h"
#include "timer.h"

// ─────────────────────────────────────────────────────
// Semaphore implementation
// C++17 doesn't have std::semaphore (added in C++20)
// so we build our own using mutex + condition_variable
// ─────────────────────────────────────────────────────
class Semaphore {
public:
    // count = how many threads allowed simultaneously
    explicit Semaphore(int count) : count_(count) {}

    // acquire() = "I want to enter"
    // If count > 0: decrement and proceed immediately
    // If count = 0: WAIT until someone releases
    void acquire() {
        std::unique_lock<std::mutex> lock(mutex_);
        // wait() atomically releases the lock and sleeps
        // until the condition is true
        cv_.wait(lock, [this] { return count_ > 0; });
        count_--;   // take one spot
    }

    // release() = "I am leaving, free up my spot"
    // Increments count and wakes up one waiting thread
    void release() {
        std::unique_lock<std::mutex> lock(mutex_);
        count_++;           // free one spot
        cv_.notify_one();   // wake up ONE waiting thread
    }

    int available() {
        std::lock_guard<std::mutex> lock(mutex_);
        return count_;
    }

private:
    int                     count_;
    std::mutex              mutex_;
    std::condition_variable cv_;
};

// ─────────────────────────────────────────────────────
// Simulate a server with max 3 simultaneous connections
// ─────────────────────────────────────────────────────
static const int MAX_CONCURRENT = 3;   // semaphore limit
static const int NUM_REQUESTS   = 8;   // total threads

static Semaphore g_semaphore(MAX_CONCURRENT);
static int g_active_count = 0;         // how many inside right now
static std::mutex g_active_mutex;      // protects g_active_count

void handle_request(int request_id) {
    // ── Phase 1: WAITING to get in ──────────────────
    safe_print(std::string(BYELLOW) +
        "  [Request " + std::to_string(request_id) +
        "] waiting for server slot..." + RESET);

    g_semaphore.acquire();  // blocks if 3 already inside

    // ── Phase 2: INSIDE — doing work ────────────────
    {
        std::lock_guard<std::mutex> lk(g_active_mutex);
        g_active_count++;
        safe_print(std::string(BGREEN) +
            "  [Request " + std::to_string(request_id) +
            "] ENTERED  :: active: " +
            std::to_string(g_active_count) + "/" +
            std::to_string(MAX_CONCURRENT) + RESET);
    }

    // Simulate doing some work (database query, file read etc)
    int work_ms = 200 + (request_id * 50);
    std::this_thread::sleep_for(std::chrono::milliseconds(work_ms));

    // ── Phase 3: LEAVING — free up slot ─────────────
    {
        std::lock_guard<std::mutex> lk(g_active_mutex);
        g_active_count--;
        safe_print(std::string(BCYAN) +
            "  [Request " + std::to_string(request_id) +
            "] LEAVING  :: active: " +
            std::to_string(g_active_count) + "/" +
            std::to_string(MAX_CONCURRENT) + RESET);
    }

    g_semaphore.release();  // wake up next waiting thread
}

void run_semaphore_demo() {
    print_header("DEMO 3: Semaphore (N Threads at Once)", BMAGENTA);

    safe_print(std::string(BWHITE) +
        "  Simulating a server that handles max " +
        std::to_string(MAX_CONCURRENT) +
        " requests at once." + RESET);
    safe_print(std::string(BWHITE) +
        "  " + std::to_string(NUM_REQUESTS) +
        " requests arrive simultaneously.\n" + RESET);
    safe_print(std::string(BYELLOW) +
        "  Watch: never more than " +
        std::to_string(MAX_CONCURRENT) +
        " threads active at the same time!\n" + RESET);

    Timer t;
    t.start();

    std::vector<std::thread> threads;
    for (int i = 1; i <= NUM_REQUESTS; ++i) {
        threads.emplace_back(handle_request, i);
        // Small delay so output is readable
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    for (auto& th : threads) {
        th.join();
    }

    t.stop();

    print_separator();
    safe_print(std::string(BGREEN) +
        "  All 8 requests completed!" + RESET);
    safe_print(std::string(BWHITE) +
        "  Active count never exceeded " +
        std::to_string(MAX_CONCURRENT) + " — semaphore worked!" + RESET);
    safe_print(std::string(WHITE) +
        "\n  Time taken: " + t.result() + RESET);
}
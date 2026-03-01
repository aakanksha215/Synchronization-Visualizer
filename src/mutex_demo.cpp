/**
 * mutex_demo.cpp
 *
 * Fixes the race condition using a std::mutex.
 * Same 4 threads, same 1,000,000 increments each.
 * But now only ONE thread can increment at a time.
 *
 * Result: always exactly 4,000,000. Every single run.
 */

#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include "display.h"
#include "timer.h"

// ─────────────────────────────────────────────────────
// Same shared counter as before
// ─────────────────────────────────────────────────────
static long long g_safe_counter = 0;

// ─────────────────────────────────────────────────────
// THE FIX: a mutex that guards the counter.
// Only one thread can lock this at a time.
// All others block (wait) until it's unlocked.
// ─────────────────────────────────────────────────────
static std::mutex g_counter_mutex;

static const int INCREMENTS_PER_THREAD = 1000000;
static const int NUM_THREADS           = 4;

// ─────────────────────────────────────────────────────
// Safe increment function — now uses mutex
// ─────────────────────────────────────────────────────
void safe_increment(int thread_id) {
    print_thread_bar(thread_id, "RUNNING ", BGREEN, 10);

    for (int i = 0; i < INCREMENTS_PER_THREAD; ++i) {

        // std::lock_guard is the modern C++ way to use a mutex.
        // It LOCKS the mutex when created.
        // It AUTOMATICALLY UNLOCKS when it goes out of scope.
        // This means even if an exception is thrown, it unlocks.
        // This pattern is called RAII (Resource Acquisition Is Initialization).
        std::lock_guard<std::mutex> lock(g_counter_mutex);

        g_safe_counter++;   // ← now protected, only 1 thread here at a time

    }   // ← lock_guard destroyed here, mutex automatically unlocked

    print_thread_bar(thread_id, "DONE    ", BCYAN, 10);
}

// ─────────────────────────────────────────────────────
// Run the mutex demo
// ─────────────────────────────────────────────────────
void run_mutex_demo() {
    print_header("DEMO 2: Mutex (Safe Increment)", BGREEN);

    safe_print(std::string(BWHITE) +
        "  Same 4 threads, same " +
        std::to_string(INCREMENTS_PER_THREAD) +
        " increments each." + RESET);
    safe_print(std::string(BWHITE) +
        "  But now a mutex protects the counter.\n" + RESET);
    safe_print(std::string(BYELLOW) +
        "  Notice: it will be slower than the race condition." + RESET);
    safe_print(std::string(BYELLOW) +
        "  That is the COST of safety.\n" + RESET);

    g_safe_counter = 0;

    Timer t;
    t.start();

    std::vector<std::thread> threads;
    for (int i = 1; i <= NUM_THREADS; ++i) {
        threads.emplace_back(safe_increment, i);
    }
    for (auto& th : threads) {
        th.join();
    }

    t.stop();

    print_separator();
    safe_print(std::string(BWHITE) + "  RESULT:" + RESET);
    print_result(
        (long long)NUM_THREADS * INCREMENTS_PER_THREAD,
        g_safe_counter
    );

    safe_print(std::string(BGREEN) +
        "  Mutex guarantees correctness every single run!" + RESET);
    safe_print(std::string(BYELLOW) +
        "  But notice the time — locking has a cost." + RESET);
    safe_print(std::string(WHITE) +
        "\n  Time taken: " + t.result() + RESET);

    // ─────────────────────────────────────────────────
    // Explain the speed tradeoff
    // ─────────────────────────────────────────────────
    safe_print(std::string(BWHITE) + "\n  WHY IS IT SLOWER?" + RESET);
    safe_print(std::string(WHITE) +
        "  With mutex, threads spend most of their time\n"
        "  WAITING for the lock instead of doing work.\n"
        "  Effectively only 1 thread works at a time.\n"
        "  Multithreading advantage = zero here.\n"
        "  Solution: lock only when necessary,\n"
        "  keep locked sections as SHORT as possible." + RESET);
}
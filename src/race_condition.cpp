/**
 * race_condition.cpp
 * 
 * Demonstrates a Race Condition — what happens when multiple
 * threads share data with NO protection whatsoever.
 *
 * 4 threads each increment a counter 2500 times.
 * Expected final value: 10000
 * Actual final value:   LESS than 10000 (random each run)
 */

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "display.h"
#include "timer.h"

// ─────────────────────────────────────────────────────
// This is the SHARED variable all threads will fight over.
// 'volatile' tells the compiler: don't optimize this away,
// always read/write it from actual memory.
// ─────────────────────────────────────────────────────
static volatile long long g_counter = 0;

// How many times each thread increments
static const int INCREMENTS_PER_THREAD = 1000000;
static const int NUM_THREADS           = 4;

// ─────────────────────────────────────────────────────
// This is the function each thread runs.
// It just increments g_counter in a loop.
// No locks. No protection. Pure chaos.
// ─────────────────────────────────────────────────────
void unsafe_increment(int thread_id) {
    // Show thread starting
    print_thread_bar(thread_id, "RUNNING ", BGREEN, 10);

    // Do the increments — THIS IS WHERE THE RACE HAPPENS
    for (int i = 0; i < INCREMENTS_PER_THREAD; ++i) {
        g_counter++;   // ← READ, ADD, WRITE — not atomic!
    }

    // Show thread finished
    print_thread_bar(thread_id, "DONE    ", BCYAN, 10);
}

// ─────────────────────────────────────────────────────
// Run the race condition demo
// Called from main.cpp
// ─────────────────────────────────────────────────────
void run_race_condition() {
    print_header("DEMO 1: Race Condition (No Protection)", BRED);

    safe_print(std::string(BWHITE) +
        "  4 threads each increment a counter " +
        std::to_string(INCREMENTS_PER_THREAD) + " times." + RESET);
    safe_print(std::string(BWHITE) +
        "  Expected result: " + RESET +
        BGREEN + std::to_string(NUM_THREADS * INCREMENTS_PER_THREAD) + RESET);
    safe_print(std::string(BYELLOW) +
        "  Watch what actually happens...\n" + RESET);

    // Reset counter before starting
    g_counter = 0;

    // ─────────────────────────────────
    // Create 4 threads
    // Each thread runs unsafe_increment
    // All start almost simultaneously
    // ─────────────────────────────────
    Timer t;
    t.start();

    std::vector<std::thread> threads;

    for (int i = 1; i <= NUM_THREADS; ++i) {
        // std::thread creates a new thread that runs
        // unsafe_increment(i) concurrently
        threads.emplace_back(unsafe_increment, i);
    }

    // ─────────────────────────────────
    // Wait for ALL threads to finish
    // join() blocks until that thread
    // has completed its work
    // ─────────────────────────────────
    for (auto& t : threads) {
        t.join();
    }

    t.stop();

    // Show the corrupted result
    print_separator();
    safe_print(std::string(BWHITE) + "  RESULT:" + RESET);
    print_result(
        (long long)NUM_THREADS * INCREMENTS_PER_THREAD,
        g_counter
    );

    safe_print(std::string(BYELLOW) +
        "  Why? Threads overwrote each other's increments!" + RESET);
    safe_print(std::string(BYELLOW) +
        "  Each run gives a DIFFERENT wrong answer." + RESET);
    safe_print(std::string(WHITE) +
        "\n  Time taken: " + t.result() + RESET);
}
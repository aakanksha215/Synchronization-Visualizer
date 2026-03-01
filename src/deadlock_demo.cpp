/**
 * deadlock_demo.cpp
 *
 * Demonstrates a Deadlock — two threads frozen forever,
 * each waiting for a lock the other holds.
 *
 * Then shows the FIX: always lock mutexes in the same order.
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <atomic>
#include "display.h"
#include "timer.h"

// ─────────────────────────────────────────────────────
// Two shared resources, each protected by its own mutex
// Think of them as: Account A and Account B
// Thread 1 wants to transfer A→B (locks A then B)
// Thread 2 wants to transfer B→A (locks B then A)
// ─────────────────────────────────────────────────────
static std::mutex g_mutex1;   // protects Resource 1
static std::mutex g_mutex2;   // protects Resource 2

// Flag to detect if deadlock occurred
static std::atomic<bool> g_deadlock_detected{false};

// ─────────────────────────────────────────────────────
// Thread 1: locks mutex1 FIRST, then mutex2
// ─────────────────────────────────────────────────────
void thread_a_deadlock() {
    safe_print(std::string(BGREEN) +
        "  [Thread A] Locking Resource 1..." + RESET);

    std::lock_guard<std::mutex> lock1(g_mutex1);  // grabs mutex1

    safe_print(std::string(BGREEN) +
        "  [Thread A] Got Resource 1! Now wants Resource 2..." + RESET);

    // Small sleep — gives Thread B time to grab mutex2
    // This makes the deadlock happen reliably
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    safe_print(std::string(BYELLOW) +
        "  [Thread A] Waiting for Resource 2... (Thread B has it!)" + RESET);

    std::lock_guard<std::mutex> lock2(g_mutex2);  // BLOCKS HERE FOREVER

    // We never reach this line during deadlock
    safe_print(std::string(BGREEN) +
        "  [Thread A] Got both resources! Done." + RESET);
}

// ─────────────────────────────────────────────────────
// Thread 2: locks mutex2 FIRST, then mutex1
// OPPOSITE ORDER from Thread 1 — this causes deadlock
// ─────────────────────────────────────────────────────
void thread_b_deadlock() {
    safe_print(std::string(BRED) +
        "  [Thread B] Locking Resource 2..." + RESET);

    std::lock_guard<std::mutex> lock2(g_mutex2);  // grabs mutex2

    safe_print(std::string(BRED) +
        "  [Thread B] Got Resource 2! Now wants Resource 1..." + RESET);

    // Small sleep — gives Thread A time to grab mutex1
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    safe_print(std::string(BYELLOW) +
        "  [Thread B] Waiting for Resource 1... (Thread A has it!)" + RESET);

    std::lock_guard<std::mutex> lock1(g_mutex1);  // BLOCKS HERE FOREVER

    // We never reach this line during deadlock
    safe_print(std::string(BRED) +
        "  [Thread B] Got both resources! Done." + RESET);
}

// ─────────────────────────────────────────────────────
// THE FIX: both threads lock in the SAME order
// Thread A: mutex1 → mutex2
// Thread B: mutex1 → mutex2  (same order now!)
// ─────────────────────────────────────────────────────
void thread_a_fixed() {
    safe_print(std::string(BGREEN) +
        "  [Thread A] Locking Resource 1 first..." + RESET);

    std::lock_guard<std::mutex> lock1(g_mutex1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    safe_print(std::string(BGREEN) +
        "  [Thread A] Now locking Resource 2..." + RESET);

    std::lock_guard<std::mutex> lock2(g_mutex2);

    safe_print(std::string(BGREEN) +
        "  [Thread A] Got both! Working..." + RESET);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    safe_print(std::string(BGREEN) +
        "  [Thread A] Done!" + RESET);
}

void thread_b_fixed() {
    safe_print(std::string(BRED) +
        "  [Thread B] Locking Resource 1 first..." + RESET);

    // Same order as Thread A: mutex1 first, mutex2 second
    // Thread B will WAIT for mutex1 if A has it
    // But it won't cause deadlock because A will finish and release
    std::lock_guard<std::mutex> lock1(g_mutex1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    safe_print(std::string(BRED) +
        "  [Thread B] Now locking Resource 2..." + RESET);

    std::lock_guard<std::mutex> lock2(g_mutex2);

    safe_print(std::string(BRED) +
        "  [Thread B] Got both! Working..." + RESET);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    safe_print(std::string(BRED) +
        "  [Thread B] Done!" + RESET);
}

void run_deadlock_demo() {
    print_header("DEMO 4: Deadlock", BRED);

    // ── Part 1: Show the deadlock ────────────────────
    safe_print(std::string(BWHITE) +
        "  PART 1: Deadlock (opposite lock order)\n" + RESET);
    safe_print(std::string(WHITE) +
        "  Thread A locks Resource1 then wants Resource2\n"
        "  Thread B locks Resource2 then wants Resource1\n"
        "  They will freeze waiting for each other!\n" + RESET);
    safe_print(std::string(BRED) +
        "  Starting in 2 seconds :: program will FREEZE for 5s\n" + RESET);

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // We use try_lock with a timeout to SIMULATE deadlock
    // without actually freezing forever
    // (a real deadlock would hang your terminal)
    std::thread tA([] {
        safe_print(std::string(BGREEN) +
            "  [Thread A] Locking Resource 1..." + RESET);

        g_mutex1.lock();

        safe_print(std::string(BGREEN) +
            "  [Thread A] Got Resource 1! Wants Resource 2..." + RESET);

        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        safe_print(std::string(BYELLOW) +
            "  [Thread A] Trying Resource 2... BLOCKED (B has it!)" + RESET);

        // Try for 3 seconds then give up
        auto deadline = std::chrono::steady_clock::now() +
                        std::chrono::seconds(3);
        bool got = false;
        while (std::chrono::steady_clock::now() < deadline) {
            if (g_mutex2.try_lock()) { got = true; break; }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if (!got) {
            g_deadlock_detected = true;
            safe_print(std::string(BRED) +
                "  [Thread A] DEADLOCK DETECTED :: giving up after 3s!" + RESET);
        } else {
            g_mutex2.unlock();
        }
        g_mutex1.unlock();
    });

    std::thread tB([] {
        safe_print(std::string(BRED) +
            "  [Thread B] Locking Resource 2..." + RESET);

        g_mutex2.lock();

        safe_print(std::string(BRED) +
            "  [Thread B] Got Resource 2! Wants Resource 1..." + RESET);

        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        safe_print(std::string(BYELLOW) +
            "  [Thread B] Trying Resource 1... BLOCKED (A has it!)" + RESET);

        // Try for 3 seconds then give up
        auto deadline = std::chrono::steady_clock::now() +
                        std::chrono::seconds(3);
        bool got = false;
        while (std::chrono::steady_clock::now() < deadline) {
            if (g_mutex1.try_lock()) { got = true; break; }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if (!got) {
            g_deadlock_detected = true;
            safe_print(std::string(BRED) +
                "  [Thread B] DEADLOCK DETECTED :: giving up after 3s!" + RESET);
        } else {
            g_mutex1.unlock();
        }
        g_mutex2.unlock();
    });

    tA.join();
    tB.join();

    if (g_deadlock_detected) {
        safe_print(std::string(BRED) +
            "\n  DEADLOCK CONFIRMED :: both threads froze!" + RESET);
        safe_print(std::string(BYELLOW) +
            "  In a real program this would hang FOREVER." + RESET);
    }

    // ── Part 2: Show the fix ─────────────────────────
    print_separator();
    safe_print(std::string(BWHITE) +
        "\n  PART 2: Fixed (same lock order)\n" + RESET);
    safe_print(std::string(WHITE) +
        "  Both threads now lock Resource1 THEN Resource2.\n"
        "  Same order = no deadlock, ever.\n" + RESET);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // Reset mutexes
    std::thread tC(thread_a_fixed);
    std::thread tD(thread_b_fixed);
    tC.join();
    tD.join();

    print_separator();
    safe_print(std::string(BGREEN) +
        "  Both threads completed successfully!" + RESET);
    safe_print(std::string(BWHITE) +
        "\n  THE RULE: Always lock mutexes in the same order\n"
        "  across ALL threads. Never deviate." + RESET);
}
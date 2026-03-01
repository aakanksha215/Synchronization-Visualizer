#pragma once
/**
 * display.h
 * Handles all colored terminal output for the visualizer.
 * Uses ANSI escape codes — works on Windows 10+ terminals.
 */

#include <iostream>
#include <string>
#include <sstream>
#include <mutex>

// Windows API for enabling ANSI support
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// ─────────────────────────────────────────
// ANSI Color codes
// ─────────────────────────────────────────
#define RESET       "\033[0m"
#define BOLD        "\033[1m"

// Regular colors
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"

// Bright colors
#define BRED        "\033[1;31m"
#define BGREEN      "\033[1;32m"
#define BYELLOW     "\033[1;33m"
#define BBLUE       "\033[1;34m"
#define BMAGENTA    "\033[1;35m"
#define BCYAN       "\033[1;36m"
#define BWHITE      "\033[1;37m"

// ─────────────────────────────────────────
// Global print mutex
// Prevents two threads printing at the
// same time and garbling the output
// ─────────────────────────────────────────
inline std::mutex g_print_mutex;

// ─────────────────────────────────────────
// Thread-safe print function
// Any thread can call this safely
// ─────────────────────────────────────────
inline void safe_print(const std::string& msg) {
    std::lock_guard<std::mutex> lock(g_print_mutex);
    std::cout << msg << "\n";
}

// ─────────────────────────────────────────
// Enable ANSI colors on Windows terminal
// Call this once at the start of main()
// ─────────────────────────────────────────
inline void enable_ansi_colors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

// ─────────────────────────────────────────
// Print a section header like:
// ══════════════════════════════
//   DEMO 1: Race Condition
// ══════════════════════════════
// ─────────────────────────────────────────
inline void print_header(const std::string& title, const std::string& color = BCYAN) {
    std::string line(50, '=');
    std::lock_guard<std::mutex> lock(g_print_mutex);
    std::cout << "\n" << color << line << RESET << "\n"
              << color << "  " << title << RESET << "\n"
              << color << line << RESET << "\n\n";
}

// ─────────────────────────────────────────
// Print a thread status bar like:
// [Thread 1] ██████████ RUNNING
// ─────────────────────────────────────────
inline void print_thread_bar(int thread_id,
                              const std::string& status,
                              const std::string& color,
                              int fill = 10) {
    std::string bar(fill, (char)0xDB);        // filled block █
    std::string empty(10 - fill, (char)0xB1); // empty block ░

    std::ostringstream ss;
    ss << color
       << "  [Thread " << thread_id << "] "
       << bar << empty
       << "  " << status
       << RESET;

    std::lock_guard<std::mutex> lock(g_print_mutex);
    std::cout << ss.str() << "\n";
}

// ─────────────────────────────────────────
// Print a separator line
// ─────────────────────────────────────────
inline void print_separator() {
    std::lock_guard<std::mutex> lock(g_print_mutex);
    std::cout << CYAN << std::string(50, '-') << RESET << "\n";
}

// ─────────────────────────────────────────
// Print result comparison:
// Expected: 10000   Got: 9847   ✗ WRONG
// ─────────────────────────────────────────
inline void print_result(long long expected, long long got) {
    std::lock_guard<std::mutex> lock(g_print_mutex);
    std::cout << "\n"
              << BWHITE << "  Expected : " << RESET
              << BGREEN << expected << RESET << "\n"
              << BWHITE << "  Got      : " << RESET;

    if (got == expected) {
        std::cout << BGREEN << got << "  CORRECT" << RESET << "\n";
    } else {
        std::cout << BRED << got << "  WRONG  (lost "
                  << (expected - got) << ")" << RESET << "\n";
    }
    std::cout << "\n";
}
#pragma once
/**
 * timer.h
 * Simple high-resolution timer using C++17 chrono.
 * Used to measure exactly how long each demo takes.
 */

#include <chrono>
#include <string>
#include <sstream>
#include <iomanip>

class Timer {
public:
    // Start the timer
    void start() {
        start_ = std::chrono::high_resolution_clock::now();
    }

    // Stop and return elapsed milliseconds
    double stop() {
        auto end = std::chrono::high_resolution_clock::now();
        elapsed_ms_ = std::chrono::duration<double, std::milli>(end - start_).count();
        return elapsed_ms_;
    }

    // Get last measured time as a formatted string
    std::string result() const {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(2) << elapsed_ms_ << " ms";
        return ss.str();
    }

private:
    std::chrono::high_resolution_clock::time_point start_;
    double elapsed_ms_ = 0.0;
};
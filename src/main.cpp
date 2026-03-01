#include <iostream>
#include "display.h"
#include "timer.h"

void run_race_condition();
void run_mutex_demo();
void run_semaphore_demo();
void run_deadlock_demo();

int main() {
    enable_ansi_colors();

    print_header("THREAD SYNCHRONIZATION VISUALIZER", BCYAN);

    safe_print(std::string(BWHITE) +
        "  Demonstrates what happens when threads share\n"
        "  data — with and without protection.\n" + RESET);

    run_race_condition();

    safe_print(std::string(BCYAN) +
        "\n  Press Enter for Demo 2: Mutex..." + RESET);
    std::cin.get();

    run_mutex_demo();

    safe_print(std::string(BCYAN) +
        "\n  Press Enter for Demo 3: Semaphore..." + RESET);
    std::cin.get();

    run_semaphore_demo();

    safe_print(std::string(BCYAN) +
        "\n  Press Enter for Demo 4: Deadlock..." + RESET);
    std::cin.get();

    run_deadlock_demo();

    safe_print(std::string(BCYAN) +
        "\n  Press Enter to exit..." + RESET);
    std::cin.get();

    return 0;
}
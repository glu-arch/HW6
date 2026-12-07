#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

#include "RedBlackTree.h"

// Based on the course's SpeedTestStarterCode.cpp and Assignment 6 Part 2.
// Implementation assistance: OpenAI Codex.

int main() {
    using Clock = std::chrono::steady_clock;
    using Microseconds = std::chrono::duration<double, std::micro>;

    constexpr int initialIds = 3700000;
    constexpr int dailyChanges = 5;
    RedBlackTree tree;

    const auto buildStart = Clock::now();
    for (int id = 0; id < initialIds; ++id) {
        tree.Insert(id);
    }
    const std::chrono::duration<double> buildTime = Clock::now() - buildStart;
    std::cout << "Collected " << tree.Size() << " ID numbers in "
              << std::fixed << std::setprecision(6) << buildTime.count() << " seconds.\n";

    std::mt19937 random(std::random_device{}());
    // Leave room for unused IDs so both phases can find candidates quickly.
    std::uniform_int_distribution<int> pickId(0, 2 * initialIds - 1);
    std::cout << std::setprecision(3);

    // Check membership before starting the timer to measure only the tree operation.
    for (int removed = 0; removed < dailyChanges;) {
        const int id = pickId(random);
        if (tree.Contains(id)) {
            const auto start = Clock::now();
            tree.Remove(id);
            const Microseconds elapsed = Clock::now() - start;
            ++removed;
            std::cout << "Remove(" << id << "): " << elapsed.count() << " us\n";
        }
    }

    for (int inserted = 0; inserted < dailyChanges;) {
        const int id = pickId(random);
        if (!tree.Contains(id)) {
            const auto start = Clock::now();
            tree.Insert(id);
            const Microseconds elapsed = Clock::now() - start;
            ++inserted;
            std::cout << "Insert(" << id << "): " << elapsed.count() << " us\n";
        }
    }
}

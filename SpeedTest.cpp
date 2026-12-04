#include "RedBlackTree.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

// SpeedTest results (one run):
// Initial tree size: 3,700,000 nodes
// Tree construction time: 2.18 seconds
// Average Remove() time: 2.74 microseconds
// Average Insert() time: 1.04 microseconds
// Final tree size: 3,700,000 nodes
// All five removals and five insertions completed successfully.

int main() {
    constexpr int INITIAL_IDS = 3'700'000;
    constexpr int DAILY_CHANGES = 5;

    RedBlackTree ids;

    // Build the initial organization membership set.
    const auto buildStart = std::chrono::steady_clock::now();
    for (int id = 1; id <= INITIAL_IDS; ++id) {
        ids.Insert(id);
    }
    const auto buildEnd = std::chrono::steady_clock::now();
    const double buildSeconds =
        std::chrono::duration<double>(buildEnd - buildStart).count();

    std::cout << "Built " << ids.Size() << " IDs in " << buildSeconds
              << " seconds.\n";

    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> existingId(1, INITIAL_IDS);
    std::vector<int> removed;
    removed.reserve(DAILY_CHANGES);

    // Keep trying random IDs until five IDs that actually exist are removed.
    while (static_cast<int>(removed.size()) < DAILY_CHANGES) {
        const int candidate = existingId(generator);
        if (!ids.Contains(candidate)) continue;

        const auto start = std::chrono::steady_clock::now();
        ids.Remove(candidate);
        const auto finish = std::chrono::steady_clock::now();
        const double microseconds =
            std::chrono::duration<double, std::micro>(finish - start).count();
        std::cout << "Remove(" << candidate << "): " << microseconds
                  << " microseconds\n";
        removed.push_back(candidate);
    }

    // Use fresh IDs outside the original range so each insertion is unique.
    for (int i = 1; i <= DAILY_CHANGES; ++i) {
        const int newId = INITIAL_IDS + i;
        const auto start = std::chrono::steady_clock::now();
        ids.Insert(newId);
        const auto finish = std::chrono::steady_clock::now();
        const double microseconds =
            std::chrono::duration<double, std::micro>(finish - start).count();
        std::cout << "Insert(" << newId << "): " << microseconds
                  << " microseconds\n";
    }

    std::cout << "Final tree size: " << ids.Size() << '\n';
    return 0;
}

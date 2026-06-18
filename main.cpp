#include <iostream>
#include <cstdlib>
#include <ctime>
#include "LRUCache.h"
#include "LFUCache.h"
#include "Simulator.h"

// ----------------------------------------------------------------
// main.cpp — Demonstrates and stress-tests the LRU and LFU caches.
//
// Three workloads are run on each cache:
//   1. Uniform random  — keys picked uniformly at random
//   2. Hotspot / skewed — a few "hot" keys are accessed 80% of the time
//   3. Sequential scan  — keys accessed in a cycling pattern
//
// After each workload the Metric Tracker prints a report showing
// hits, misses, hit ratio, and eviction count.
// ----------------------------------------------------------------

int main() {
    // Seed the random number generator so results vary each run.
    srand((unsigned int)time(0));

    const int CACHE_SIZE = 100;    // both caches hold at most 100 entries
    const int TOTAL_OPS  = 10000;  // number of operations per workload
    const int KEY_RANGE  = 500;    // keys are in range [0, 500)

    std::cout << "============================================" << std::endl;
    std::cout << "  LRU / LFU Cache Engine — Stress Test" << std::endl;
    std::cout << "  Cache capacity : " << CACHE_SIZE << std::endl;
    std::cout << "  Operations     : " << TOTAL_OPS << " per workload" << std::endl;
    std::cout << "  Key range      : 0 .. " << KEY_RANGE - 1 << std::endl;
    std::cout << "============================================" << std::endl;

    // ===================== WORKLOAD 1: UNIFORM RANDOM =====================
    std::cout << "\n\n>>>>>>>>>> WORKLOAD 1: UNIFORM RANDOM <<<<<<<<<<" << std::endl;
    {
        LRUCache lru(CACHE_SIZE);
        LFUCache lfu(CACHE_SIZE);

        // 30% puts, 70% gets — a read-heavy workload
        Simulator::runUniform(lru, lru.getMetrics(), TOTAL_OPS, KEY_RANGE, 0.3);
        Simulator::runUniform(lfu, lfu.getMetrics(), TOTAL_OPS, KEY_RANGE, 0.3);
    }

    // ===================== WORKLOAD 2: HOTSPOT / SKEWED =====================
    std::cout << "\n\n>>>>>>>>>> WORKLOAD 2: HOTSPOT / SKEWED <<<<<<<<<<" << std::endl;
    {
        LRUCache lru(CACHE_SIZE);
        LFUCache lfu(CACHE_SIZE);

        int hotKeys = 20;          // 20 popular keys
        double hotChance = 0.8;    // 80% of accesses target these hot keys
        double putRatio = 0.3;

        Simulator::runHotspot(lru, lru.getMetrics(), TOTAL_OPS, KEY_RANGE,
                              hotKeys, hotChance, putRatio);
        Simulator::runHotspot(lfu, lfu.getMetrics(), TOTAL_OPS, KEY_RANGE,
                              hotKeys, hotChance, putRatio);
    }

    // ===================== WORKLOAD 3: SEQUENTIAL SCAN =====================
    std::cout << "\n\n>>>>>>>>>> WORKLOAD 3: SEQUENTIAL SCAN <<<<<<<<<<" << std::endl;
    {
        LRUCache lru(CACHE_SIZE);
        LFUCache lfu(CACHE_SIZE);

        Simulator::runSequential(lru, lru.getMetrics(), TOTAL_OPS, KEY_RANGE);
        Simulator::runSequential(lfu, lfu.getMetrics(), TOTAL_OPS, KEY_RANGE);
    }

    std::cout << "\n\nAll workloads complete." << std::endl;
    return 0;
}

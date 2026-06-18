#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "LRUCache.h"
#include "LFUCache.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

// Simulator — feeds thousands of randomized operations into a cache
// and prints a performance report at the end.
//
// Two workload patterns are supported:
//   1. Uniform random:  keys are picked randomly from a range.
//   2. Hotspot / skewed: a small set of "hot" keys are accessed much more
//      often than the rest, which is realistic for most real-world caches.

class Simulator {
public:
    // Run a uniform-random workload on the given cache.
    //   totalOps  : number of get/put operations to perform
    //   keyRange  : keys will be in [0, keyRange)
    //   putRatio  : fraction of operations that are put() (0.0 to 1.0)
    static void runUniform(CacheInterface& cache, const MetricTracker& metrics,
                           int totalOps, int keyRange, double putRatio) {
        std::cout << "\n--- Running UNIFORM workload on " << cache.getName()
                  << " cache (" << totalOps << " ops, key range 0.."
                  << keyRange - 1 << ") ---" << std::endl;

        for (int i = 0; i < totalOps; i++) {
            int key = rand() % keyRange;
            int value = rand() % 1000;

            // Decide whether this operation is a put or a get.
            double roll = (double)rand() / RAND_MAX;
            if (roll < putRatio) {
                cache.put(key, value);
            } else {
                cache.get(key);
            }
        }

        metrics.printReport(cache.getName());
    }

    // Run a hotspot workload where a few keys are accessed very frequently.
    //   totalOps   : number of operations
    //   keyRange   : total number of distinct keys possible
    //   hotKeys    : number of "hot" keys (will be keys 0..hotKeys-1)
    //   hotChance  : probability (0.0 to 1.0) that an operation targets a hot key
    //   putRatio   : fraction of operations that are put()
    static void runHotspot(CacheInterface& cache, const MetricTracker& metrics,
                           int totalOps, int keyRange, int hotKeys,
                           double hotChance, double putRatio) {
        std::cout << "\n--- Running HOTSPOT workload on " << cache.getName()
                  << " cache (" << totalOps << " ops, " << hotKeys
                  << " hot keys out of " << keyRange << ") ---" << std::endl;

        for (int i = 0; i < totalOps; i++) {
            int key;
            double roll = (double)rand() / RAND_MAX;

            if (roll < hotChance) {
                // Pick a hot key.
                key = rand() % hotKeys;
            } else {
                // Pick any key from the full range.
                key = rand() % keyRange;
            }

            int value = rand() % 1000;

            double opRoll = (double)rand() / RAND_MAX;
            if (opRoll < putRatio) {
                cache.put(key, value);
            } else {
                cache.get(key);
            }
        }

        metrics.printReport(cache.getName());
    }

    // Run a sequential scan (worst case for LRU with small cache).
    //   totalOps : number of operations
    //   keyRange : keys cycle through 0, 1, 2, ..., keyRange-1, 0, 1, ...
    static void runSequential(CacheInterface& cache, const MetricTracker& metrics,
                              int totalOps, int keyRange) {
        std::cout << "\n--- Running SEQUENTIAL workload on " << cache.getName()
                  << " cache (" << totalOps << " ops, cycling 0.."
                  << keyRange - 1 << ") ---" << std::endl;

        for (int i = 0; i < totalOps; i++) {
            int key = i % keyRange;
            // Alternate put and get: put on even iterations, get on odd.
            if (i % 2 == 0) {
                cache.put(key, key * 10);
            } else {
                cache.get(key);
            }
        }

        metrics.printReport(cache.getName());
    }
};

#endif // SIMULATOR_H

#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "CacheInterface.h"
#include "MetricTracker.h"
#include <list>
#include <unordered_map>
#include <string>

// LRU Cache — evicts the Least Recently Used entry when full.
//
// How it works:
//   - A doubly-linked list keeps entries ordered by recency.
//     The FRONT of the list = most recently used.
//     The BACK  of the list = least recently used.
//   - A hash map maps each key to its position (iterator) in the list
//     so we can jump to any entry in O(1) time.
//
// All get() and put() operations run in O(1) time.

class LRUCache : public CacheInterface {
public:
    LRUCache(int capacity);

    int get(int key);
    void put(int key, int value);
    std::string getName() const;

    // Access the metrics tracker (read-only).
    const MetricTracker& getMetrics() const;

private:
    int capacity_;

    // Each node in the list stores a (key, value) pair.
    std::list<std::pair<int, int>> itemsList_;

    // Maps a key -> iterator pointing to its node in itemsList_.
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> cacheMap_;

    // Tracks hits, misses, and evictions.
    MetricTracker metrics_;
};

#endif // LRU_CACHE_H

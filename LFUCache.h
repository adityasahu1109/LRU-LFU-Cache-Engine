#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include "CacheInterface.h"
#include "MetricTracker.h"
#include <list>
#include <unordered_map>
#include <string>

// LFU Cache — evicts the Least Frequently Used entry when full.
// If there's a tie in frequency, evict the least recently used among them.
//
// How it works:
//   - Each cached entry has a "frequency" counter (how many times it was accessed).
//   - Entries are grouped into buckets by frequency.
//     Each bucket is a doubly-linked list ordered by recency.
//   - We track the current minimum frequency (minFreq_) so we can
//     find the eviction candidate in O(1) time.
//
// Data structures:
//   keyNodeMap_  : key -> iterator to a Node in one of the frequency lists
//   freqListMap_ : frequency -> doubly-linked list of Nodes with that frequency
//
// All get() and put() operations run in O(1) time.

class LFUCache : public CacheInterface {
public:
    LFUCache(int capacity);

    int get(int key);
    void put(int key, int value);
    std::string getName() const;

    const MetricTracker& getMetrics() const;

private:
    // A single cache entry.
    struct Node {
        int key;
        int value;
        int freq;   // how many times this key has been accessed
    };

    int capacity_;
    int minFreq_;   // the smallest frequency currently in the cache

    // Maps key -> iterator to its Node in the corresponding frequency list.
    std::unordered_map<int, std::list<Node>::iterator> keyNodeMap_;

    // Maps frequency -> list of Nodes that have been accessed exactly that many times.
    // Within each list, the BACK is the most recently used, the FRONT is the least recent.
    std::unordered_map<int, std::list<Node>> freqListMap_;

    MetricTracker metrics_;

    // Move a node from its current frequency bucket to the next one (freq + 1).
    void increaseFreq(std::list<Node>::iterator nodeIt);
};

#endif // LFU_CACHE_H

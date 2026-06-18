#include "LRUCache.h"

LRUCache::LRUCache(int capacity) : capacity_(capacity) {}

std::string LRUCache::getName() const {
    return "LRU";
}

const MetricTracker& LRUCache::getMetrics() const {
    return metrics_;
}

int LRUCache::get(int key) {
    // Try to find the key in our hash map.
    auto it = cacheMap_.find(key);

    if (it == cacheMap_.end()) {
        // Key not found — it's a cache miss.
        metrics_.recordMiss();
        return -1;
    }

    // Key found — it's a cache hit.
    metrics_.recordHit();

    // Move the accessed node to the front of the list (most recently used).
    // splice() moves a node without copying — O(1).
    itemsList_.splice(itemsList_.begin(), itemsList_, it->second);

    return it->second->second;  // return the value
}

void LRUCache::put(int key, int value) {
    // Check if the key already exists.
    auto it = cacheMap_.find(key);

    if (it != cacheMap_.end()) {
        // Key exists — update its value and move to front.
        it->second->second = value;
        itemsList_.splice(itemsList_.begin(), itemsList_, it->second);
        return;
    }

    // Key does not exist — we need to insert a new entry.

    // If the cache is full, evict the least recently used entry (back of list).
    if ((int)itemsList_.size() == capacity_) {
        int evictedKey = itemsList_.back().first;
        cacheMap_.erase(evictedKey);
        itemsList_.pop_back();
        metrics_.recordEviction(evictedKey);
    }

    // Insert the new entry at the front (most recently used).
    itemsList_.push_front(std::make_pair(key, value));
    cacheMap_[key] = itemsList_.begin();
}

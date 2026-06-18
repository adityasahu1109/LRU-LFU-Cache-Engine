#include "LFUCache.h"

LFUCache::LFUCache(int capacity) : capacity_(capacity), minFreq_(0) {}

std::string LFUCache::getName() const {
    return "LFU";
}

const MetricTracker& LFUCache::getMetrics() const {
    return metrics_;
}

int LFUCache::get(int key) {
    auto it = keyNodeMap_.find(key);

    if (it == keyNodeMap_.end()) {
        // Key not in cache — miss.
        metrics_.recordMiss();
        return -1;
    }

    // Key found — hit.
    metrics_.recordHit();

    // Increase the frequency of this node (moves it to the next bucket).
    increaseFreq(it->second);

    return it->second->value;
}

void LFUCache::put(int key, int value) {
    if (capacity_ <= 0) return;

    // If key already exists, update its value and bump frequency.
    auto it = keyNodeMap_.find(key);
    if (it != keyNodeMap_.end()) {
        it->second->value = value;
        increaseFreq(it->second);
        return;
    }

    // Cache is full — evict the least frequently used entry.
    if ((int)keyNodeMap_.size() == capacity_) {
        // The front of the minFreq_ list is the oldest entry with the lowest frequency.
        std::list<Node>& minList = freqListMap_[minFreq_];
        int evictedKey = minList.front().key;

        keyNodeMap_.erase(evictedKey);
        minList.pop_front();
        metrics_.recordEviction(evictedKey);

        // Clean up empty frequency bucket.
        if (minList.empty()) {
            freqListMap_.erase(minFreq_);
        }
    }

    // Insert the new entry with frequency = 1.
    Node newNode;
    newNode.key = key;
    newNode.value = value;
    newNode.freq = 1;

    freqListMap_[1].push_back(newNode);

    // The iterator to the last element we just pushed.
    auto newIt = freqListMap_[1].end();
    --newIt;

    keyNodeMap_[key] = newIt;
    minFreq_ = 1;  // a new entry always has frequency 1
}

void LFUCache::increaseFreq(std::list<Node>::iterator nodeIt) {
    int oldFreq = nodeIt->freq;
    int newFreq = oldFreq + 1;

    // Copy the node data before erasing.
    Node nodeCopy = *nodeIt;
    nodeCopy.freq = newFreq;

    // Remove from the old frequency bucket.
    std::list<Node>& oldList = freqListMap_[oldFreq];
    oldList.erase(nodeIt);

    if (oldList.empty()) {
        freqListMap_.erase(oldFreq);
        // If we just emptied the minimum-frequency bucket, bump minFreq_.
        if (minFreq_ == oldFreq) {
            minFreq_ = newFreq;
        }
    }

    // Add to the new frequency bucket (at the back = most recent).
    freqListMap_[newFreq].push_back(nodeCopy);

    auto newIt = freqListMap_[newFreq].end();
    --newIt;

    keyNodeMap_[nodeCopy.key] = newIt;
}

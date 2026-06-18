#ifndef METRIC_TRACKER_H
#define METRIC_TRACKER_H

#include <iostream>
#include <string>
#include <vector>

// Tracks cache performance: hits, misses, and which keys got evicted.
class MetricTracker {
public:
    MetricTracker() : hits_(0), misses_(0) {}

    // Call this when a get() finds the key in the cache.
    void recordHit() {
        hits_++;
    }

    // Call this when a get() does NOT find the key.
    void recordMiss() {
        misses_++;
    }

    // Call this when a key is evicted to make room for a new entry.
    void recordEviction(int evictedKey) {
        evictedKeys_.push_back(evictedKey);
    }

    // --- Getters ---

    int getHits() const { return hits_; }
    int getMisses() const { return misses_; }
    int getTotalRequests() const { return hits_ + misses_; }
    int getEvictionCount() const { return (int)evictedKeys_.size(); }

    // Returns the hit ratio as a percentage (0.0 to 100.0).
    // Returns 0.0 if no requests have been made yet.
    double getHitRatio() const {
        int total = getTotalRequests();
        if (total == 0) return 0.0;
        return (double)hits_ / total * 100.0;
    }

    // Returns the last N evicted keys (or all if fewer than N exist).
    std::vector<int> getRecentEvictions(int count) const {
        int size = (int)evictedKeys_.size();
        int start = (size > count) ? size - count : 0;
        return std::vector<int>(evictedKeys_.begin() + start, evictedKeys_.end());
    }

    // Print a summary of all tracked metrics to the console.
    void printReport(const std::string& cacheName) const {
        std::cout << "\n===== " << cacheName << " Cache Metrics =====" << std::endl;
        std::cout << "Total Requests : " << getTotalRequests() << std::endl;
        std::cout << "Hits           : " << hits_ << std::endl;
        std::cout << "Misses         : " << misses_ << std::endl;
        std::cout << "Hit Ratio      : " << getHitRatio() << "%" << std::endl;
        std::cout << "Evictions      : " << getEvictionCount() << std::endl;

        // Show the last 10 evicted keys as a quick sample
        std::vector<int> recent = getRecentEvictions(10);
        if (!recent.empty()) {
            std::cout << "Last evicted   : ";
            for (int i = 0; i < (int)recent.size(); i++) {
                if (i > 0) std::cout << ", ";
                std::cout << recent[i];
            }
            std::cout << std::endl;
        }
        std::cout << "==================================" << std::endl;
    }

    // Reset all counters to zero.
    void reset() {
        hits_ = 0;
        misses_ = 0;
        evictedKeys_.clear();
    }

private:
    int hits_;
    int misses_;
    std::vector<int> evictedKeys_;
};

#endif // METRIC_TRACKER_H

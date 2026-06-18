#ifndef CACHE_INTERFACE_H
#define CACHE_INTERFACE_H

#include <string>

// Abstract base class that defines the interface for all cache engines.
// Both LRUCache and LFUCache must implement get() and put().
class CacheInterface {
public:
    // Look up a key in the cache.
    // Returns the value if found, or -1 if the key is not present.
    virtual int get(int key) = 0;

    // Insert or update a key-value pair in the cache.
    // If the cache is full, evict an entry according to the eviction policy.
    virtual void put(int key, int value) = 0;

    // Return a human-readable name for this cache type (e.g. "LRU", "LFU").
    virtual std::string getName() const = 0;

    // Virtual destructor so derived classes clean up properly.
    virtual ~CacheInterface() {}
};

#endif // CACHE_INTERFACE_H

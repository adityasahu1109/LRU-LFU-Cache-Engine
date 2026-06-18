# LRU / LFU Cache Engine — Developer Documentation

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [How to Build and Run](#2-how-to-build-and-run)
3. [Project File Structure](#3-project-file-structure)
4. [Core Concepts](#4-core-concepts)
   - [What is a Cache?](#what-is-a-cache)
   - [What is LRU (Least Recently Used)?](#what-is-lru-least-recently-used)
   - [What is LFU (Least Frequently Used)?](#what-is-lfu-least-frequently-used)
   - [Why O(1) Matters](#why-o1-matters)
5. [Data Structures Used](#5-data-structures-used)
   - [std::list (Doubly Linked List)](#stdlist-doubly-linked-list)
   - [std::unordered_map (Hash Map)](#stdunordered_map-hash-map)
   - [How They Work Together](#how-they-work-together)
6. [Class-by-Class Breakdown](#6-class-by-class-breakdown)
   - [CacheInterface (Abstract Base Class)](#cacheinterface-abstract-base-class)
   - [MetricTracker](#metrictracker)
   - [LRUCache](#lrucache)
   - [LFUCache](#lfucache)
   - [Simulator](#simulator)
7. [Detailed Code Walkthrough](#7-detailed-code-walkthrough)
   - [LRU Cache — Step by Step](#lru-cache--step-by-step)
   - [LFU Cache — Step by Step](#lfu-cache--step-by-step)
8. [Visual Examples](#8-visual-examples)
   - [LRU Cache Example](#lru-cache-example)
   - [LFU Cache Example](#lfu-cache-example)
9. [The main.cpp Driver](#9-the-maincpp-driver)
10. [Performance & Time Complexity](#10-performance--time-complexity)
11. [Glossary of C++ Keywords Used](#11-glossary-of-c-keywords-used)

---

## 1. Project Overview

This project implements two cache engines from scratch in C++:

- **LRU Cache** — When the cache is full, it removes the entry that was **used least recently** (the oldest access).
- **LFU Cache** — When the cache is full, it removes the entry that was **used least frequently** (the fewest total accesses).

Both caches store **integer keys and integer values**, support `get(key)` and `put(key, value)` operations, and guarantee **O(1) time** for every operation.

The project also includes:
- A **MetricTracker** that counts cache hits, misses, and evictions.
- A **Simulator** that stress-tests the caches with thousands of random operations and prints performance reports.

---

## 2. How to Build and Run

### Prerequisites
- A C++ compiler that supports C++11 or later (e.g., `g++`, `MinGW`, `MSVC`).

### Compile
Open a terminal in the project folder and run:

```bash
g++ main.cpp LRUCache.cpp LFUCache.cpp -o cache_demo.exe
```

That's it. No special flags needed.

### Run
```bash
./cache_demo.exe
```

You'll see output showing three different workloads running on both caches, with hit/miss/eviction stats printed for each.

---

## 3. Project File Structure

```
lru-lfu engine cache/
│
├── CacheInterface.h     →  Abstract base class (the "contract" for all caches)
├── MetricTracker.h      →  Tracks hits, misses, evictions
│
├── LRUCache.h           →  LRU cache class declaration
├── LRUCache.cpp         →  LRU cache logic (the actual algorithm)
│
├── LFUCache.h           →  LFU cache class declaration
├── LFUCache.cpp         →  LFU cache logic (the actual algorithm)
│
├── Simulator.h          →  Stress-test workload generators
├── main.cpp             →  Entry point — runs the stress tests
│
├── plan.txt             →  Original project requirements
└── DEVELOPER_DOC.md     →  This file
```

### Why are there `.h` and `.cpp` files?

- **`.h` files (headers)** contain class declarations — they tell the compiler *what* a class looks like (its variables and function names).
- **`.cpp` files (source)** contain the actual function bodies — *how* things work.

`MetricTracker.h` and `Simulator.h` are "header-only" (the code is directly inside the `.h` file) because they're small and simple. The cache classes are split into `.h` + `.cpp` because they have more logic.

---

## 4. Core Concepts

### What is a Cache?

A cache is a **temporary storage** that holds a limited number of items so you can look them up quickly. Think of it like a small desk: you can only fit a few books on it, so when you bring a new book, you have to remove one to make space.

The question is: **which book do you remove?** That's the eviction policy.

### What is LRU (Least Recently Used)?

**Remove the one you haven't touched in the longest time.**

If your desk has books A, B, C and you just read A, then B is the oldest-touched book. If you bring a new book D, you remove B.

| Step | Action | Cache State (newest → oldest) | Evicted |
|------|--------|-------------------------------|---------|
| 1 | put(A) | [A] | — |
| 2 | put(B) | [B, A] | — |
| 3 | put(C) | [C, B, A] | — (cache full now) |
| 4 | get(A) | [A, C, B] | — (A moved to front) |
| 5 | put(D) | [D, A, C] | B (least recent) |

### What is LFU (Least Frequently Used)?

**Remove the one that has been accessed the fewest total times.**

Each entry has a counter. Every time you `get()` or `put()` an existing key, its counter goes up by 1. When you need to evict, you remove the entry with the smallest counter. If there's a tie, you remove the least recently used among them.

| Step | Action | Cache State (key: freq) | Evicted |
|------|--------|-------------------------|---------|
| 1 | put(A) | A:1 | — |
| 2 | put(B) | A:1, B:1 | — |
| 3 | get(A) | A:2, B:1 | — |
| 4 | put(C) | A:2, C:1 | B (freq=1, oldest) |
| 5 | get(C) | A:2, C:2 | — |

### Why O(1) Matters

O(1) means "constant time" — the operation takes the same amount of time whether the cache has 10 items or 10 million items.

A simple array-based cache would need to scan through all entries to find the oldest or least-frequent one — that's O(N), which gets slow with large caches.

Our design achieves O(1) by combining **two data structures** that cover each other's weaknesses.

---

## 5. Data Structures Used

### std::list (Doubly Linked List)

A `std::list` is a chain of nodes where each node points to the one before it AND the one after it.

```
[Node A] <-> [Node B] <-> [Node C]
  head                       tail
```

**Why we use it:**
- You can **insert** or **remove** any node in O(1) time if you already have a pointer to it.
- You can **move** a node from one position to another in O(1) time (using `splice()`).

**Downside:** You can't jump to the 5th item directly — you'd have to walk through the chain. But that's okay because we solve this with the hash map.

### std::unordered_map (Hash Map)

An `unordered_map` is like a dictionary: you give it a key, and it instantly returns the associated value. Lookup time is O(1).

```
Key 42  →  pointer to Node in the list
Key 7   →  pointer to Node in the list
Key 99  →  pointer to Node in the list
```

### How They Work Together

| Problem | Solved by |
|---------|-----------|
| "Find the node for key 42" | Hash map gives us the iterator (pointer) in O(1) |
| "Move that node to the front" | Linked list can splice/move in O(1) using the iterator |
| "Which node is the oldest?" | It's always at the **back** of the list — O(1) |
| "Remove the oldest node" | Pop from the back of the list — O(1) |

This combination means **every operation is O(1)**.

---

## 6. Class-by-Class Breakdown

### CacheInterface (Abstract Base Class)

**File:** `CacheInterface.h`

This is a "contract" — it defines what every cache must be able to do, but doesn't implement anything itself.

```
CacheInterface
├── get(key) → int           // must be implemented by child classes
├── put(key, value) → void   // must be implemented by child classes
└── getName() → string       // returns "LRU" or "LFU"
```

Both `LRUCache` and `LFUCache` inherit from this class and provide their own implementations.

**Key C++ concept:** The `virtual` keyword means "child classes can override this." The `= 0` means "child classes MUST override this — there's no default."

---

### MetricTracker

**File:** `MetricTracker.h`

A simple counter class that both caches use to track performance.

**What it stores:**
| Variable | Type | Purpose |
|----------|------|---------|
| `hits_` | int | Number of times `get()` found the key |
| `misses_` | int | Number of times `get()` did NOT find the key |
| `evictedKeys_` | vector\<int\> | List of all keys that were evicted |

**Methods:**
| Method | What it does |
|--------|--------------|
| `recordHit()` | Adds 1 to the hit counter |
| `recordMiss()` | Adds 1 to the miss counter |
| `recordEviction(key)` | Saves the evicted key to the list |
| `getHitRatio()` | Returns `hits / total * 100` as a percentage |
| `getRecentEvictions(N)` | Returns the last N evicted keys |
| `printReport(name)` | Prints a formatted summary to the console |
| `reset()` | Zeroes everything out |

---

### LRUCache

**Files:** `LRUCache.h` + `LRUCache.cpp`

**Private member variables:**

| Variable | Type | Purpose |
|----------|------|---------|
| `capacity_` | int | Maximum number of entries the cache can hold |
| `itemsList_` | list\<pair\<int,int\>\> | Doubly linked list of (key, value) pairs. Front = most recent, back = least recent |
| `cacheMap_` | unordered_map\<int, iterator\> | Maps each key to its node's position in the list |
| `metrics_` | MetricTracker | Tracks hits, misses, evictions |

**Public methods:**

#### `int get(int key)`
1. Look up `key` in `cacheMap_`.
2. If not found → record a miss, return `-1`.
3. If found → record a hit, move the node to the front of `itemsList_` (it's now "most recently used"), return the value.

#### `void put(int key, int value)`
1. If `key` already exists → update its value, move it to the front.
2. If `key` is new:
   - If the cache is full → remove the node at the back of `itemsList_` (least recently used), erase it from `cacheMap_`, record the eviction.
   - Insert a new node at the front of `itemsList_`, add it to `cacheMap_`.

---

### LFUCache

**Files:** `LFUCache.h` + `LFUCache.cpp`

This is more complex than LRU because we need to track **frequency** in addition to recency.

**The Node struct:**
```cpp
struct Node {
    int key;
    int value;
    int freq;   // how many times this key has been accessed
};
```

**Private member variables:**

| Variable | Type | Purpose |
|----------|------|---------|
| `capacity_` | int | Max entries |
| `minFreq_` | int | The smallest frequency currently in the cache. Used to find the eviction candidate quickly |
| `keyNodeMap_` | unordered_map\<int, iterator\> | Maps each key to its Node's position in one of the frequency lists |
| `freqListMap_` | unordered_map\<int, list\<Node\>\> | Maps each frequency number to a list of Nodes with that frequency. Front = oldest, back = newest |
| `metrics_` | MetricTracker | Tracks hits, misses, evictions |

**How the frequency buckets work:**

Imagine the cache has these entries:
```
Frequency 1: [key=5, key=9]        ← 5 was added before 9
Frequency 2: [key=3]
Frequency 4: [key=1, key=7]        ← 1 was accessed before 7

minFreq_ = 1
```

When we need to evict, we go to `freqListMap_[minFreq_]` (the frequency-1 list) and remove the **front** node (key=5 — the oldest one with the lowest frequency).

**Public methods:**

#### `int get(int key)`
1. Look up `key` in `keyNodeMap_`.
2. If not found → record a miss, return `-1`.
3. If found → record a hit, call `increaseFreq()` on the node (moves it from frequency bucket N to bucket N+1), return the value.

#### `void put(int key, int value)`
1. If `key` already exists → update its value, call `increaseFreq()`.
2. If `key` is new:
   - If the cache is full → go to `freqListMap_[minFreq_]`, remove the **front** node (lowest freq, oldest among ties), record the eviction.
   - Create a new Node with `freq = 1`, add it to `freqListMap_[1]`, set `minFreq_ = 1`.

#### `void increaseFreq(iterator nodeIt)` (private helper)
This is the core LFU operation. It moves a node from one frequency bucket to the next:

1. Copy the node's data.
2. Remove the node from its current frequency list (e.g., frequency 3).
3. If that frequency list is now empty, delete it. If it was the `minFreq_` list, bump `minFreq_` up by 1.
4. Increase the node's `freq` by 1.
5. Add the node to the back of the new frequency list (e.g., frequency 4).
6. Update `keyNodeMap_` to point to the new position.

---

### Simulator

**File:** `Simulator.h`

A utility class with three static methods that generate different workload patterns:

#### `runUniform(cache, metrics, totalOps, keyRange, putRatio)`
- Picks random keys from `[0, keyRange)`.
- Each operation has a `putRatio` chance of being a `put()`, otherwise it's a `get()`.
- Models a general-purpose workload with no access pattern.

#### `runHotspot(cache, metrics, totalOps, keyRange, hotKeys, hotChance, putRatio)`
- With probability `hotChance` (e.g., 80%), picks a key from a small "hot" set (keys 0 to `hotKeys-1`).
- Otherwise picks from the full range.
- Models real-world caches where a few popular items get most of the traffic.

#### `runSequential(cache, metrics, totalOps, keyRange)`
- Keys cycle through 0, 1, 2, ..., keyRange-1, 0, 1, 2, ...
- Alternates between `put()` on even iterations and `get()` on odd.
- This is the **worst case** for caches smaller than the key range — almost zero hits.

---

## 7. Detailed Code Walkthrough

### LRU Cache — Step by Step

**The `get()` function in `LRUCache.cpp`:**

```cpp
int LRUCache::get(int key) {
    auto it = cacheMap_.find(key);          // Step 1: Look up the key in the hash map

    if (it == cacheMap_.end()) {            // Step 2: Key not found?
        metrics_.recordMiss();              //         Record a miss
        return -1;                          //         Return -1 (not found)
    }

    metrics_.recordHit();                   // Step 3: Key found — record a hit

    // Step 4: Move this node to the front of the list.
    //   splice() is a list function that "cuts" a node out of its current
    //   position and "pastes" it at a new position — all in O(1) time.
    //   - itemsList_.begin() = where to paste (the front)
    //   - itemsList_ = which list to cut from (same list)
    //   - it->second = the iterator (pointer) to the node we want to move
    itemsList_.splice(itemsList_.begin(), itemsList_, it->second);

    return it->second->second;              // Step 5: Return the value
}
```

**The `put()` function in `LRUCache.cpp`:**

```cpp
void LRUCache::put(int key, int value) {
    auto it = cacheMap_.find(key);          // Step 1: Is the key already in the cache?

    if (it != cacheMap_.end()) {            // Step 2: Yes — update and move to front
        it->second->second = value;         //   Update the value in the list node
        itemsList_.splice(itemsList_.begin(), itemsList_, it->second);
        return;
    }

    // Step 3: Key is new — check if cache is full
    if ((int)itemsList_.size() == capacity_) {
        int evictedKey = itemsList_.back().first;   // The back of the list = oldest
        cacheMap_.erase(evictedKey);                // Remove from hash map
        itemsList_.pop_back();                      // Remove from list
        metrics_.recordEviction(evictedKey);        // Record it
    }

    // Step 4: Insert new entry at the front
    itemsList_.push_front(std::make_pair(key, value));
    cacheMap_[key] = itemsList_.begin();    // Point hash map to the new node
}
```

### LFU Cache — Step by Step

**The `put()` function in `LFUCache.cpp`:**

```cpp
void LFUCache::put(int key, int value) {
    if (capacity_ <= 0) return;             // Edge case: zero-capacity cache

    auto it = keyNodeMap_.find(key);        // Step 1: Key already exists?
    if (it != keyNodeMap_.end()) {
        it->second->value = value;          //   Yes — update value
        increaseFreq(it->second);           //   Bump its frequency
        return;
    }

    // Step 2: Cache full — evict the LFU entry
    if ((int)keyNodeMap_.size() == capacity_) {
        // Go to the list for the smallest frequency
        std::list<Node>& minList = freqListMap_[minFreq_];
        int evictedKey = minList.front().key;   // Front = oldest among that frequency

        keyNodeMap_.erase(evictedKey);
        minList.pop_front();
        metrics_.recordEviction(evictedKey);

        if (minList.empty()) {
            freqListMap_.erase(minFreq_);   // Clean up empty bucket
        }
    }

    // Step 3: Create new node with freq = 1
    Node newNode;
    newNode.key = key;
    newNode.value = value;
    newNode.freq = 1;

    freqListMap_[1].push_back(newNode);     // Add to frequency-1 bucket

    auto newIt = freqListMap_[1].end();
    --newIt;                                // Iterator to the node we just added

    keyNodeMap_[key] = newIt;               // Point hash map to this node
    minFreq_ = 1;                          // New entries always have freq 1
}
```

**The `increaseFreq()` helper in `LFUCache.cpp`:**

```cpp
void LFUCache::increaseFreq(std::list<Node>::iterator nodeIt) {
    int oldFreq = nodeIt->freq;
    int newFreq = oldFreq + 1;

    Node nodeCopy = *nodeIt;                // Step 1: Copy the node's data
    nodeCopy.freq = newFreq;

    // Step 2: Remove from old frequency bucket
    std::list<Node>& oldList = freqListMap_[oldFreq];
    oldList.erase(nodeIt);

    if (oldList.empty()) {                  // Step 3: If old bucket is now empty
        freqListMap_.erase(oldFreq);        //   Delete the bucket
        if (minFreq_ == oldFreq) {          //   If it was the min-frequency bucket
            minFreq_ = newFreq;             //     Update minFreq_
        }
    }

    // Step 4: Add to new frequency bucket (at the back = most recent)
    freqListMap_[newFreq].push_back(nodeCopy);

    auto newIt = freqListMap_[newFreq].end();
    --newIt;

    keyNodeMap_[nodeCopy.key] = newIt;      // Step 5: Update the hash map pointer
}
```

---

## 8. Visual Examples

### LRU Cache Example

Cache capacity: **3**

```
Operation: put(1, 10)
  List:  [(1,10)]
  Map:   {1 → node}

Operation: put(2, 20)
  List:  [(2,20)] ↔ [(1,10)]
  Map:   {1 → node, 2 → node}

Operation: put(3, 30)
  List:  [(3,30)] ↔ [(2,20)] ↔ [(1,10)]       ← FULL
  Map:   {1 → node, 2 → node, 3 → node}

Operation: get(1)    → returns 10
  List:  [(1,10)] ↔ [(3,30)] ↔ [(2,20)]       ← key 1 moved to front
  Map:   {1 → node, 2 → node, 3 → node}

Operation: put(4, 40)
  EVICT key 2 (back of list = least recently used)
  List:  [(4,40)] ↔ [(1,10)] ↔ [(3,30)]
  Map:   {1 → node, 3 → node, 4 → node}

Operation: get(2)    → returns -1 (evicted!)
```

### LFU Cache Example

Cache capacity: **3**

```
Operation: put(1, 10)        freq=1
  Freq 1: [1]
  minFreq = 1

Operation: put(2, 20)        freq=1
  Freq 1: [1, 2]
  minFreq = 1

Operation: put(3, 30)        freq=1
  Freq 1: [1, 2, 3]            ← FULL
  minFreq = 1

Operation: get(1)            freq of key 1 bumps to 2
  Freq 1: [2, 3]
  Freq 2: [1]
  minFreq = 1

Operation: get(1)            freq of key 1 bumps to 3
  Freq 1: [2, 3]
  Freq 3: [1]
  minFreq = 1

Operation: get(3)            freq of key 3 bumps to 2
  Freq 1: [2]
  Freq 2: [3]
  Freq 3: [1]
  minFreq = 1

Operation: put(4, 40)
  EVICT key 2 (minFreq=1, front of freq-1 list)
  Freq 1: [4]
  Freq 2: [3]
  Freq 3: [1]
  minFreq = 1

Operation: get(2)    → returns -1 (evicted!)
```

---

## 9. The main.cpp Driver

The `main.cpp` file runs three stress-test workloads on both caches:

| # | Workload | What it tests | Expected behavior |
|---|----------|---------------|-------------------|
| 1 | **Uniform random** | Random keys from [0, 499], 30% puts / 70% gets | Low hit ratio (~20%) — cache is much smaller than key space |
| 2 | **Hotspot** | 80% of accesses target 20 "hot" keys | High hit ratio (~80%) — hot keys stay in cache |
| 3 | **Sequential scan** | Keys cycle 0, 1, 2, ..., 499, 0, 1, ... | ~0% hit ratio — every access pushes out the next needed key |

After each workload, the MetricTracker prints:
- Total requests
- Hits and misses
- Hit ratio (percentage)
- Number of evictions
- Last 10 evicted keys

---

## 10. Performance & Time Complexity

| Operation | LRU Cache | LFU Cache |
|-----------|-----------|-----------|
| `get(key)` | **O(1)** | **O(1)** |
| `put(key, value)` | **O(1)** | **O(1)** |
| Space usage | **O(capacity)** | **O(capacity)** |

### Why is it O(1)?

| Step | How it achieves O(1) |
|------|---------------------|
| Finding a key | `unordered_map::find()` is O(1) average |
| Moving a node in the list | `list::splice()` is O(1) — just rewires 4 pointers |
| Removing from back/front of list | `list::pop_back()` / `pop_front()` is O(1) |
| Finding the eviction candidate | LRU: always at `list::back()`. LFU: always at `freqListMap_[minFreq_].front()` |

### Comparison: When to use which?

| Scenario | Better cache | Why |
|----------|-------------|-----|
| Most items are accessed roughly equally | LRU | Simpler, and frequency tracking adds no benefit |
| A few items are accessed much more than others | **LFU** | Keeps popular items even if they haven't been accessed very recently |
| Streaming / sequential access patterns | Neither | Both perform poorly when the working set > cache size |

---

## 11. Glossary of C++ Keywords Used

| Keyword / Syntax | What it means | Where it's used |
|-----------------|---------------|-----------------|
| `class` | Defines a new type that groups data and functions together | All `.h` files |
| `public` / `private` | Controls who can access members. `public` = anyone, `private` = only the class itself | All classes |
| `virtual` | Means a child class can provide its own version of this function | `CacheInterface.h` |
| `= 0` (after virtual) | Means the function has no body here — child classes MUST implement it | `CacheInterface.h` |
| `struct` | Like `class` but everything is `public` by default. Used for simple data bundles | `LFUCache.h` (the `Node` struct) |
| `const` | Means "this value cannot be changed" or "this function won't modify the object" | Getter methods |
| `auto` | Lets the compiler figure out the type automatically. Saves typing long type names | `auto it = cacheMap_.find(key)` |
| `std::pair<A, B>` | A simple container holding two values — `.first` and `.second` | LRU list nodes store `pair<int,int>` |
| `std::list` | A doubly linked list from the C++ standard library | Both caches |
| `std::unordered_map` | A hash map from the C++ standard library | Both caches |
| `std::vector` | A dynamic array that can grow in size | `MetricTracker` eviction list |
| `iterator` | A "pointer-like" object that points to a node in a container | Used to track node positions |
| `static` | A function that belongs to the class itself, not to any specific object | `Simulator` methods |
| `#ifndef / #define / #endif` | "Include guards" — prevents the same header file from being included twice | All `.h` files |
| `#include` | Copies the contents of another file into this one | All files |
| `->` (arrow operator) | Accesses a member through a pointer or iterator. `it->second` is the same as `(*it).second` | Cache lookups |
| `::` (scope resolution) | Specifies which class a function belongs to | `LRUCache::get(...)` |
| `splice()` | A `std::list` function that moves a node from one position to another without copying | LRU cache |

---

*Last updated: June 2026*

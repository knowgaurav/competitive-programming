#include <iostream>
#include <unordered_map>
#include <list>
#include <utility>

using namespace std;

// ============================================================================
// Data Structure: Least Frequently Used (LFU) Cache
// Invariants:
// 1. cache: key -> {frequency, iterator to node in freqs[frequency]}
// 2. freqs: frequency -> doubly linked list of {key, value} pairs (LRU order)
//    - front() is Least Recently Used among ties
//    - back() is Most Recently Used among ties
// 3. min_freq: smallest frequency across all active keys in the cache
// All get(key) and put(key, value) operations run in strict O(1) time complexity.
// ============================================================================

class LFUCache {
private:
    // Hash map for O(1) lookup: key -> {frequency, iterator in frequency list}
    unordered_map<int, pair<int, list<pair<int, int>>::iterator>> cache;

    // Hash map for frequency buckets: freq -> DLL of {key, value} (front: LRU, back: MRU)
    unordered_map<int, list<pair<int, int>>> freqs;

    int min_freq;  // Tracks current global minimum frequency
    int capacity;  // Maximum capacity of the cache

    // Helper: Inserts a key-value pair into the specified frequency bucket
    void insert(int key, int val, int freq){
        freqs[freq].push_back(make_pair(key, val));
        cache[key] = {freq, --freqs[freq].end()};
    }

public:
    LFUCache(int capacity) {
        this->capacity = capacity;
        this->min_freq = 0;
    }
    
    int get(int key) {
        auto it = cache.find(key);
        if(it == cache.end()){
            return -1;
        }

        int freq = it->second.first;
        auto iter = it->second.second;
        pair<int, int> kv = *iter;
        freqs[freq].erase(iter);

        // If this frequency bucket became empty, clean it up
        if(freqs[freq].empty()){
            freqs.erase(freq);
            
            // If the minimum frequency bucket is now empty, increment min_freq
            if(min_freq == freq){
                min_freq += 1;
            }
        }

        // Re-insert into next frequency bucket (freq + 1)
        insert(key, kv.second, freq+1);
        return kv.second;
    }
    
    void put(int key, int value) {
        auto it = cache.find(key);
        if(it != cache.end()){
            // Update value and promote frequency via get()
            it->second.second->second = value;
            get(key);
            return;
        }

        // If at maximum capacity, evict the least frequently used (and least recently used) element
        if(capacity == cache.size()){
            cache.erase(freqs[min_freq].front().first);
            freqs[min_freq].pop_front();

            if(freqs[min_freq].empty()){
                freqs.erase(min_freq);
            }
        }

        // New item always enters with frequency 1
        min_freq = 1;
        insert(key, value, min_freq);
    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */


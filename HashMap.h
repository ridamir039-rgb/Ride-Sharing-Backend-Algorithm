#ifndef HASHMAP_H
#define HASHMAP_H

#include <vector>
#include <stdexcept>
#include <string>
#include "LinkedList.h"
using namespace std;

template <typename K, typename V>
class HashMap {
private:
    struct Entry {
        K key;
        V value;
        Entry(const K& k, const V& v) : key(k), value(v) {}
        bool operator==(const Entry& other) const {
            return key == other.key;
        }
    };

    vector<LinkedList<Entry>> buckets;
    int capacity;
    int count;

    // Generic hash function for integer types
    template<typename T>
    typename enable_if<is_integral<T>::value, int>::type
    hashValue(const T& key) const {
        return (key % capacity + capacity) % capacity;
    }

    // Hash function for string types
    template<typename T>
    typename enable_if<is_same<T, string>::value, int>::type
    hashValue(const T& key) const {
        unsigned long hashVal = 0;
        for (char c : key) {
            hashVal = hashVal * 31 + c;  // Simple polynomial rolling hash
        }
        return hashVal % capacity;
    }

    // Main hash function that delegates to appropriate hasher
    int hash(const K& key) const {
        return hashValue(key);
    }

public:
    HashMap(int cap = 100) : capacity(cap), count(0) {
        buckets.resize(capacity);
    }

    ~HashMap() {
        clear();
    }

    void insert(const K& key, const V& value) {
        int index = hash(key);
        
        for (auto it = buckets[index].begin(); it != buckets[index].end(); ++it) {
            Entry& entry = *it;
            if (entry.key == key) {
                entry.value = value;
                return;
            }
        }
        
        buckets[index].pushBack(Entry(key, value));
        count++;
    }

    V& get(const K& key) {
        int index = hash(key);
        
        for (auto it = buckets[index].begin(); it != buckets[index].end(); ++it) {
            Entry& entry = *it;
            if (entry.key == key) {
                return entry.value;
            }
        }
        
        throw runtime_error("HashMap: Key not found");
    }

    const V& get(const K& key) const {
        int index = hash(key);
        
        for (auto it = buckets[index].begin(); it != buckets[index].end(); ++it) {
            const Entry& entry = *it;
            if (entry.key == key) {
                return entry.value;
            }
        }
        
        throw runtime_error("HashMap: Key not found");
    }

    bool contains(const K& key) const {
        int index = hash(key);
        
        for (auto it = buckets[index].begin(); it != buckets[index].end(); ++it) {
            const Entry& entry = *it;
            if (entry.key == key) {
                return true;
            }
        }
        return false;
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            buckets[i].clear();
        }
        count = 0;
    }

    class Iterator {
    private:
        HashMap* map;
        int bucketIndex;
        typename LinkedList<Entry>::Iterator listIter;
        bool isEnd;

        void moveToNextValid() {
            while (bucketIndex < map->capacity && map->buckets[bucketIndex].empty()) {
                bucketIndex++;
            }
            
            if (bucketIndex < map->capacity) {
                listIter = map->buckets[bucketIndex].begin();
                isEnd = false;
            } else {
                isEnd = true;
            }
        }
        
    public:
        Iterator(HashMap* m, int bucket)
            : map(m), bucketIndex(bucket), listIter(nullptr), isEnd(false) {
            if (bucketIndex >= map->capacity) {
                isEnd = true;
            } else {
                moveToNextValid();
            }
        }

        Entry& operator*() {
            return *listIter;
        }

        Iterator& operator++() {
            if (isEnd) return *this;
            
            ++listIter;
            
            if (listIter == map->buckets[bucketIndex].end()) {
                bucketIndex++;
                if (bucketIndex < map->capacity) {
                    moveToNextValid();
                } else {
                    isEnd = true;
                }
            }
            
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            if (isEnd != other.isEnd) {
                return true;
            }
            if (isEnd) {
                return false;
            }
            if (bucketIndex != other.bucketIndex) {
                return true;
            }
            return listIter != other.listIter;
        }
    };

    Iterator begin() {
        return Iterator(this, 0);
    }
    
    Iterator end() {
        return Iterator(this, capacity);
    }
};
#endif
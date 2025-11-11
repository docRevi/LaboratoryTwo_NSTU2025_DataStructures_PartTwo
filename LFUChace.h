#pragma once

#include <iostream>

class LFUCache {
private:

    struct CacheItem {
        int key;
        int value;
        int frequency;
        int timestamp;   
    };
    CacheItem* cache;
    int capacity;
    int currentTime;
    
public:
    LFUCache(int cap) {
        capacity = cap;
        cache = new CacheItem[capacity];
        currentTime = 0;
        
        for (int i = 0; i < capacity; i++) {
            cache[i].key = -1;
            cache[i].value = 0;
            cache[i].frequency = 0;
            cache[i].timestamp = 0;
        }
    }
    
    ~LFUCache() {
        delete[] cache;
    }
    
    int get(int key) {
        currentTime++;
        
        for (int i = 0; i < capacity; i++) {
            if (cache[i].key == key) {
                cache[i].frequency++;
                cache[i].timestamp = currentTime;
                return cache[i].value;
            }
        }
        return -1;
    }
    
    void set(int key, int value) {
        currentTime++;
        
        for (int i = 0; i < capacity; i++) {
            if (cache[i].key == key) {
                cache[i].value = value;
                cache[i].frequency++;
                cache[i].timestamp = currentTime;
                return;
            }
        }
        
        for (int i = 0; i < capacity; i++) {
            if (cache[i].key == -1) {
                cache[i].key = key;
                cache[i].value = value;
                cache[i].frequency = 1;
                cache[i].timestamp = currentTime;
                return;
            }
        }
        
        int minFrequency = 1000000;
        int oldestTime = 1000000;
        int indexToRemove = 0;
        
        for (int i = 0; i < capacity; i++) {
            if (cache[i].frequency < minFrequency) {
                minFrequency = cache[i].frequency;
                oldestTime = cache[i].timestamp;
                indexToRemove = i;
            }
            else if (cache[i].frequency == minFrequency && cache[i].timestamp < oldestTime) {
                oldestTime = cache[i].timestamp;
                indexToRemove = i;
            }
        }
        
        cache[indexToRemove].key = key;
        cache[indexToRemove].value = value;
        cache[indexToRemove].frequency = 1;
        cache[indexToRemove].timestamp = currentTime;
    }
    
    void print() {
        std::cout << "Текущий кэш:" << std::endl;
        for (int i = 0; i < capacity; i++) {
            if (cache[i].key != -1) {
                std::cout << "[" << cache[i].key << ":" << cache[i].value << std::endl;
            }
        }
    }
};

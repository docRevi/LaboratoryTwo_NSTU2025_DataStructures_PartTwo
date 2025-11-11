#pragma once

#include <iostream>
#include <string>
#include "Array.h"
#include <vector>

using namespace std;

template<typename K, typename V>
struct CHashTable {
    const double MAX_LOAD_FACTOR = 0.75;
    const int MAX_ATTEMPT = 6;

    struct KeyValue {
        K key;
        V value;
        enum Status { EMPTY, OCCUPIED, DELETED } status;

        KeyValue() : status(EMPTY) {}
    };

    Array<KeyValue> tableOne, tableTwo;
    size_t capacity;
    size_t total_size;

    CHashTable() : capacity(16), total_size(0) {
        tableOne.reserve(capacity);
        tableOne.resize(capacity);
        tableTwo.reserve(capacity);
        tableTwo.resize(capacity);
    }
    
    CHashTable(const size_t capacity) : capacity(capacity), total_size(0) {
        tableOne.reserve(capacity);
        tableOne.resize(capacity);
        tableTwo.reserve(capacity);
        tableTwo.resize(capacity);
    }
    
    CHashTable(const vector<pair<K, V>>& elements) : capacity(elements.size() * 2), total_size(0) {
        tableOne.reserve(capacity);
        tableOne.resize(capacity);
        tableTwo.reserve(capacity);
        tableTwo.resize(capacity);
        for (const auto& elem : elements) {
            insert(elem.first, elem.second);
        }
    }

    void rehash(size_t new_capacity) {
        auto old_tableOne = tableOne;
        auto old_tableTwo = tableTwo;
        size_t old_capacity = capacity;
        
        capacity = new_capacity;
        tableOne = Array<KeyValue>();
        tableTwo = Array<KeyValue>();
        tableOne.reserve(capacity);
        tableOne.resize(capacity);
        tableTwo.reserve(capacity);
        tableTwo.resize(capacity);
        total_size = 0;

        for (size_t i = 0; i < old_capacity; i++) {
            if (old_tableOne[i].status == KeyValue::OCCUPIED) {
                insert(old_tableOne[i].key, old_tableOne[i].value);
            }
            if (old_tableTwo[i].status == KeyValue::OCCUPIED) {
                insert(old_tableTwo[i].key, old_tableTwo[i].value);
            }
        }
    }

    double load_factor() const { 
        return static_cast<double>(total_size) / (capacity * 2);
    }

    unsigned long firstHash(const K& key) const {
        size_t hash = 0;
        if constexpr (is_same_v<K, string>) {
            const string& str = key;
            for (char c : str) {
                hash += static_cast<size_t>(c);
                hash += (hash << 10);
                hash ^= (hash >> 6);
            }
            hash += (hash << 3);
            hash ^= (hash >> 11);
            hash += (hash << 15);
            return hash;
        }
        else {
            string str = to_string(key);
            for (char c : str) {
                hash += static_cast<size_t>(c);
                hash += (hash << 10);
                hash ^= (hash >> 6);
            }
            hash += (hash << 3);
            hash ^= (hash >> 11);
            hash += (hash << 15);
            return hash; 
        }
        
    }

    unsigned long secondHash(const K& key) const {
        if constexpr (is_same_v<K, string>) {
            const string& str_value = key;
            unsigned long hash = 5381;
            for (const char& c: str_value) {
                hash = ((hash << 5) + hash) + c;
            }
            return hash;
        } else {
            string str_value = to_string(key);
            unsigned long hash = 5381;
            for (const char& c: str_value) {
                hash = ((hash << 5) + hash) + c;
            }
            return hash;
        }
    }

    void insert(const K& key, const V& value) {
        if (contains(key)) {
            unsigned long hash1 = firstHash(key) % capacity;
            unsigned long hash2 = secondHash(key) % capacity;
            
            if (tableOne[hash1].status == KeyValue::OCCUPIED && tableOne[hash1].key == key) {
                tableOne[hash1].value = value;
                return;
            }
            if (tableTwo[hash2].status == KeyValue::OCCUPIED && tableTwo[hash2].key == key) {
                tableTwo[hash2].value = value;
                return;
            }
        }
    
        if (load_factor() > MAX_LOAD_FACTOR) {
            rehash(capacity * 2);
        }

        K current_key = key;
        V current_value = value;
        
        for (int i = 0; i < MAX_ATTEMPT; i++) {
            unsigned long hash1 = firstHash(current_key) % capacity;
            if (tableOne[hash1].status != KeyValue::OCCUPIED) {
                tableOne[hash1].key = current_key;
                tableOne[hash1].value = current_value;
                tableOne[hash1].status = KeyValue::OCCUPIED;
                total_size++;
                return;
            }
            
            swap(current_key, tableOne[hash1].key);
            swap(current_value, tableOne[hash1].value);
            
            unsigned long hash2 = secondHash(current_key) % capacity;
            if (tableTwo[hash2].status != KeyValue::OCCUPIED) {
                tableTwo[hash2].key = current_key;
                tableTwo[hash2].value = current_value;
                tableTwo[hash2].status = KeyValue::OCCUPIED;
                total_size++;
                return;
            }
            
            swap(current_key, tableTwo[hash2].key);
            swap(current_value, tableTwo[hash2].value);
        }
        
        rehash(capacity * 2);
        insert(current_key, current_value);
    }

    void remove(const K& key) {
        unsigned long hash1 = firstHash(key) % capacity;
        unsigned long hash2 = secondHash(key) % capacity;
        
        if (tableOne[hash1].status == KeyValue::OCCUPIED && 
            tableOne[hash1].key == key) {
            tableOne[hash1].status = KeyValue::DELETED;
            total_size--;
            return;
        }

        if (tableTwo[hash2].status == KeyValue::OCCUPIED && 
            tableTwo[hash2].key == key) {
            tableTwo[hash2].status = KeyValue::DELETED;
            total_size--;
            return;
        }

        throw invalid_argument("Ключ не найден в таблице");
    }

    bool contains(const K& key) const {
        unsigned long hash1 = firstHash(key) % capacity;
        unsigned long hash2 = secondHash(key) % capacity;
        
        return (tableOne[hash1].status == KeyValue::OCCUPIED && tableOne[hash1].key == key) ||
               (tableTwo[hash2].status == KeyValue::OCCUPIED && tableTwo[hash2].key == key);
    }

    V& get(const K& key) {
        unsigned long hash1 = firstHash(key) % capacity;
        unsigned long hash2 = secondHash(key) % capacity;
        
        if (tableOne[hash1].status == KeyValue::OCCUPIED && tableOne[hash1].key == key) {
            return tableOne[hash1].value;
        }

        if (tableTwo[hash2].status == KeyValue::OCCUPIED && tableTwo[hash2].key == key) {
            return tableTwo[hash2].value;
        }

        throw out_of_range("Ключ не найден");
    }

    V& operator[](const K& key) {
        return get(key);
    }

    vector<pair<K, V>> get_elements() const {
        vector<pair<K, V>> elements;
        for (size_t i = 0; i < capacity; i++) {
            if (tableOne[i].status == KeyValue::OCCUPIED) {
                elements.push_back({tableOne[i].key, tableOne[i].value});
            }
            if (tableTwo[i].status == KeyValue::OCCUPIED) {
                elements.push_back({tableTwo[i].key, tableTwo[i].value});
            }
        }
        return elements;
    }

    void print() {
        auto elements = get_elements();
        cout << "{";
        for (size_t i = 0; i < elements.size(); ++i) {
            cout << elements[i].first << ": " << elements[i].second;
            if (i < elements.size() - 1) {
                cout << ", ";
            }
        }
        cout << "}" << endl;
    }
};
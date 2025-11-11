#pragma once

#include <iostream>
#include <string>
#include "Array.h"
#include <vector>

using namespace std;

template<typename K, typename V>
struct DHashTable {
    const double MAX_LOAD_FACTOR = 0.75;

    struct KeyValue {
        K key;
        V value;
        enum Status { EMPTY, OCCUPIED, DELETED } status;

        KeyValue() : status(EMPTY) {}
    };

    Array<KeyValue> table;
    size_t capacity;
    size_t size;

    DHashTable() : capacity(64), size(0) {
        table.reserve(capacity);
        table.resize(capacity);
    }
    
    DHashTable(const size_t capacity) : capacity(capacity), size(0) {
        table.reserve(capacity);
        table.resize(capacity);
    }

    void rehash(size_t new_capacity) {
        Array<KeyValue> old_table = table;
        size_t old_capacity = capacity;
        
        capacity = new_capacity;
        table = Array<KeyValue>();
        table.reserve(capacity);
        table.resize(capacity);
        size = 0;
        
        for (size_t i = 0; i < old_capacity; i++) {
            if (old_table[i].status == KeyValue::OCCUPIED) { 
                insert(old_table[i].key, old_table[i].value);
            }
        }
    }

    double load_factor() const { 
        return static_cast<double>(size) / capacity;
    }

    unsigned long firstHash(const K& key) const {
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

    unsigned long secondHash(const K& key) const {
        if constexpr (is_same_v<K, string>) {
            const string& str_key = key;
            unsigned long hash = 0;
            for (const char& c: str_key) {
            hash = hash * 31 + c;
            }
            return (hash % (capacity - 1)) + 1;
        }
        else {
            string str_key = to_string(key);
            unsigned long hash = 0;
            for (const char& c: str_key) {
            hash = hash * 31 + c;
            }
            return (hash % (capacity - 1)) + 1; 
        }
        
    }

    void insert(const K& key, const V& value) {
        if (load_factor() > MAX_LOAD_FACTOR) {
            rehash(capacity * 2);
        }

        unsigned long hashOne = firstHash(key);
        unsigned long hashTwo = secondHash(key);

        unsigned long index = hashOne % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i * hashTwo) % capacity;
            
            if (table[current_index].status == KeyValue::EMPTY || 
                table[current_index].status == KeyValue::DELETED) {
                table[current_index].key = key;
                table[current_index].value = value;
                table[current_index].status = KeyValue::OCCUPIED;
                size++;
                return;
            }
            
            if (table[current_index].status == KeyValue::OCCUPIED && 
                table[current_index].key == key) {
                table[current_index].value = value;
                return;
            }
        }
        rehash(capacity * 2);
        insert(key, value);
    }

    void remove(const K& key) {
        unsigned long hashOne = firstHash(key);
        unsigned long hashTwo = secondHash(key);

        unsigned long index = hashOne % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i * hashTwo) % capacity;
            
            if (table[current_index].status == KeyValue::EMPTY) {
                break;
            }
            
            if (table[current_index].status == KeyValue::OCCUPIED && 
                table[current_index].key == key) {
                table[current_index].status = KeyValue::DELETED;
                size--;
                return;
            }
        }
        throw invalid_argument("Ключ не найден в таблице");
    }

    bool contains(const K& key) const {
        unsigned long hashOne = firstHash(key);
        unsigned long hashTwo = secondHash(key);

        unsigned long index = hashOne % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i * hashTwo) % capacity;

            if (table[current_index].status == KeyValue::EMPTY) {
                return false;
            }
            
            if (table[current_index].status == KeyValue::OCCUPIED && 
                table[current_index].key == key) {
                return true;
            }
        }
        return false;
    }

    V& get(const K& key) {
        unsigned long hashOne = firstHash(key);
        unsigned long hashTwo = secondHash(key);

        unsigned long index = hashOne % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i * hashTwo) % capacity;

            if (table[current_index].status == KeyValue::EMPTY) {
                throw out_of_range("Ключ не найден");
            }

            if (table[current_index].status == KeyValue::OCCUPIED && 
                table[current_index].key == key) {
                return table[current_index].value;
            }
        }
        throw out_of_range("Ключ не найден");
    }

    V& operator[](const K& key) {
        return get(key);
    }

    vector<pair<K, V>> get_elements() const {
        vector<pair<K, V>> elements;
        for (size_t i = 0; i < capacity; i++) {
            if (table[i].status == KeyValue::OCCUPIED) {
                elements.push_back({table[i].key, table[i].value});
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


#ifndef SET_H
#define SET_H

#include <iostream>
#include <string>
#include "Array.h"
#include <vector>

using namespace std;

template<typename T>
struct hashSet {
    const double MAX_LOAD_FACTOR = 0.75;

    struct Bucket {
        T value;
        enum Status { EMPTY, OCCUPIED, DELETED } status;

        Bucket() : status(EMPTY) {}
    };

    Array<Bucket> table;
    size_t capacity;
    size_t size;

    hashSet() : capacity(64), size(0) {
        table.reserve(capacity);
        table.resize(capacity);
    }
    hashSet(const size_t capacity) : capacity(capacity), size(0) {
        table.reserve(capacity);
        table.resize(capacity);
    }
    hashSet(const vector<T>& elements) : capacity(elements.size() * 2), size(0) {
        table.reserve(capacity);
        table.resize(capacity);
        for (const auto& elem : elements) {
            add(elem);
        }
    }

    void rehash(size_t new_capacity) {
        Array<Bucket> old_table = table;
        size_t old_capacity = capacity;
        
        capacity = new_capacity;
        table = Array<Bucket>();
        table.reserve(capacity);
        table.resize(capacity);
        size = 0;
        
        for (size_t i = 0; i < old_capacity; i++) {
            if (old_table[i].status == Bucket::OCCUPIED) { 
                add(old_table[i].value);
            }
        }
    }

    double load_factor() const { 
        return static_cast<double>(size) / capacity;
    }

    unsigned long djb2(const T& value) const {
        if constexpr (is_same_v<T, string>) {
            const string& str_value = value;
            unsigned long hash = 5381;
            for (const char& c: str_value) {
                hash = ((hash << 5) + hash) + c;
            }
            return hash;
        } else {
            string str_value = to_string(value);
            unsigned long hash = 5381;
            for (const char& c: str_value) {
                hash = ((hash << 5) + hash) + c;
            }
            return hash;
        }
    }

    void add(const T& value) {
        if (load_factor() > MAX_LOAD_FACTOR) {
            rehash(capacity * 2);
        }
        unsigned long index = djb2(value) % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i) % capacity;
            
            if (table[current_index].status == Bucket::EMPTY || 
                table[current_index].status == Bucket::DELETED) {
                table[current_index].value = value;
                table[current_index].status = Bucket::OCCUPIED;
                size++;
                return;
            }
            
            if (table[current_index].status == Bucket::OCCUPIED && 
                table[current_index].value == value) {
                return; 
            }
        }
        throw overflow_error("Множество переполнено");
    }

    void remove(const T& value) {
        unsigned long index = djb2(value) % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i) % capacity;
            
            if (table[current_index].status == Bucket::EMPTY) {
                break;
            }
            
            if (table[current_index].status == Bucket::OCCUPIED && 
                table[current_index].value == value) {
                table[current_index].status = Bucket::DELETED;
                size--;
                return;
            }
        }
        throw invalid_argument("Такого значения нет в множестве");
    }

    bool contains(const T& value) const {
        unsigned long index = djb2(value) % capacity;
        
        for (size_t i = 0; i < capacity; i++) {
            size_t current_index = (index + i) % capacity;
            
            if (table[current_index].status == Bucket::EMPTY) {
                return false; 
            }
            
            if (table[current_index].status == Bucket::OCCUPIED && 
                table[current_index].value == value) {
                return true;
            }
            
        }
        return false;
    }

    vector<T> get_elements() const {
        vector<T> elements;
        for (size_t i = 0; i < capacity; i++) {
            if (table[i].status == Bucket::OCCUPIED) {
                elements.push_back(table[i].value);
            }
        }
        return elements;
    }

    hashSet<T> intersection(const hashSet<T>& other) const {
        hashSet<T> result;
        if (size <= other.size) {
            for (size_t i = 0; i < capacity; i++) {
                if (table[i].status == Bucket::OCCUPIED && other.contains(table[i].value)) {
                    result.add(table[i].value);
                }
            }
        } else {
            for (size_t i = 0; i < other.capacity; i++) {
                if (other.table[i].status == Bucket::OCCUPIED && contains(other.table[i].value)) {
                    result.add(other.table[i].value);
                }
            }
        }
        return result;
    }

    size_t intersection_size(const hashSet<T>& other) const {
        size_t count = 0;
        if (size <= other.size) {
            for (size_t i = 0; i < capacity; i++) {
                if (table[i].status == Bucket::OCCUPIED && other.contains(table[i].value)) {
                    count++;
                }
            }
        } else {
            for (size_t i = 0; i < other.capacity; i++) {
                if (other.table[i].status == Bucket::OCCUPIED && contains(other.table[i].value)) {
                    count++;
                }
            }
        }
        return count;
    }

    void print() {
        auto elements = get_elements();
        cout << "{";
        for (size_t i = 0; i < elements.size(); ++i) {
            cout << elements[i];
            if (i < elements.size() - 1) {
                cout << ", ";
            }
        }
        cout << "}" << endl;
    }
};


#endif

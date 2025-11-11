#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <string>

using namespace std;

template<typename T>
struct Array {
    T *data;
    int size;
    int capacity;

    Array() : data(nullptr), size(0), capacity(0) {}

    T& operator[](size_t index) {
        if (index >= size) {
            throw out_of_range("Некоректный индекс");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size) {
            throw out_of_range("Некоректный индекс");
        }
        return data[index];
    }

    void resize(int new_size) {
        if (new_size > capacity) {
            reserve(new_size);
        }
        for (int i = size; i < new_size; i++) {
            data[i] = T(); 
        }
        size = new_size;
    }

    void reserve(int new_capacity) {
        if (new_capacity <= capacity) return;
        T* new_data = new T[new_capacity];
        for (int i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    void add(const int index, const T& value) {
        if (index < 0 or index > size) return;
        if (size == capacity) {
            reserve(capacity == 0 ? 1 : capacity * 2);
        }
        
        for (int i = size; i > index; i--) {
            data[i] = data[i - 1];
        }
        
        data[index] = value;
        size++;
    }

    void push_back(const T& value) {
        if (size == capacity) {
            reserve(capacity == 0 ? 1 : capacity * 2);
        }
        data[size] = value;
        size++;
        }
    
    T get(const int index) {
        if (index < 0 or index >= size) throw out_of_range("Некоректный индекс");
        const T& elem = data[index];
        return elem;
    }

    void delAt(const int index){
        for (int i = index; i < size; i++){
            data[i] = data[i+1];
        }
        size--;
    }

    void del(const T& value){
        for (int i = 0; i != size; i++ ){
            if (data[i] == value){
                delAt(i);
                return;
            }
        }
        throw invalid_argument("Такого значения нет");
    }
    
    void replace(const int index, const T& value) {
        if (index < 0 or index >= size) return;
        data[index] = value;
    }
    
    int a_size() {
        return size;
    }
    
    void print() {
        for (int i = 0; i < size; i++) {
            cout << data[i] << " " ;
        }
        cout << endl;
    }
};

#endif

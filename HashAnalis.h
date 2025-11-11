#pragma once

#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <algorithm>
#include "DoubleHashTable.h"
#include "CuckooHashTable.h"

using namespace std;
using namespace std::chrono;

class HashAnalysis {
public:
    void performAnalysis() {
        cout << "=== АНАЛИЗ ВРЕМЕНИ ПОИСКА В ХЕШ-ТАБЛИЦАХ ===" << endl;
        cout << "Измерение времени выполнения M операций поиска при N элементах" << endl << endl;
        vector<pair<int, int>> test_cases = {
            {100, 50},    
            {1000, 200},    
            {5000, 1000},  
            {10000, 2000},
            {100000, 30000}  
        };

        for (const auto& test_case : test_cases) {
            int n = test_case.first;
            int m = test_case.second;
            
            cout << "=== ТЕСТ: N=" << n << ", M=" << m << " ===" << endl;
            
            auto sequence = generateSequence(n);
            auto search_keys = generateSearchKeys(sequence, m);

            auto double_time = testSearchTime<DHashTable<int, int>>(sequence, search_keys);
            cout << "Double Hashing: " << double_time << " мкс";
  
            auto cuckoo_time = testSearchTime<CHashTable<int, int>>(sequence, search_keys);
            cout << " | Cuckoo Hashing: " << cuckoo_time << " мкс";

            if (double_time < cuckoo_time) {
                double speedup = static_cast<double>(cuckoo_time) / double_time;
                cout << " | Double быстрее в " << speedup << " раз";
            } else {
                double speedup = static_cast<double>(double_time) / cuckoo_time;
                cout << " | Cuckoo быстрее в " << speedup << " раз";
            }

            cout << endl << endl;
        }
    }

private:
    vector<int> generateSequence(int n, int min_val = 1, int max_val = 1000000) {
        vector<int> sequence;
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> dist(min_val, max_val);
        
        for (int i = 0; i < n; i++) {
            sequence.push_back(dist(gen));
        }
        return sequence;
    }

    vector<int> generateSearchKeys(const vector<int>& sequence, int m) {
        vector<int> search_keys;
        random_device rd;
        mt19937 gen(rd());
        
        // 70% ключей из последовательности (существующие)
        uniform_int_distribution<int> seq_dist(0, sequence.size() - 1);
        int existing_keys = m * 0.7;
        
        for (int i = 0; i < existing_keys; i++) {
            search_keys.push_back(sequence[seq_dist(gen)]);
        }
        
        // 30% случайных ключей (могут не существовать)
        uniform_int_distribution<int> random_dist(1000001, 2000000);
        for (int i = existing_keys; i < m; i++) {
            search_keys.push_back(random_dist(gen));
        }
        
        // Перемешиваем ключи
        shuffle(search_keys.begin(), search_keys.end(), gen);
        return search_keys;
    }

    template<typename HashTable>
    long long testSearchTime(const vector<int>& sequence, const vector<int>& search_keys) {
        HashTable table;
        
        for (size_t i = 0; i < sequence.size(); i++) {
            table.insert(sequence[i], i);
        }
        
        auto start = high_resolution_clock::now();
        
        for (int key : search_keys) {
            table.contains(key);
        }
        
        auto end = high_resolution_clock::now();
        return duration_cast<microseconds>(end - start).count();
    }
};
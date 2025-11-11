#ifndef MENUUTILS_H
#define MENUUTILS_H

#include <fstream>
#include <string>
#include "Set.h"
#include <vector>
#include "DoubleHashTable.h"
#include "CuckooHashTable.h"

using namespace std;

enum class Tasks {
    calculateRPN = 1,
    maxIntersection,
    maxPyramidHeight,
    HuffmanAlgorithm,
    FromIntToRoman,
    LFUCache,
    HashAnalis,
};

extern DHashTable<string,string> DHASH;
extern CHashTable<string, string> CHASH;
extern hashSet<string> globalSet;

inline void save_dhash(const string& filename, const DHashTable<string,string>& inputDHash) {
    ofstream out(filename);
    auto elements = inputDHash.get_elements();
    for (const auto& elem : elements) {
        out << elem.first << " " << elem.second << endl;
    }
}

inline void load_dhash(const string& filename, DHashTable<string,string>& inputDHash) {
    ifstream in(filename);
    string x, y;
    while (in >> x >> y) {
        if (!x.empty()) {
            inputDHash.insert(x,y);
        }
    }
}

inline void save_chash(const string& filename, const CHashTable<string,string>& inputCHash) {
    ofstream out(filename);
    auto elements = inputCHash.get_elements();
    for (const auto& elem : elements) {
        out << elem.first << " " << elem.second << endl;
    }
}

inline void load_chash(const string& filename, CHashTable<string,string>& inputCHash) {
    ifstream in(filename);
    string x, y;
    while (in >> x >> y) {
        if (!x.empty()) {
            inputCHash.insert(x,y);
        }
    }
}

inline void save_set(const string& filename, const hashSet<string>& inputSet) {
    ofstream out(filename);
    auto elements = inputSet.get_elements();
    for (const auto& elem : elements) {
        out << elem << " ";
    }
}

inline void load_set(const string& filename, hashSet<string>& inputSet) {
    ifstream in(filename);
    string x;
    while (in >> x) {
        if (!x.empty()) {
            inputSet.add(x);
        }
    }
}


void execute_query(const string& query);
void showMenu();
void produceProgram(Tasks program);

#endif //MENUUTILS_H

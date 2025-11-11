#ifndef TASKS_FUNCTIONS_H
#define TASKS_FUNCTIONS_H

#include <vector>

#include "Array.h"
#include "Set.h"

struct Block {
    int width;
    int height;

    Block() : width(0), height(0) {}
    Block(int width, int height) : width(width), height(height) {}
};

double solvingRPN(const string& input);

template<typename T>
pair<pair<hashSet<T>, hashSet<T>>, size_t> find_max_intersection(const vector<hashSet<T>>& sets) {
    if (sets.size() < 2) {
        throw invalid_argument("Необходимо минимум 2 множества");
    }

    size_t max_intersection_size = 0;
    size_t set1_index = 0, set2_index = 1;

    for (size_t i = 0; i < sets.size(); ++i) {
        for (size_t j = i + 1; j < sets.size(); ++j) {
            size_t current_intersection = sets[i].intersection_size(sets[j]);
            if (current_intersection > max_intersection_size) {
                max_intersection_size = current_intersection;
                set1_index = i;
                set2_index = j;
            }
        }
    }

    return make_pair(make_pair(sets[set1_index], sets[set2_index]), max_intersection_size);
}

bool compareBlocks(const Block& a, const Block& b);
void sortBlocks(Array<Block>& blocks);
int calculateMaxPyramidHeight(Array<Block>& blocks);
string fromIntToRoman(const int& originalNum);

#endif

#include "Tasks_Functions.h"
#include "Stack.h"
#include "Set.h"
#include "Array.h"
#include "DoubleHashTable.h"
#include <vector>
#include <string>
#include <sstream>


using namespace std;

double solvingRPN(const string& input) {
    Stack<double> stack;
    stringstream ss(input);
    string token;
    while (ss >> token){
        if (token == "+" or token == "-" or token == "/" or token == "*") {
            const double first_int = stack.pop();
            const double second_int = stack.pop();
            switch (token[0]) {
                case '+': stack.push(first_int + second_int); break;
                case '-': stack.push(second_int - first_int); break;
                case '/': stack.push(second_int / first_int); break;
                case '*': stack.push(first_int * second_int); break;
                default: cout << "Неизвестная операция" << endl;
            }
        }
        else {
            stack.push(stod(token));
        }
    }
    double result = stack.pop();
    return result;
}

bool compareBlocks(const Block& a, const Block& b) {
    if (a.width == b.width) {
        return a.height > b.height;
    }
    return a.width > b.width;
}

void sortBlocks(Array<Block>& blocks) {
    int n = blocks.a_size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Block block1 = blocks.get(j);
            Block block2 = blocks.get(j + 1);
            if (!compareBlocks(block1, block2)) {
                Block temp = block1;
                blocks.replace(j, block2);
                blocks.replace(j + 1, temp);
            }
        }
    }
}

int calculateMaxPyramidHeight(Array<Block>& blocks) {
    sortBlocks(blocks);

    int totalHeight = 0;
    int prevWidth = -1;

    for (int i = 0; i < blocks.a_size(); i++) {
        Block currentBlock = blocks.get(i);
        if (currentBlock.width != prevWidth) {
            totalHeight += currentBlock.height;
            prevWidth = currentBlock.width;
        }
    }

    return totalHeight;
}

string fromIntToRoman(const int& originalNum){
        DHashTable<int, string> romanMap;

        romanMap.insert(1000, "M");
        romanMap.insert(900, "CM");
        romanMap.insert(500, "D");
        romanMap.insert(400, "CD");
        romanMap.insert(100, "C");
        romanMap.insert(90, "XC");
        romanMap.insert(50, "L");
        romanMap.insert(40, "XL");
        romanMap.insert(10, "X");
        romanMap.insert(9, "IX");
        romanMap.insert(5, "V");
        romanMap.insert(4, "IV");
        romanMap.insert(1, "I");
        
        string result = "";
        int num = originalNum;
        
        vector<int> values = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
        
        for (int value : values) {
            while (num >= value) {
                result += romanMap.get(value);
                num -= value;
            }
        }
        
        return result;
}

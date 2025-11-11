#include "HuffmanAlgorithm.h"
#include <queue>
#include <unordered_map>
#include <map>
#include <iostream>
#include <string>

using namespace std;

struct treeNode {
    char ch;
    int frequency;
    treeNode *left, *right;

    treeNode(char ch, int freq, treeNode *l, treeNode *r) : ch(ch), frequency(freq), left(l), right(r) {}
};

struct comparator {
    bool operator()(treeNode* left, treeNode* right)
    {
        return left->frequency > right->frequency;
    } 
};

void encode(treeNode* root, string str, map<char, string>& codes){
    if (root == nullptr) {
        return;
    }

    if (!root->left and !root->right){
        codes[root->ch] = str;
    }

    encode(root->left, str + '0', codes);
    encode(root->right, str + '1', codes);
}

void decode(treeNode* root, int& index, string str) {
    if (root == nullptr) {
        return;
    }

    if (!root->left and !root->right) {
        cout << root->ch;
        return;
    }

    index++;

    if (str[index] == '0'){
        decode(root->left, index, str);
    }
    else {
        decode (root->right, index, str);
    }
}

void buildHuffmanTree(string text){
    unordered_map<char, int> frequency;
    for (auto ch: text){
        frequency[ch]++;
    }

    priority_queue<treeNode*, vector<treeNode*>, comparator> pq;

    for (auto pair: frequency){
        pq.push(new treeNode(pair.first, pair.second, nullptr, nullptr));
    }

    while (pq.size() != 1) {
        treeNode* left = pq.top(); pq.pop();
        treeNode* right = pq.top(); pq.pop();

        int freqSum = left->frequency + right->frequency;
        pq.push(new treeNode('\0', freqSum, left, right));
    }

    treeNode* root = pq.top();
    map<char, string> codes;

    encode(root, "", codes);

    cout << "Строка закодирована, коды символов:" << endl;
    for (auto pair: codes){
        cout << pair.first << " - " << pair.second << endl;
    }

    cout << "Изначальная строка: " << text << endl;

    string codedText = "";
    for (auto ch: text){
        codedText += codes[ch];
    }

    cout << "Закодированная строка: " << codedText << endl;


    int index = -1;
    cout << "Раскодированная строка: ";
    while (index < static_cast<int>(codedText.size()) - 1){
        decode(root, index, codedText);
    }
}
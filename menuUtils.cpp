#include "menuUtils.h"
#include <iostream>
#include <sstream>
#include "Array.h"
#include "Tasks_Functions.h"
#include "Set.h"
#include "HuffmanAlgorithm.h"
#include <string>
#include "LFUChace.h"
#include "CuckooHashTable.h"
#include "DoubleHashTable.h"
#include "HashAnalis.h"

using namespace std;

DHashTable<string,string> DHASH;
CHashTable<string, string> CHASH;
hashSet<string> globalSet;

void execute_query(const string& query){
    stringstream ss(query);
    string cmd;
    ss >> cmd;
    string value;
    string x,y;
    if (cmd == "SETADD"){
        ss >> value;
        globalSet.add(value);
    }
    else if (cmd == "SETDEL"){
        ss >> value;
        globalSet.remove(value);
    }
    else if (cmd == "SET_AT"){
        ss >> value;
        bool include = globalSet.contains(value);
        cout << (include ? "Элемент есть в множестве" : "Элемента нет в множестве") << endl;
    }
    else if (cmd == "CHASHADD"){
        ss >> x >> y;
        CHASH.insert(x,y); 
    }
    else if (cmd == "CHASHDEL"){
        ss >> x;
        CHASH.remove(x);
    }
    else if (cmd == "DHASHADD"){
        ss >> x >> y;
        DHASH.insert(x,y); 
    }
    else if (cmd == "DHASHDEL"){
        ss >> x;
        DHASH.remove(x);
    }
    
    else {
        throw invalid_argument ("Неверная команда\n Доступные команды: SETADD, SETDEL, SET_AT, CHASHADD, CHASHDEL, DHASHADD, DHASHDEL");
    }
}


void produceProgram(Tasks program) {
    switch (program) {
        case Tasks::calculateRPN: {
            cout << "Введите выражение в постфиксной форме для вычисления" << endl;
            string input;
            getline(cin, input);
            cin.ignore();
            double result = solvingRPN(input);

            cout << "Выражение " << input << " равно " << result << endl;
            break;
        }
        case Tasks::maxIntersection: {
            cout << "Введите подмножества множества в виде {..., ...}{..., ..., ...}...{...}" << endl;
            vector<hashSet<int>> sets;
            string input;
            getline(cin, input);
            stringstream ss(input);
            char ch;

            while (ss >> ch) {
                if (ch == '{') {
                    hashSet<int> current_set;
                    int num;

                    while (ss >> num) {
                        current_set.add(num);
                        if (ss >> ch) {
                            if (ch == '}') break;
                            if (ch == ',') continue;
                        }
                    }
                    sets.push_back(current_set);
                }
            }

            auto result = find_max_intersection(sets);
            auto sets_pair = result.first;
            auto intersection_size = result.second;

            cout << "Множества с максимальным пересечением:" << endl;
            sets_pair.first.print();
            sets_pair.second.print();
            cout << "Количество общих элементов: " << intersection_size << endl;

            auto common_elements = sets_pair.first.intersection(sets_pair.second);
            common_elements.print();
            break;
        }
        case Tasks::maxPyramidHeight: {
            cout << "Введите количество блоков и ширину и длину каждого блока" << endl;
            int N;
            cin >> N;

            Array<Block> blocks;
            for (int i = 0; i < N; i++) {
                int width, height;
                cin >> width >> height;
                blocks.push_back(Block(width, height));
                cin.ignore();
            }

            int result = calculateMaxPyramidHeight(blocks);
            cout << "Максимальная высота пирамиды равна " << result << endl;
            break;
        }
        case Tasks::HuffmanAlgorithm: {
            cout << "Введите строку для шифрования" << endl;
            string text;
            getline(cin, text);
            buildHuffmanTree(text);
            break;
        }

        case Tasks::FromIntToRoman: {
            cout << "Введите число для перевода в римскую цифру" << endl;
            int num;
            cin >> num;
            string romanInt = fromIntToRoman(num);
            cout << num << " = " << romanInt << endl;
            break; 
        }

        case Tasks::LFUCache: {
            cout << "Введите размер LFU кеша" << endl;
            int capacity;
            cin >> capacity;
            LFUCache LFU(3);
            cout << "Введите запрос для LFU кеша" << endl;
            while (true){
                string input;
                getline(cin, input);
                stringstream ss (input);
                string query;
                while (ss >> query){
                    if (query == "SET"){
                        int x, y;
                        ss >> x >> y;
                        LFU.set(x,y);
                    }
                    else if (query == "GET"){
                        int x; 
                        ss >> x;
                        cout << LFU.get(x);
                    }
                    else if (query == "PRINT"){
                        LFU.print();
                    }
                    else{
                        throw invalid_argument("Неизвестная команда \n Для LFU кеша доступны команды SET (x,y), GET (x), PRINT");
                    }
                }
        }
        break;
        }
        case Tasks::HashAnalis: {
            HashAnalysis analyzer;
            analyzer.performAnalysis();
            break;
        }

        default: cerr << "Ошибка";
    }
}

void showMenu() {
    while (true) {
    cout << "Выберите номер задания\n";
    cout << "1 - Вычисление польской обратной записи\n";
    cout << "2 - Нахождение максимального сходства множества\n";
    cout << "3 - Нахождение максимальной высоты пирамиды\n";
    cout << "4 - Сжатие строки алгоритмом Хаффмана\n";
    cout << "5 - Преобразование целого числа в римскую цифру\n";
    cout << "6 - Работа с LFU кэшем\n";
    cout << "7 - Проведение эмпирического анализа и сравнения хеш-функций\n";
    cout << "0 - Завершение работы\n";

    int choice;
    try {
        cin >> choice;
        cin.ignore();
        if (choice < 0 or choice > 7 ) {
            system("clear");
            throw runtime_error("Неправильный выбор, введите от 1 до 5");
        }

        if (choice == 0) {
            system("clear");
            return;
        }

        produceProgram(static_cast<Tasks>(choice));
    }
    catch(exception& e) {
        cout << e.what() << endl;
    }
}
}

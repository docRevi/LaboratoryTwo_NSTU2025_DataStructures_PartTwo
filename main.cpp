#include <iostream>

#include "menuUtils.h"

using namespace std;

string filename;

int main(int argc, char* argv[]) {
    system("clear");
    string query;
        if (argc == 5) {
            for (int i = 1; i < argc; ++i) {
                string arg = argv[i];
                if (arg == "--file" && i + 1 < argc) {
                    filename = argv[++i];
                } else if (arg == "--query" && i + 1 < argc) {
                    query = argv[++i];
                }
            }
            load_chash(filename + ".chash", CHASH);
            load_dhash(filename + ".dhash", DHASH);
            load_set(filename + ".set", globalSet);
            execute_query(query);
            save_set(filename + ".set", globalSet);
            save_chash(filename + ".chash", CHASH);
            save_dhash(filename + ".dhash", DHASH);
        } 
        else {
            showMenu();
        }
    return 0;
}
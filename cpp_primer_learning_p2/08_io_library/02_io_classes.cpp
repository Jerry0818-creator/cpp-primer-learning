//
// Created by jerry on 16/12/26.
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <fstream>
#include<cstdlib>
#include <deque>
using namespace std;

int main() {

    deque<string> foods;
    ifstream f("foods2.txt");

    if (!f) {
        cerr << "Failed to open foods2.txt\n";
        return 1;
    }

    string food;
    while (f >> food) {
        foods.push_back(food);
    }

    for (const string& item : foods) {
        cout << item << '\n';
    }

    f.close();
    return 0;

}


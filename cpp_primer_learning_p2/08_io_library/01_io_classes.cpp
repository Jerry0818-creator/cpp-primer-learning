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


void process_input(std::istream& is) {
    std::string word;
    if (is >> word) {
        std::cout << "读取到: " << word << '\n';
    }
}


int main() {

    //cin.clear() used to tuns off the failure bits
    //code to turn off (failbit and badbit) ->  cin.clear(),
    /*
     *cin.rdstate() is a pure getter —
     *it simply reads the stream's internal error-state bitmask and
     *returns it without modifying anything.
     */
    //cin.rdstate member && bitwise operators are used to produce a
    //desired new state
    //-----
        auto old_state = std::cin.rdstate();
        cin.clear();
        process_input(cin);
        std::cin.setstate(old_state);
        cout << old_state << endl;
    //----- below is to pretain the eofbit while bitwise the failbit and badbit
        cin.clear(old_state & ~cin.failbit & ~cin.badbit);
        cout << old_state<< endl;

    //-----output buffer
    cout << "test" << endl; // this used to flush the buffer data and end current line
    cout << "test" << flush; // used to flush the buffer data only
    //test
    cout << "test" << ends; // ends current line only
    cout << endl;
    //testtest
    //------unitbuf, it's essentially useful in debugging a crash/ codes that has '\n'
    cout << unitbuf; // internal "cout" will be set from 0 to 1 in unibuf,enable the rest
                     // of cout to be flashed, while nounitbuf used to restore the buffer
                     // *unitbuf cannot flashs if program crashes
    cout << "step 1 ....";
    cout << "step 2 ....";
    cout << nounitbuf; //restore the buffer
    cout << "step 3 ....\n";

    //-----input and output stream pg 341
    //string x;
    //cout << unitbuf;

    // /*without the tie(&cout), may let user felt stuck at
    //  *cout << "enter a number" ;
    //  *standard internal code has already use cin.tie(&cout) to solve the problem,
    //  *to temporary tie without the address of cout, using
    //  */
    // ostream *old_tie = cin.tie(nullptr);
    // // cout << "enter a number" ;
    // // cin >> x;
    // // cout << x;
    // cout << "[Untied] Enter word 1 (no newline shown yet): ";
    // string word;
    // if (cin >> word) {
    //     // 直到这里遇到 '\n' 或缓冲区刷新，前面没带 '\n' 的提示才会一起出来
    //     cout << " -> read word: " << word << '\n';
    // }
    //----- one item only pg 341 use #include <fstream>
    cout << unitbuf;
    cout << "Item" ;
    string item;
    cin.ignore();
    cin.clear();
    getline(cin,item);
    ofstream file("items.txt");
    file << item;
    file.close();

    //------ multiple items dynamic array recall
    cin.tie(&cout);
    int size = 0;
    cout << "Enter the size : " << endl;
    if (!(cin >> size) || size <= 0) {
        cout << "Invalid size\n";
        return 1;
    }


    int* arr = (int*)malloc(static_cast<size_t>(size) * sizeof(int));
    if (arr == nullptr) {
        cout << "memory allocation failed" << endl;
        return 1;
    }

    for (int i = 0; i < size; i++) {
        cout << "Enter item " << i << ": ";
        if (!(cin >> arr[i])) {
            cout << "Invalid input\n";
            free(arr);
            return 1;
        }
    }

    for (int i = 0; i < size; i++) {
        cout << "arr[" << i << "] = " << arr[i] << '\n';
    }

    free(arr);
    arr = nullptr;


    //------ multiple items in fstream------ method 1
    deque<string> foods = {"lemons","cheesecake","salmon"};
    ofstream a("foods.txt");
    for (int i = 0 ; i < sizeof(foods)/sizeof(foods[0]) ; i++ ) {
        a << foods[i];
    }
    file.close();













    return 0;






    return 0;
}
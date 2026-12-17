//
// Created by jerry on 16/12/26.
//

#include<iostream>
#include<array>
#include<vector>
#include<cstdlib>
using namespace std;

int main() {
    int a[10]; // stack
    int* b = (int*) malloc(10*sizeof(int));  // heap in c++ int*b = new int[10]
    if (b ==nullptr){return 1 ;}
    for (int i = 0; i <10;++i) {
        b[i] = i + 1;
    }

    free(b); // delete[b]
    b = nullptr;
     

return 0;
}
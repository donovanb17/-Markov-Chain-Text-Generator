#include <iostream>
#include <string>
#include "markov.h"
using namespace std;

int main() {
    string words[] = {"the", "cat", "sat", "down"};

    cout << joinWords(words, 0, 2) << endl;
    cout << joinWords(words, 1, 2) << endl;
    cout << joinWords(words, 1, 3) << endl;
    return 0;
}
#include <iostream>
#include <string>
#include "markov.h"
using namespace std;

int main() {
    //string words[] = {"the", "cat", "sat", "down"};

    //cout << joinWords(words, 0, 2) << endl;
    //cout << joinWords(words, 1, 2) << endl;
    //cout << joinWords(words, 1, 3) << endl;

    std::string words[1000];
    int count = readWordsFromFile("test.txt", words, 1000);
    std::cout << "Read " << count << " words" << std::endl;
    for (int i = 0; i < 10 && i < count; i++) {
        std::cout << words[i] << std::endl;
    }

    
    return 0;
}
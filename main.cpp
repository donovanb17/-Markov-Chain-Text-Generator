#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "markov.h"
using namespace std;

/*
g++ -std=c++17 main.cpp markov.cpp -o markov
./markov
*/


    //string words[] = {"the", "cat", "sat", "down"};
    //int count = 0;
    //cout << joinWords(words, 0, 2) << endl;
    //cout << joinWords(words, 1, 2) << endl;
    //cout << joinWords(words, 1, 3) << endl;

    //std::string words[1000];
    //int count = readWordsFromFile("test.txt", words, 1000);
    //std::cout << "Read " << count << " words" << std::endl;
    //for (int i = 0; i < 10 && i < count; i++) {
    //    std::cout << words[i] << std::endl;
    //}

/* void printChain(const string prefixes[], const string suffixes[], int size) {
    cout << "returned " << size << endl;
    for (int i = 0; i < size; i++) {
        cout << "  [" << prefixes[i] << "] -> [" << suffixes[i] << "]" << endl;
    }
} */

int main() {
    // srand(time(0));   // seed once, at the start of main

    // The spec's example chain
    string prefixes[] = {"the", "cat", "the", "the"};
    string suffixes[] = {"cat", "sat", "dog", "bird"};
    cout << generateText(prefixes, suffixes, 4, 1, 20) << endl;
    /* cout << "--- order 1 (expect 3 pairs) ---" << endl;
    size = buildMarkovChain(words, 4, 1, prefixes, suffixes, 100);
    printChain(prefixes, suffixes, size);
    // expect: [the]->[cat]  [cat]->[sat]  [sat]->[down]

    cout << "--- order 2 (expect 2 pairs) ---" << endl;
    size = buildMarkovChain(words, 4, 2, prefixes, suffixes, 100);
    printChain(prefixes, suffixes, size);
    // expect: [the cat]->[sat]  [cat sat]->[down]

    cout << "--- order 3 (expect 1 pair) ---" << endl;
    size = buildMarkovChain(words, 4, 3, prefixes, suffixes, 100);
    printChain(prefixes, suffixes, size);
    // expect: [the cat sat]->[down]

    cout << "--- duplicates, order 1 (expect 5 pairs) ---" << endl;
    string dup[] = {"the", "cat", "the", "dog", "the", "cat"};
    size = buildMarkovChain(dup, 6, 1, prefixes, suffixes, 100);
    printChain(prefixes, suffixes, size);
    // expect: the->cat, cat->the, the->dog, dog->the, the->cat
    // "the" should appear as a prefix 3 times (duplicates are kept!)

    cout << "--- edge cases (all expect 0 unless noted) ---" << endl;
    cout << buildMarkovChain(words, 4, 0, prefixes, suffixes, 100) << "  order 0" << endl;
    cout << buildMarkovChain(words, 4, 4, prefixes, suffixes, 100) << "  order 4" << endl;
    cout << buildMarkovChain(words, 1, 1, prefixes, suffixes, 100) << "  numWords == order" << endl;
    cout << buildMarkovChain(words, 0, 1, prefixes, suffixes, 100) << "  numWords 0" << endl;
    cout << buildMarkovChain(words, 4, 1, prefixes, suffixes, 0) << "  maxChainSize 0" << endl;
    cout << buildMarkovChain(words, 4, 1, prefixes, suffixes, 2)
         << "  maxChainSize 2 (expect 2: stops at capacity)" << endl;

    

    for (int i = 0; i < 10; i++) {
        std::cout << getRandomSuffix(prefixes, suffixes, 4, "the") << std::endl;
    }
    */

    return 0;
}
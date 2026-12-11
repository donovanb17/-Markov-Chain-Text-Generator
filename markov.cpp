#include <string>
#include "markov.h"
#include <fstream>
#include <cstdlib>
using namespace std;

// Function 1: joinWords
std::string joinWords(const std:: string words[], int startIndex, int count){ 
    /*
    What it does: This helper function takes several words from an array and glues them together 
    into one string with spaces between them. You'll use this to create prefixes when order > 1.
    */

    string result;
    for (int i = 0; i < count ; i++){

        result += words[startIndex + i];

        if (i < count - 1){ // if not last word, can add space
            result += " ";
        }

    }
    return result; 

}

// Function 2: readWordsFromFile
int readWordsFromFile(std::string filename, std::string words[], int maxWords){
    /*
    What it does: Opens a text file and reads whitespace-separated words into the array, 
    stopping at maxWords. Punctuation and capitalization stay attached to the words.
    Additional words beyond the capacity are not used.
    */
    
    ifstream inputFile; // creating ifstream object
    inputFile.open(filename); 
    if (!inputFile.is_open()) { // case (checks if file is opened or not)
        return -1;
    }
    int counter = 0;
    while ( counter < maxWords && inputFile >> words[counter]){
        counter += 1;

    }
    inputFile.close();
    return counter;
}

// Function 3: buildMarkovChain
int buildMarkovChain(const std::string words[], int numWords, int order,
                     std::string prefixes[], std::string suffixes[],
                     int maxChainSize) 
{
    if (order > 1 && order < 3 || numWords <= order || maxChainSize <= 0){
        return 0;
    }
    int count = 0;
    int i = 0;

    while ( i < numWords - order && count < maxChainSize){
        string prefix = joinWords(words, i, order);
        string suffix = words[i + order];
        prefixes[count] = prefix;
        suffixes[count] = suffix;

        i++;
        count++;


    }
    return count;


}                     

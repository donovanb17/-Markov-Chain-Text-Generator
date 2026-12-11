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
/* This function scans through all the words and records "what comes after what."
It's like making flashcards: on the front of each card you write a word (or words), 
and on the back you write the word that came after it. 
*/                     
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


// Function 4: getRandomSuffix
std::string getRandomSuffix(const std::string prefixes[], const std::string suffixes[],
                            int chainSize, std::string currentPrefix)
/* Given a prefix like "the cat", this function finds ALL the entries in the chain that have that prefix,
then randomly picks one of the corresponding suffixes. It's like flipping through your flashcards,
finding all the ones with "the cat" on the front, and randomly picking one to see what's on the back.
*/                            
{   
    int matchCount = 0;
    for (int i = 0; i < chainSize - 1; i++){
        if (prefixes[i] == currentPrefix){
            matchCount++;
        }
    }
    if (matchCount == 0){
        return "";
    }

    int pick = rand() % matchCount;
    int SecondCounter = 0;
    for (int i = 0; i < chainSize - 1; i++){
        if(prefixes[i] == currentPrefix){
            if (SecondCounter == pick){
                return suffixes[i];
            }
        SecondCounter++;     

        }
    }
    return "";
}

// Function 5: getRandomPrefix
std::string getRandomPrefix(const std::string prefixes[], int chainSize){
    /* this function just picks a random prefix from your chain to use as the
    starting point for text generation. It's like closing your eyes and pointing
     at a random flashcard to start with. */

     if (chainSize <= 0){
        return "";
     }
     int RandIndex = rand() % chainSize;
     return prefixes[RandIndex];
}

// Function 6: generateText
std::string generateText(const std::string prefixes[], const std::string suffixes[],
                         int chainSize, int order, int numWords)
{
    /* "walks" the Markov chain to generate new text. It picks a random starting point,
    then keeps asking "what word comes next?" over and over, building up a sentence word by word.
    */
    string currentPrefix = getRandomPrefix(prefixes, chainSize); // get a starting prefix
    if (chainSize <= 0 || order < 1 || order > 3 || numWords < order){
        return "";
    }


    string result;

    result += currentPrefix; 
    std::string currentWords[3];
    string temp = "";
    int wordIndex = 0;
    for (int i = 0; i < currentPrefix.length(); i++){
        if (currentPrefix[i] == ' ' ){
            currentWords[wordIndex] = temp;
            wordIndex++;
            temp = "";
        }
        else {
            temp += currentPrefix[i];
        }
    }
    currentWords[wordIndex] = temp;

    int foo = (numWords - order);

    for (int i = 0; i < foo; i++){
    string newword = getRandomSuffix(prefixes, suffixes,
                            chainSize, currentPrefix);
    if (newword == ""){
        break;
    }        
    result += " " + newword;

    for (int j = 0; j < order - 1; j++){
        currentWords[j] = currentWords[j + 1];
    }
    currentWords[order - 1] = newword;
    currentPrefix = joinWords(currentWords, 0, order);
    }

    return result;




}                         

#include <string>
#include "markov.h"
#include <fstream>
#include <cstdlib>
using namespace std;


std::string joinWords(const std:: string words[], int startIndex, int count){ 
/*  Function 1: joinWords(helper):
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
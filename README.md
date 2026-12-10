# Markov Chain Text Generator

A program that reads text from a file, learns which words follow which, and then generates new text based on those patterns. This technique is called a Markov chain.

## How to use this document

1. Read the section below about what a Markov chain is.
2. Skim the Required Functions section to see what code you will need to write.
3. Follow the Step-by-Step Implementation Guide.

## What is a Markov Chain?

A Markov chain predicts what comes next by looking only at what just happened. For text, this means: given the current word (or words), what word is likely to follow?

We analyze real text and record patterns. If we read a whole book, we can count how often each word follows each other word. Then we use those patterns to generate new text that "sounds like" the original.

### Worked example (order 1)

Training text:

"The cat sat on the mat. The cat saw the dog. The dog ran away. The cat sat down."

We scan the text word by word and record what follows each word as a pair: a prefix (the current word) and a suffix (the word after it). With order 1, each prefix is a single word.

```
Position 1:  prefix = "The"    suffix = "cat"
Position 2:  prefix = "cat"    suffix = "sat"
Position 3:  prefix = "sat"    suffix = "on"
Position 4:  prefix = "on"     suffix = "the"
Position 5:  prefix = "the"    suffix = "mat."
Position 6:  prefix = "mat."   suffix = "The"
Position 7:  prefix = "The"    suffix = "cat"
Position 8:  prefix = "cat"    suffix = "saw"
Position 9:  prefix = "saw"    suffix = "the"
Position 10: prefix = "the"    suffix = "dog."
Position 11: prefix = "dog."   suffix = "The"
Position 12: prefix = "The"    suffix = "dog"
Position 13: prefix = "dog"    suffix = "ran"
Position 14: prefix = "ran"    suffix = "away."
Position 15: prefix = "away."  suffix = "The"
Position 16: prefix = "The"    suffix = "cat"
Position 17: prefix = "cat"    suffix = "sat"
Position 18: prefix = "sat"    suffix = "down."
```

We store every occurrence, including duplicates. Grouped:

```
"The"  -> ["cat", "cat", "dog", "cat"]  (75% cat, 25% dog)
"cat"  -> ["sat", "saw", "sat"]         (67% sat, 33% saw)
"sat"  -> ["on", "down."]               (50/50)
"the"  -> ["mat.", "dog."]              (50/50)
```

The duplicates are what give us probability. When we randomly pick from "The"'s list, we're 3x more likely to get "cat" than "dog" because "cat" appears 3 times.

### Generating text from the chain

To generate new text, we "walk" the chain:

1. Start with a word, say "The".
2. Find all entries where prefix = "The": ["cat", "cat", "dog", "cat"].
3. Randomly pick one. Say we get "cat" (75% likely).
4. Current word is "cat". Entries: ["sat", "saw", "sat"].
5. Randomly pick one. Say we get "saw".
6. Current word is "saw". Entries: ["the"].
7. Only one choice, so we get "the".
8. Look up "the": ["mat.", "dog."]. Say we pick "dog."
9. Continue until the requested maximum is reached or the current prefix has no successor.

Possible output: "The cat saw the dog. The cat sat down."

This sequence of sentences did not appear contiguously in the training text, but every adjacent word pair did. A Markov generator can recombine observed transitions; it cannot invent an unobserved transition.

## Understanding the "order" parameter

The order (also called "prefix length" or "state size") controls how many words the chain looks at when predicting the next word.

**Order 1:** looks at only the previous 1 word. Example: if the current word is "the", look up all words that ever followed "the". Result: more random and chaotic output. Grammatically awkward but very "creative."

**Order 2:** looks at the previous 2 words together. Example: if the current words are "the cat", look up all words that ever followed "the cat". Result: often more local context than order 1, although quality depends on the training text.

**Order 3 or higher:** looks at 3+ previous words. Example: "the cat sat". Result: very coherent output, but often just reproduces chunks of the original text verbatim.

The tradeoff: lower order = more random, higher order = more similar to the original. Your program should support orders 1, 2, and 3.

### Worked example: order 1 vs order 2

Training text:

"I went to the store. I went to the park. I walked to the store. She went to the movies."

**Order 1** (single-word prefixes):

```
"I"       -> ["went", "went", "walked"]
"went"    -> ["to", "to", "to"]
"to"      -> ["the", "the", "the", "the"]
"the"     -> ["store.", "park.", "store.", "movies."]
"walked"  -> ["to"]
```

With order 1 the chain loses context. "the" can lead to "store.", "park.", or "movies.", but the chain doesn't remember who went or how they got there.

Possible output: "She went to the park. I went to the movies."

Neither of those appeared as a complete sentence in the training text, but every adjacent pair did. "She walked" is impossible here, even with order 1, because "She" was only followed by "went".

**Order 2** (two-word prefixes, joined together):

```
"I went"        -> ["to", "to"]
"went to"       -> ["the", "the", "the"]
"to the"        -> ["store.", "park.", "store.", "movies."]
"I walked"      -> ["to"]
"walked to"     -> ["the"]
"She went"      -> ["to"]
"the store."    -> ["I", "She"]
"the park."     -> ["I"]
```

Order 2 keeps two words of context. "I went" and "She went" are separate prefixes, both followed by "to". Once the current prefix is "to the", the chain can choose any recorded successor of "to the". It does not remember the subject from earlier in the sentence.

Possible output: "I went to the park. I walked to the store. She went to the movies."

Every three-word window must have appeared in the training text, but whole sentences need not have. For example, "She went to the park." is possible with order 2: "She went" -> "to", "went to" -> "the", "to the" -> "park.".

Higher order keeps more local context and may repeat longer portions of the source. Lower order allows more recombination. Compare orders 1, 2, and 3 on the same training text; no order guarantees grammatical or novel output.

## Header files and include guards

### What is a header file?

The header file (.h) contains function declarations: the function name, parameter types, and return type. The implementations belong in markov.cpp. Ordinary non-inline function bodies do not belong in this project's header.

The compiler processes each .cpp file separately. If main.cpp calls a function defined in markov.cpp, the compiler needs to know that function exists. The header provides that information.

### What are include guards?

A header may be included more than once while one .cpp file is processed, directly or through another header. Repeating a compatible function declaration is legal, but other repeated contents (like a class definition) can cause a redefinition error.

Include guards make the preprocessor process the guarded contents only once per translation unit (one .cpp file plus its included headers):

```cpp
#ifndef MARKOV_H
#define MARKOV_H
#include <string>
// Your declarations go here

#endif
```

- `#ifndef MARKOV_H` means "if MARKOV_H is NOT defined, continue."
- `#define MARKOV_H` defines it so it now exists.
- `#endif` ends the conditional section.

The first inclusion defines MARKOV_H and processes the header. Later inclusions in that same .cpp file skip it. Each .cpp file is compiled separately, so the guard does not prevent duplicate function definitions across different .cpp files. Put each ordinary function definition in markov.cpp only.

The name can be anything, but by convention use the filename in ALL_CAPS with underscores. Always use include guards in every header you write.

## Required file structure

- **main.cpp** - contains main(), handles user input/output, calls your Markov functions.
- **markov.h** - contains the six function declarations and includes <string> inside its include guard so std::string is declared even when this header is included first.
- **markov.cpp** - contains the function definitions.

Compile with:

```
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp markov.cpp -o markov
```

## Required functions

Declare all six functions in markov.h, inside its include guard and after `#include <string>`. Implement them in markov.cpp. Include each library header in the file that uses it (for example <fstream> for file reading and <cstdlib> for rand in markov.cpp). The outlines use short names like `string` and `rand`; qualify them with `std::` in your code, or use the `using` directive taught in class.

### Function 1: joinWords (helper)

```cpp
std::string joinWords(const std::string words[], int startIndex, int count);
```

Takes several words from an array and glues them into one string with spaces between them. Used to create prefixes when order > 1.

Parameters:
- `words[]` - the array of words to pull from
- `startIndex` - which position to start from
- `count` - how many words to join

Returns: a single string with the words joined by spaces. The caller must supply a nonnegative startIndex and count whose entire range is within the array. A count of 0 returns an empty string.

How to implement:
1. Create an empty result string.
2. Loop from i = 0 to count - 1:
   - Add words[startIndex + i] to result
   - If this isn't the last word, also add a space
3. Return result.

Example, with words = ["the", "cat", "sat", "down"]:

```
joinWords(words, 0, 2) returns "the cat"
joinWords(words, 1, 2) returns "cat sat"
joinWords(words, 1, 3) returns "cat sat down"
```

### Function 2: readWordsFromFile

```cpp
int readWordsFromFile(std::string filename, std::string words[], int maxWords);
```

Opens a text file and reads whitespace-separated words into the array, stopping at maxWords. Punctuation and capitalization stay attached to the words. Words beyond the capacity are not used.

Parameters:
- `filename` - the file to read (like "alice.txt")
- `words[]` - an empty array to fill with words from the file
- `maxWords` - the max number of words the array can hold; stop reading at this limit

Returns: the number of words actually read (0 for an empty or whitespace-only file). If the file cannot be opened, return -1. A nonpositive capacity permits no array writes.

How to implement:
1. Create an ifstream object and open the file.
2. Check if the file opened. If not, return -1. (If your ifstream is called inputFile, `inputFile.is_open()` is true if the file is open.)
3. Create a counter variable, set it to 0.
4. Use a while loop: `while (counter < maxWords && inputFile >> words[counter])`
5. Inside the loop, increment the counter.
6. After the loop, close the file.
7. Return the counter.

### Function 3: buildMarkovChain

```cpp
int buildMarkovChain(const std::string words[], int numWords, int order,
                     std::string prefixes[], std::string suffixes[],
                     int maxChainSize);
```

Scans through all the words and records "what comes after what." Like flashcards: the front has a word (or words), the back has the word that came after it.

Parameters:
- `words[]` - the array filled by readWordsFromFile
- `numWords` - how many words are in that array
- `order` - how many words to use as the prefix (order 2 = two words joined)
- `prefixes[]` - empty array for the "front of the flashcard"
- `suffixes[]` - empty array for the "back of the flashcard"
- `maxChainSize` - max number of entries the arrays can hold

Returns: the number of prefix-suffix pairs you added.

Important: you WILL have duplicates, and that's good. If "the" is followed by "cat" twice and "dog" once, you'll have three entries. This is how we track probability.

How to implement:
1. Return 0 immediately if order is outside 1-3, numWords <= order, or maxChainSize <= 0. Otherwise set count to 0.
2. Loop while `i < numWords - order` AND `count < maxChainSize`, starting with i = 0. Each entry needs `order` words for the prefix PLUS one more word for the suffix.
3. Inside the loop:
   - Create the prefix with `joinWords(words, i, order)`
   - The suffix is `words[i + order]`
   - Store: `prefixes[count] = prefix;` and `suffixes[count] = suffix;`
   - Increment count
   - The loop condition checks capacity before the next array write
4. Return count.

Example, order = 1, words = ["the", "cat", "sat"]:

```
i=0: prefix = "the",  suffix = "cat"
i=1: prefix = "cat",  suffix = "sat"
```

Example, order = 2, words = ["the", "cat", "sat", "down"]:

```
i=0: prefix = "the cat",  suffix = "sat"
i=1: prefix = "cat sat",  suffix = "down"
```

### Function 4: getRandomSuffix

```cpp
std::string getRandomSuffix(const std::string prefixes[], const std::string suffixes[],
                            int chainSize, std::string currentPrefix);
```

Given a prefix like "the cat", finds ALL entries in the chain with that prefix, then randomly picks one of the corresponding suffixes.

Parameters:
- `prefixes[]` - prefixes from buildMarkovChain
- `suffixes[]` - suffixes from buildMarkovChain
- `chainSize` - how many entries are in the chain
- `currentPrefix` - the prefix to look up (like "the" or "the cat")

Returns: a randomly chosen recorded suffix. If chainSize <= 0 or the prefix has no matches, return "". Never compute rand() % 0.

How to implement:
1. Count how many times currentPrefix appears in prefixes (loop from 0 to chainSize-1). If `prefixes[i] == currentPrefix`, increment matchCount.
2. If matchCount is 0, return "".
3. In main.cpp:
   - Include <cstdlib> and <ctime>.
   - Call `srand(time(0))` once at the start of main().
   - Seeding once lets the sequence vary between runs. Runs started with the same time-based seed can repeat; repeated random choices are also valid.
4. Pick a random number: `int pick = rand() % matchCount;` (0 to matchCount-1)
5. Loop through prefixes again, counting matches. When you find the pick-th match, return the corresponding suffix.
6. If somehow nothing was found, return "".

Example: prefixes = ["the", "cat", "the", "the"], suffixes = ["cat", "sat", "dog", "bird"], currentPrefix = "the":
- "the" is at positions 0, 2, 3, so matchCount = 3
- pick = rand() % 3 gives 0, 1, or 2
- returns suffixes[0], suffixes[2], or suffixes[3] = "cat", "dog", or "bird"

### Function 5: getRandomPrefix

```cpp
std::string getRandomPrefix(const std::string prefixes[], int chainSize);
```

Picks a random prefix from the chain to use as the starting point for generation.

Parameters:
- `prefixes[]` - the array of prefixes
- `chainSize` - how many entries are in the chain

Returns: a randomly selected prefix, or "" when chainSize <= 0.

How to implement:
1. If chainSize <= 0, return "". Otherwise: `int index = rand() % chainSize;`
2. Return `prefixes[index];`

Check for an empty chain before taking a remainder or indexing the array.

### Function 6: generateText

```cpp
std::string generateText(const std::string prefixes[], const std::string suffixes[],
                         int chainSize, int order, int numWords);
```

"Walks" the Markov chain to generate new text. Picks a random starting point, then repeatedly asks "what word comes next?"

Parameters:
- `prefixes[]` - the array of prefixes
- `suffixes[]` - the array of suffixes
- `chainSize` - how many entries are in the chain
- `order` - the chain order (1, 2, or 3); needed to update the prefix
- `numWords` - the maximum number of output words, including the initial prefix. The user must request at least `order` words.

Returns: up to numWords words. Stop early at a dead end; do not invent a transition or restart elsewhere to fill the quota. For an empty chain, invalid order, or numWords < order, return "".

How to implement:
1. Return "" for chainSize <= 0, order outside 1-3, or numWords < order. Otherwise get a starting prefix with getRandomPrefix and store it in currentPrefix.
2. Start your result string with this prefix.
3. Split the prefix into a currentWords array with capacity 3 (use only the first `order` elements):

```cpp
string currentWords[3]; // supports the validated orders 1, 2, and 3
int wordIndex = 0;
string temp = "";
for (int i = 0; i < currentPrefix.length(); i++) {
    if (currentPrefix[i] == ' ') {
        currentWords[wordIndex] = temp;
        wordIndex++;
        temp = "";
    } else {
        temp += currentPrefix[i];
    }
}
currentWords[wordIndex] = temp; // don't forget the last word
```

4. Loop (numWords - order) times:
   - a. Call getRandomSuffix with currentPrefix and assign to a variable called newWord.
   - b. If it returns "", break (dead end).
   - c. Add a space and the new word to your result string.
   - d. Update the sliding window:
     - Loop from j = 0 to j < order - 1: set `currentWords[j] = currentWords[j + 1]`
     - After the loop, set `currentWords[order - 1] = newWord`
     - Rebuild: `currentPrefix = joinWords(currentWords, 0, order)`
5. Return the result string.

Example walkthrough (order 1):

```
Starting prefix: "The"
result = "The"
Iteration 1: getRandomSuffix("The") returns "cat"
  result = "The cat", currentPrefix = "cat"
Iteration 2: getRandomSuffix("cat") returns "sat"
  result = "The cat sat", currentPrefix = "sat"
...
```

...and so on until the requested maximum is reached or no successor exists. The starting prefix counts toward the output limit.

## Git commands reference

You are required to use git to track your progress.

### Setting up (only if not using Codespaces)

If you're using Codespaces your repo is already set up. If working locally, use one of:

- `git init` - creates a new git repository in the current folder
- `git clone <repository-url>` - downloads an existing repository from GitHub

### Commands

- `git status` - shows modified, staged, and untracked files. Run this often.
- `git add <filename>` - stages a specific file for the next commit
- `git add .` - stages ALL modified and new files. Make sure you're not adding files you don't want.
- `git commit -m "message"` - saves your staged changes. Describe WHAT you did, like "Implemented file reading function".
- `git push` - uploads your commits to GitHub. Your code isn't backed up until you push.

First push to a new repository may need:

```
git push -u origin main
```

### Typical workflow

```
git status                              # See what changed
git add main.cpp markov.cpp markov.h    # Stage the files
git commit -m "Implemented buildMarkovChain"
git push                                # Upload to GitHub
```

## Step-by-step implementation guide

Follow these steps in order. Detailed instructions are in the Required Functions section. Complete and test each step before moving on. Make a git commit after each step.

### Step 1: Set up your files

- markov.h: include guards, `#include <string>`, and all six function declarations.
- markov.cpp: include "markov.h" first, then the library headers it uses (<fstream> and <cstdlib>). Start with function bodies returning 0 or "" as appropriate.
- main.cpp: include "markov.h", <iostream>, <cstdlib>, and <ctime>. Start with a main() that prints "Hello".

Test:

```
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp markov.cpp -o markov
./markov
```

If it prints "Hello" with no errors, you're ready.

Git commit:

```
git status
git add .
git commit -m "Set up project file structure"
git push
```

### Step 2: Implement joinWords

Follow Function 1 above.

Test, in main():

```cpp
std::string testWords[] = {"the", "cat", "sat", "down"};
std::cout << joinWords(testWords, 0, 2) << std::endl;  // Should print: the cat
std::cout << joinWords(testWords, 1, 3) << std::endl;  // Should print: cat sat down
```

Git commit: "Implemented joinWords"

### Step 3: Implement readWordsFromFile

Follow Function 2 above. (If your ifstream is called inputFile, `inputFile.is_open()` is true if the file is open.)

Test: create a small test file (like test.txt) with a few sentences, then in main():

```cpp
std::string words[1000];
int count = readWordsFromFile("test.txt", words, 1000);
std::cout << "Read " << count << " words" << std::endl;
for (int i = 0; i < 10 && i < count; i++) {
    std::cout << words[i] << std::endl;
}
```

Git commit: "Implemented readWordsFromFile"

### Step 4: Implement buildMarkovChain

This is the trickiest function. Follow Function 3 carefully.

Test: build a chain and print the first 20 pairs:

```cpp
std::string prefixes[1000], suffixes[1000];
int chainSize = buildMarkovChain(words, count, 1, prefixes, suffixes, 1000);
for (int i = 0; i < 20 && i < chainSize; i++) {
    std::cout << "[" << prefixes[i] << "] -> [" << suffixes[i] << "]" << std::endl;
}
```

Try order 1 first, then order 2. Order 2 prefixes should be two words joined with a space.

Git commit: "Implemented buildMarkovChain"

### Step 5: Implement getRandomSuffix

Follow Function 4 above.

Test: pick a prefix from your chain printout and call getRandomSuffix 10 times:

```cpp
for (int i = 0; i < 10; i++) {
    std::cout << getRandomSuffix(prefixes, suffixes, chainSize, "the") << std::endl;
}
```

Every returned suffix must belong to the selected prefix. With two "cat" entries and one "dog" entry, each selection has a 2/3 chance of "cat". Ten draws may not show that ratio; repetition alone is not a bug.

Git commit: "Implemented getRandomSuffix"

### Step 6: Implement getRandomPrefix

Implement the empty-chain guard and random selection from Function 5.

Test:

```cpp
for (int i = 0; i < 5; i++) {
    std::cout << getRandomPrefix(prefixes, chainSize) << std::endl;
}
```

Every returned value must be a stored prefix. Repeats are allowed. Also test chainSize = 0; the result must be "".

Git commit: "Implemented getRandomPrefix"

### Step 7: Implement generateText

Follow Function 6 above.

Test:

```cpp
std::string output = generateText(prefixes, suffixes, chainSize, 1, 20);
std::cout << output << std::endl;
```

Run several times and check that every transition exists in the chain. Repeated outputs are allowed. Also test a dead end and a request equal to order.

Git commit: "Implemented generateText"

### Step 8: Complete main()

Your main() should:

1. Add `srand(time(0));` at the very beginning.
2. Ask for the filename, order, and maximum number of words. Reject nonnumeric input, order outside 1-3, or a requested count smaller than order; explain the problem and let the user try again.
3. Use a named capacity, e.g. `const int MAX_WORDS = 5000;`. Declare words, prefixes, and suffixes with that capacity and pass the actual capacity to the functions. This project may train on only the first 5000 words of a larger file.
4. Read the file. Explain a -1 result as a file-open failure. If the count is <= order, explain that at least order + 1 training words are needed. Do not try to generate from those inputs.
5. Build the chain and confirm chainSize > 0 before random selection. If the input array filled to capacity, tell the user that at most MAX_WORDS input words were used and additional words, if any, were ignored.
6. Generate up to the requested number of words, stopping if a prefix has no successor.
7. Print the generated text and its actual word count. If it is shorter than requested, explain that generation stopped at a dead end. Count the words in the returned text; do not change the required function signature.

Git commit: "Completed main program"

### Step 9: Test and polish

1. Test with different files. Try downloading a book from Project Gutenberg (gutenberg.org).
2. Test with orders 1, 2, and 3. Notice how the output changes.
3. Test missing and empty files, whitespace-only input, fewer than order + 1 training words, invalid order/count input, input exceeding capacity, and a terminal prefix. None should cause out-of-bounds access or a remainder by zero.

Git commit: "Final polish"

## Tips and hints

- **Array sizes:** Three local std::string arrays of 100000 elements can exhaust the stack before useful work begins. Use the modest 5000-word capacity above, check every bound, and explain the training limit. Storing a whole book is not required.
- **Random numbers:** Include <cstdlib> in each .cpp file that uses rand or srand, and <ctime> where time is used. Seed once at the start of main(). Use `rand() % n` only after confirming n > 0; it is adequate for this exercise, not a promise of different output every time.
- **String comparison:** You can compare strings directly with ==, e.g. `if (prefixes[i] == currentPrefix)`.
- **Updating the prefix:** For order 2+, this is the trickiest part. One approach: keep an array of the last N words (N = order) and use joinWords to rebuild the prefix string after each step.

## Sample program output

```
Enter input filename: test.txt
Enter order (1, 2, or 3): 1
Enter maximum number of words to generate: 10
```

One possible run using the cat-story training text above:

```
The cat saw the dog. The cat sat down.
Generated 9 of at most 10 words. Stopped early: no successor for "down.".

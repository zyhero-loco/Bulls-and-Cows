#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "UtilRand.h"

using namespace std;

vector<int> generateAnswer(unsigned int maxDigits);
void getValidGuess(int maxDigits, vector<int>& guessVec);
void getGuesses(vector<int>& answerVec, int maxDigits);
bool hasOnlyDigits(const string s);
bool isUnique(const vector<int>& v);
void debugShowAnswer(vector<int>& answerVec, string endl = "\n");

string input;

int main()
{
    initRandom();
    const unsigned int maxDigits = 4;

    cout << "*** P02 Bulls and Cows ***\n";
    do {
        cout << "\n************* New Game *************\n";
        vector<int> answer = generateAnswer(maxDigits);
        debugShowAnswer(answer);
        cout << "\n\tGuesses entered must be digits 0-9, " << maxDigits << " digits long, no repetition.\n";
        getGuesses(answer, maxDigits);
        cout << "\n\t*** YOU WIN! ***\n";
        cout << "\nEnter Y to play again (anything else to end): ";
        cin >> input;
    } while (input[0] == 'Y' or input[0] == 'y');
}

// 5040 Valid Permutaions (10*9*8*7) out of 10000 (10^4) Combinations - 4 digits allow 50.4% answers to be valid, not as efficient to redo the enire array
vector<int> generateAnswer(unsigned int maxDigits) {
    static vector<int> temp;
    temp.resize(maxDigits);
    do {
        for (auto& it : temp) {
            it = generateRandomInRange(0, 9);
        }
    } while (not isUnique(temp));
    return temp;
}

void getValidGuess(int maxDigits, vector<int>& guessVec) {
    for (unsigned int it = 0; it < maxDigits; it++) {
        guessVec[it] = (static_cast<int>(input[it]) - 48);
    }
}

void getGuesses(vector<int>& answerVec, int maxDigits) {
    unsigned int guesses = 0;
    vector<int> guess(maxDigits);
    do {
        cout << "\n\tEnter guess: ";
        cin >> input;
        if (hasOnlyDigits(input) and input.length() == maxDigits) {
            getValidGuess(maxDigits, guess);
            if (not isUnique(guess)) {
                cerr << "\t\tError: Digits can not be repeated -- try again!\n";
            } else {
                guesses++;
                unsigned int bulls = 0, cows = 0;
                for (unsigned int it_g = 0; it_g < maxDigits; it_g++) {
                    for (unsigned int it_a = 0; it_a < maxDigits; it_a++) {
                        if (guess[it_g] == answerVec[it_a] and it_g == it_a) {
                            bulls++;
                            break;
                        }
                        else if (guess[it_g] == answerVec[it_a]) {
                            cows++;
                            break;
                        }
                    }
                }
                cout << "\t\tGuess #" << guesses << ": ";
                cout << "Bulls " << bulls << " " 
                     << "Cows " << cows << "\n";
            }
        }
        else if (not hasOnlyDigits(input)) {
            cerr << "\t\tError: Guess can only contain digits -- try again!\n";
        }
        else if (input.length() != maxDigits) {
            cerr << "\t\tError: Guess must be 4 digits -- try again!\n";
        }
    } while (answerVec != guess);
}

bool hasOnlyDigits(const string s) {
    for (auto& it : s) {
        if (static_cast<int>(it) < 48 or static_cast<int>(it) > 57) {
            return false;
        }
    }
    return true;
}

bool isUnique(const vector<int>& v) {
    for (unsigned int it = 0; it < v.size(); it++) {
        for (unsigned int it_rep = it + 1; it_rep < v.size(); it_rep++) {
            if (v[it] == v[it_rep]) {
                return false;
            }
        }
    }
    return true;
}

//debug shows answer
void debugShowAnswer(vector<int>& answerVec, string endl) {
    cout << "\nNumber to Guess: ";
    for (auto& it : answerVec) {
        cout << it;
    }
    cout << "\n";
}

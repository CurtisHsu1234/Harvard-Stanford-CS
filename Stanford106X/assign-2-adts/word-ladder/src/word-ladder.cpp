/**
 * File: word-ladder.cpp
 * ---------------------
 * Implements a program to find word ladders connecting pairs of words.
 */

#include <iostream>
using namespace std;

#include "console.h"
#include "lexicon.h"
#include "strlib.h"
#include "simpio.h"

#include "queue.h"
#include "set.h"

static string getWord(const Lexicon& english, const string& prompt) {
    while (true) {
        string response = trim(toLowerCase(getLine(prompt)));
        if (response.empty() || english.contains(response)) return response;
        cout << "Your response needs to be an English word, so please try again." << endl;
    }
}

static void generateLadder(const Lexicon& english, const string& start, const string& end) {
    //cout << "Here's where you'll search for a word ladder connecting \"" << start << "\" to \"" << end << "\"." << endl;
    string star = start;
    string lad;
    Vector<string> ladder;
    Vector<string> ladder2;
    Queue<Vector<string>> check;
    Set<string> set;

    if (check.isEmpty() == true) {
        for (int i = 0; i < star.length(); ++i) {
            for (int q = 97; q < 123; ++q) {
                star = start;
                if (star[i] != q) {
                    star[i] = q;
                    if (english.contains(star)) {
                        set.add(star);
                        ladder.add(start);
                        ladder.add(star);
                        check.enqueue(ladder);
                        ladder.clear();
                    }
                }
            }
        }
    }
    ladder.clear();
    star = start;

    while (check.isEmpty() == false) {
        ladder = check.dequeue();        
        ladder2 = ladder;
        if (ladder2.isEmpty() == false) {
            lad = ladder2.back();
        }

        if (end == lad) {          
            cout << "Found ladder: ";
            for(int i = 0; i < ladder2.size(); ++i){
                cout << ladder2[i] << " ";
            }
            cout << endl << endl;
            break;
        }

        for (int i = 0; i < star.length(); ++i) {
            ladder2 = ladder;
            if (ladder2.isEmpty() == false) {
                lad = ladder2.back();
            }

                for (int q = 97; q < 123; ++q) {
                    ladder2 = ladder;
                    if (lad[i] != q) {
                        lad[i] = q;
                        if (english.contains(lad) && set.contains(lad) == false) {
                            set.add(lad);
                            ladder2.add(lad);
                            check.enqueue(ladder2);
                            ladder2.clear();
                        }
                    }
                }
        }

    }

}

static const string kEnglishLanguageDatafile = "dictionary.txt";
static void playWordLadder() {
    Lexicon english(kEnglishLanguageDatafile);
    while (true) {
        string start = getWord(english, "Please enter the source word [return to quit]: ");
        if (start.empty()) break;
        string end = getWord(english, "Please enter the destination word [return to quit]: ");
        if (start.size() != end.size()) {
            cout << "The two endpoints must contain the same number of characters, or else no word ladder can exist." << endl;
        }
        if (end.empty()) break;
        generateLadder(english, start, end);
    }
}

int main() {
    cout << "Welcome to the CS106 word ladder application!" << endl << endl;
    playWordLadder();
    cout << "Thanks for playing!" << endl;
    return 0;
}

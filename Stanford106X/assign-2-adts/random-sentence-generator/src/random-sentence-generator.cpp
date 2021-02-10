/**
 * File: random-sentence-generator.cpp
 * -----------------------------------
 * Presents a short program capable of reading in
 * context-free grammar files and generating arbitrary
 * sentences from them.
 */

#include <iostream>
#include <fstream>
using namespace std;

#include "console.h"
#include "simpio.h"   // for getLine
#include "strlib.h"   // for toLowerCase, trim

#include "map.h"
#include "random.h"
#include "queue.h"
#include <cctype>

static const string kGrammarsDirectory = "grammars/";
static const string kGrammarFileExtension = ".g";
static string getNormalizedFilename(string filename) {
    string normalizedFileName = kGrammarsDirectory + filename;
    if (!endsWith(normalizedFileName, kGrammarFileExtension))
        normalizedFileName += kGrammarFileExtension;
    return normalizedFileName;
}

static bool isValidGrammarFilename(string filename) {
    string normalizedFileName = getNormalizedFilename(filename);
    ifstream infile(normalizedFileName.c_str());
    return !infile.fail();
}

static string getFileName() {
    while (true) {
        string filename = trim(getLine("Name of grammar file? [<return> to quit]: "));
        if (filename.empty() || isValidGrammarFilename(filename)) return filename;
        cout << "Failed to open the grammar file named \"" << filename << "\". Please try again...." << endl;
    }
}

void record(string line, Map<Vector<char>, Vector<string>>& nonterminal, string filename);

int main() {
    while (true) {
        string filename = getFileName();
        if (filename.empty()) break;
        //cout << "Here's where you read in the \"" << filename << "\" grammar "
        //     << "and generate three random sentences." << endl;
        int counttt = 0;

        do {

        string line;
        Map<Vector<char>, Vector<string>> nonterminal;

        // using map to sort expansions by nonterminal
        record(line, nonterminal, filename);

        // key
                string s = "<start>";
                Vector<char> main;
                for (int i = 0; i < s.length(); ++i) {
                    main.add(s[i]);
                }

                cout << "key main: ";
                for (int i = 0; i < main.size(); ++i) {
                    cout << main[i];
                }
                cout << endl;


                // result
                Vector<char> star;

                int random = randomInteger(0, nonterminal[main].size()-1);
                string start = nonterminal[main][random];

                cout << "start: " << start << endl;

                for (int i = 0; i < start.size(); i++) {
                    star.add(start[i]);
                }

                cout << "star: ";
                for (int i = 0; i < star.size(); i++) {
                    cout << star[i];
                }
                cout << endl;


                int g = 0;
                int a = 0;
                int b = 0;

                do {
                    if (g == 1) {
                        main.clear();

                        for (int i = 0; i < b - (a - 1); ++i) {
                            main.add(star[i + a]);
                        }

                        cout << "main2: ";
                        for (int i = 0; i < main.size(); ++i) {
                            cout << main[i];
                        }
                        cout << endl;

                        random = randomInteger(0, nonterminal[main].size()-1);
                        start = nonterminal[main][random];

                        cout << "start2: " << start << endl;

                        for (int i = 0; i < b - (a - 1); i++) {
                            star.remove(a);
                        }

                        cout << "star2 remove: ";
                        for (int i = 0; i < star.size(); i++) {
                            cout << star[i];
                        }
                        cout << endl;

                        for (int i = 0; i < start.size(); i++) {
                            //star.add(start[i]);
                            star.insert(a + i, start[i]);
                        }

                        cout << "star3 insert: ";
                        for (int i = 0; i < star.size(); i++) {
                            cout << star[i];
                        }
                        cout << endl;

                        //break;
                    }
        //
                    a = 10000;
                    b = 10000;
                    g = 0;

                    for (int i = 0; i < star.size(); ++i) {

                        if (star[i] == '<') {
                            a = i;
                        }

                        if (star[i] == '>') {
                            b = i;
                        }

                        if (a != 10000 && b != 10000) {
                            g = 1;
                            break;
                        }
                    }

                    cout << "a: " << a << " " << "b: " << b << endl;



                } while (g == 1);


                ++counttt;
                cout << endl << endl << "resultresult: " << endl;
                cout << counttt << ".) ";
                for (int i = 0; i < star.size(); ++i) {
                    cout << star[i];
                }
                cout << endl << endl;



        } while (counttt < 3);

    }

    cout << "Thanks for playing!" << endl;
    return 0;
}

// using map to sort expansions by nonterminal
void record(string line, Map<Vector<char>, Vector<string>>& nonterminal, string filename) {
    // read file
    ifstream infile;
    string filename1 = "grammars/";
    filename1 += filename;
    if (filename.substr(filename.length()-2, 2) != ".g") {
        filename = ".g";
        filename1 += filename;
    }
    infile.open(filename1.c_str());

    while (true) {
        getline(infile, line);
        if (line == "") {
            if (infile.eof()) {
                return;
            }
        }

        Vector<char> key;
        if (line[0] == '<' && line[line.length() - 1] == '>') {
            for (int i = 0; i < line.length(); ++i) {
                key.add(line[i]);
            }
            nonterminal[key];

        }


        getline(infile, line);
        int number = stringToInteger(line);


        Vector<string> value;
        for (int i = 0; i < number; ++i) {
            getline(infile, line);
            value.add(line);
        }
        nonterminal[key] = value;


        getline(infile, line);
    }
}



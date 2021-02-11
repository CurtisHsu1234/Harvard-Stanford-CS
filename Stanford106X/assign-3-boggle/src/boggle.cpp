/**
 * File: boggle.cpp
 * ----------------
 * Implements the game of Boggle.
 */

#include <cctype>
#include <iostream>
#include <ctype.h>
#include "console.h"
#include "gboggle.h"
#include "simpio.h"
#include "strlib.h"
#include "vector.h"
#include "random.h"
#include "grid.h"
#include "map.h"
#include "set.h"
#include "lexicon.h"
#include "string.h"
#include "gwindow.h"
using namespace std;

// load the dictionary
Lexicon lex("dictionary.txt");

static const string kStandardCubes[16] = {
   "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
   "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
   "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
   "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};

static const string kBigBoggleCubes[25] = {
   "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
   "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
   "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
   "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
   "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};

static const int kMinLength = 4;
static const double kDelayBetweenHighlights = 200;
//static const double kDelayAfterAllHighlights = 500;

/**
 * Function: welcome
 * Usage: welcome();
 * -----------------
 * Print out a cheery welcome message.
 */
static void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl;
    cout << endl;
}

/**
 * Function: giveInstructions
 * Usage: giveInstructions();
 * --------------------------
 * Print out the instructions for the user.
 */
static void giveInstructions() {
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl;
    cout << endl;
    cout << "Hit return when you're ready...";
    getLine(); // ignore return value
}

/**
 * Function: getPreferredBoardSize
 * -------------------------------
 * Repeatedly prompts the user until he or she responds with one
 * of the two supported Boggle board dimensions.
 */

static int getPreferredBoardSize() {
    cout << "You can choose standard Boggle (4x4 grid) or Big Boggle (5x5 grid)." << endl;
    return getIntegerBetween("Which dimension would you prefer: 4 or 5?", 4, 5);
}


void highlight(string high, Grid<char> gri4, Vector<string>& record, string po, int row10, int col10, int k, Grid<string>& check);
void highlight5(string high, Grid<char> gri5, Vector<string>& record, string po, int row10, int col10, int k, Grid<string>& check55);

// main function
bool recursion4(string str, Grid<char> gri4, Set<string>& se, Grid<string>& check, int k, int row, int col, Set<string>not_pre, int& counting) {
    counting += 1;

    // if word is in the dictionary, and its length is greater than or equal to 4.
    if (lex.contains(str) && str.length() >= kMinLength && !se.contains(str)) {
        se.add(str);
        //cout << str << endl;
    }

    if (k == 1) {

                for (int a = -1; a < 2; a++) {
                    for (int b = -1; b < 2; b++) {
                        int row1 = row;
                        int col1 = col;

                        int g = 0;
                        if (a == 0 && b == 0) {
                            g = 1;
                        }

                        if (gri4.inBounds(row1+a, col1+b) && check[row1+a][col1+b] == "no" && g == 0) {
                            row1 += a;
                            col1 += b;

                            if (!not_pre.contains(str + gri4[row1][col1])) {
                                if (!lex.containsPrefix(str + gri4[row1][col1])) {
                                    not_pre.add(str + gri4[row1][col1]);
                                }   else {

                                    check[row1][col1] = "yes";

                                    recursion4(str + gri4[row1][col1], gri4, se, check, k, row1, col1, not_pre, counting);
                                }
                            }
                        }

                    }
                }
                check[row][col] = "no";

    }

    if (k == 0) {

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {

                str = gri4[i][j];
                check[i][j] = "yes";

                for (int a = -1; a < 2; a++) {
                    for (int b = -1; b < 2; b++) {

                        int row1 = row;
                        int col1 = col;

                        int g = 0;
                        if (a == 0 && b == 0) {
                            g = 1;
                        }

                        if (gri4.inBounds(i+a, j+b) && g == 0) {
                            row1 = i + a;
                            col1 = j + b;                                                        
                            k = 1;

                            if (!not_pre.contains(str + gri4[row1][col1])) {

                                if (!lex.containsPrefix(str + gri4[row1][col1])) {
                                    not_pre.add(str + gri4[row1][col1]);
                                }   else {
                                    check[row1][col1] = "yes";

                                    recursion4(str + gri4[row1][col1], gri4, se, check, k, row1, col1, not_pre, counting);
                                }

                            }

                        }

                    }
                }

                check[i][j] = "no";

            }
        }

    }



    return true;
}

bool recursion5(string str, Grid<char> gri5, Set<string>& se, Grid<string>& check5, int k, int row, int col, Set<string>not_pre, int& counting) {
    counting += 1;


    if (lex.contains(str) && str.length() >= kMinLength && !se.contains(str)) {
        se.add(str);
        //cout << str << endl;
    }

    if (k == 1) {

                for (int a = -1; a < 2; a++) {
                    for (int b = -1; b < 2; b++) {
                        int row1 = row;
                        int col1 = col;

                        int g = 0;
                        if (a == 0 && b == 0) {
                            g = 1;
                        }

                        if (gri5.inBounds(row1+a, col1+b) && check5[row1+a][col1+b] == "no" && g == 0) {
                            row1 += a;
                            col1 += b;

                            if (!not_pre.contains(str + gri5[row1][col1])) {
                                if (!lex.containsPrefix(str + gri5[row1][col1])) {
                                    not_pre.add(str + gri5[row1][col1]);
                                }   else {


                                    check5[row1][col1] = "yes";


                                    recursion5(str + gri5[row1][col1], gri5, se, check5, k, row1, col1, not_pre, counting);
                                }
                            }
                        }

                    }
                }
                check5[row][col] = "no";

    }

    if (k == 0) {

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {

                str = gri5[i][j];
                check5[i][j] = "yes";

                for (int a = -1; a < 2; a++) {
                    for (int b = -1; b < 2; b++) {

                        int row1 = row;
                        int col1 = col;

                        int g = 0;
                        if (a == 0 && b == 0) {
                            g = 1;
                        }

                        if (gri5.inBounds(i+a, j+b) && g == 0) {
                            row1 = i + a;
                            col1 = j + b;
                            k = 1;

                            if (!not_pre.contains(str + gri5[row1][col1])) {

                                if (!lex.containsPrefix(str + gri5[row1][col1])) {
                                    not_pre.add(str + gri5[row1][col1]);
                                }   else {
                                    check5[row1][col1] = "yes";


                                    recursion5(str + gri5[row1][col1], gri5, se, check5, k, row1, col1, not_pre, counting);
                                }

                            }

                        }

                    }
                }

                check5[i][j] = "no";



            }
        }

    }



    return true;
}



/**
 * Function: playBoggle
 * --------------------
 * Manages all details needed for the user to play one
 * or more games of Boggle.
 */
static void playBoggle() {
    int dimension = getPreferredBoardSize();
    drawBoard(dimension, dimension);
    cout << "This is where you'd play the game of Boggle" << endl;

    Vector<string> cube_four;
    Vector<string> cube_five;

    //record characters are labeled
    Grid<char> gri4(4, 4);
    //record characters are labeled
    Grid<char> gri5(5, 5);

    //all formable words
    Set<string> se;

    cout << "I'll give you a chance to set up the board to your specification, which makes it easier to confirm your boggle program is working." << endl;
    string force = getLine("Do you want to force the board configuration?");

    while (force != "yes" && force != "no") {
        cout << "Please type a word that is 'yes' or 'no'." << endl;
        force = getLine("Do you want to force the board configuration?");
    }

    string force2;
    if (force == "yes") {
        //force the board configuration

        if (dimension == 4) {
            cout << "Enter a 16-character string to identify which letters you want on the cubes." << endl;
            cout << "The first 4 characters form the top row, the next 4 characters form the second row, and so forth." << endl;
            force2 = getLine("Enter a string:");

            // capitalize all letters
            for (int i = 0; i < force2.length(); ++i) {
                force2[i] = toupper(force2[i]);
            }

            while (force2.length() != 16) {
                cout << "Enter a string that's precisely 16 characters long." << endl;
                force2 = getLine("Try again:");
            }
        }
        else {
            cout << "Enter a 25-character string to identify which letters you want on the cubes." << endl;
            cout << "The first 5 characters form the top row, the next 5 characters form the second row, and so forth." << endl;
            force2 = getLine("Enter a string:");

            // capitalize all letters
            for (int i = 0; i < force2.length(); ++i) {
                force2[i] = toupper(force2[i]);
            }

            while (force2.length() != 25) {
                cout << "Enter a string that's precisely 25 characters long." << endl;
                force2 = getLine("Try again:");
            }
        }

        if (dimension == 4) {
            int c = 0;
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) {
                    labelCube(i, j, force2[c]);
                    gri4[i][j] = force2[c];
                    ++c;
                }
            }
        }
        else {
            int c = 0;
            for (int i = 0; i < 5; ++i) {
                for (int j = 0; j < 5; ++j) {
                    labelCube(i, j, force2[c]);
                    gri5[i][j] = force2[c];
                    ++c;
                }
            }
        }

    } else {
        for (int i = 0; i < 16; ++i) {
            cube_four.add(kStandardCubes[i]);
        }

        for (int i = 0; i < 25; ++i) {
            cube_five.add(kBigBoggleCubes[i]);
        }

        if (dimension == 4) {
            //swap
            for (int i = 0; i < cube_four.size(); ++i) {
                int r = randomInteger(i, cube_four.size() - 1);
                string a = cube_four[i];
                cube_four[i] = cube_four[r];
                cube_four[r] = a;
            }
            int c = 0;
            //random
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) {
                    int r = randomInteger(0, 5);
                    labelCube(i, j, cube_four[c][r]);
                    gri4[i][j] = cube_four[c][r];
                    //cout << "r: " << r << "  ";
                    //cout << cube_four[c] << endl;
                    ++c;
                }
            }
        } else {
            //swap
            for (int i = 0; i < cube_five.size(); ++i) {
                int r = randomInteger(i, cube_five.size() - 1);
                string a = cube_five[i];
                cube_five[i] = cube_five[r];
                cube_five[r] = a;
            }
            int c = 0;
            //random
            for (int i = 0; i < 5; ++i) {
                for (int j = 0; j < 5; ++j) {
                    int r = randomInteger(0, 5);
                    labelCube(i, j, cube_five[c][r]);
                    gri5[i][j] = cube_five[c][r];
                    ++c;
                }
            }
        }
    }
    // each cube can't be used second time. "no" means the cube hasn't been used.
    Grid<string> check(4, 4);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            check[i][j] = "no";
        }
    }

    // each cube can't be used second time. "no" means the cube hasn't been used.
    Grid<string> check5(5, 5);
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            check5[i][j] = "no";
        }
    }

    // implement the main function
    if (dimension == 4) {
        string str;

        // not prefix
        Set<string> not_pre;

        int counting = 0;


        //getLine("Hi?");

        int k = 0;
        int row = 0;
        int col = 0;
        recursion4(str, gri4, se, check, k, row, col, not_pre, counting);

        int nu = 0;

        //
        for(string answer : se) {

            cout << answer << " ";

            if (nu % 4 == 3) {
                cout << endl;
            }
            ++nu;
        }
        cout << endl;

        cout << "total time: " << counting << endl;
    } else if (dimension == 5) {
        string str;

        Set<string> not_pre;

        int counting = 0;


        //getLine("Hi?");

        int k = 0;
        int row = 0;
        int col = 0;
        recursion5(str, gri5, se, check5, k, row, col, not_pre, counting);

        int nu = 0;
        for(string answer : se) {

            cout << answer << " ";

            if (nu % 4 == 3) {
                cout << endl;
            }
            ++nu;
        }
        cout << endl;

        cout << "total time: " << counting << endl;
    }

    /*
    if (dimension == 4) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                cout << gri4[i][j] << " ";
            }
            cout << endl;
        }
    } else {
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                cout << gri5[i][j] << " ";
            }
            cout << endl;
        }
    }
    */



    string pla;
    int abc = 0;
    int cde = 0;
    int zzz = 0;

    // strings have already been entered by human
    Set<string> player_list;

    //The human’s turn
    Player me = HUMAN;

    cout << "This is set1 size: " << se.size() << endl;

    do {
        abc = 0;
        cde = 0;
        zzz = 0;

        pla = getLine("Enter a word:");

        // capitalize all letters
        for (int i = 0; i < pla.length(); ++i) {
            pla[i] = toupper(pla[i]);
        }

        //The player enters a blank line when done finding words, which signals the end of the human’s turn.
        if (pla.empty()) {
            break;
        }

        if (player_list.contains(pla)) {
            cout << "You've already guessed that word." << endl;
            zzz = 1;
        }

        if (lex.contains(pla)) {
            if (pla.length() < 4) {
                cout << "Sorry, that isn't long enough to even be considered." << endl;
            }
            cde = 1;
        }

        if (!se.contains(pla) && zzz == 0 && cde == 0) {
            cout << "Sorry, that isn't even a word." << endl;
            abc = 1;
        }

        // record coordinates
        Vector<string> record;
        string po;
        int row10 = 0;
        int col10 = 0;
        int k = 0;

        // each cube can't be used second time. "no" means the cube hasn't been used.
        Grid<string> check44(4, 4);
        // each cube can't be used second time. "no" means the cube hasn't been used.
        Grid<string> check55(5, 5);

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                check44[i][j] = "no";
            }
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                check55[i][j] = "no";
            }
        }

        // if the word that player entered is contained in the precomputed words list
        if (se.contains(pla)) {
            // if player hasn't entered before
            if (!player_list.contains(pla)) {
                // update the score and player's wordlist
                recordWordForPlayer(pla, me);
                player_list.add(pla);

                if (dimension == 4) {

                    // highlight and pause
                    highlight(pla, gri4, record, po, row10, col10, k, check44);
                    for (int i = 0; i < pla.size(); ++i) {
                        highlightCube(stringToInteger(record[i].substr(0, 1)), stringToInteger(record[i].substr(2, 1)), true);
                        pause(kDelayBetweenHighlights);
                    }


                    for (int i = pla.size()-1; i > -1; --i) {
                        highlightCube(stringToInteger(record[i].substr(0, 1)), stringToInteger(record[i].substr(2, 1)), false);
                        pause(kDelayBetweenHighlights);
                    }

                    // remaining words not founded by player
                    se.remove(pla);



                }
                else if (dimension == 5) {

                    // highlight and pause
                    highlight5(pla, gri5, record, po, row10, col10, k, check55);
                    for (int i = 0; i < pla.size(); ++i) {
                        highlightCube(stringToInteger(record[i].substr(0, 1)), stringToInteger(record[i].substr(2, 1)), true);
                        pause(200);
                    }


                    for (int i = pla.size()-1; i > -1; --i) {
                        highlightCube(stringToInteger(record[i].substr(0, 1)), stringToInteger(record[i].substr(2, 1)), false);
                        pause(200);
                    }

                    // remaining words not founded by player
                    se.remove(pla);
                }

            }
            zzz = 1;
        }


    } while (abc == 1 || cde == 1 || zzz == 1);

    cout << "This is set2 size: " << se.size() << endl;

    cout << "Shocker! The computer player prevailed!" << endl;

    //The computer’s turn
    Player player = COMPUTER;

    //The computer then searches the entire board to find the words not found by the human.
    for(string answer : se) {
        recordWordForPlayer(answer, player);
    }

}

//search coordinates for letters of the string needed to be highlight
void highlight(string high, Grid<char> gri4, Vector<string>& record, string po, int row10, int col10, int k, Grid<string>& check) {
    po = "";

    if (record.size() == high.length()) {
        return;
    }

    if (k == 1) {
        for (int a = -1; a < 2; ++a) {
            for (int b = -1; b < 2; ++b) {
                po = "";
                int r = 0;
                if (a == 0 && b == 0) {
                    r = 1;
                }

                if (r == 0) {
                    if (gri4.inBounds(row10+a, col10+b)  && check[row10+a][col10+b] == "no"){
                        if (gri4[row10+a][col10+b] == high[record.size()]) {
                            po += integerToString(row10+a);
                            po += " ";
                            po += integerToString(col10+b);
                            record.add(po);

                            check[row10+a][col10+b] = "yes";
                            highlight(high, gri4, record, po, row10+a, col10+b, k, check);

                            if (record.size() == high.length()) {
                                return;
                            }
                        }
                    }
                }

            }
        }

         check[row10][col10] = "no";

        record.remove(record.size()-1);
        return;
    }


    if (k == 0) {
        k = 1;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                po = "";
                if (gri4[i][j] == high[0]) {
                    po += integerToString(i);
                    po += " ";
                    po += integerToString(j);
                    record.add(po);
                    row10 = i;
                    col10 = j;

                    check[row10][col10] = "yes";
                    highlight(high, gri4, record, po, row10, col10, k, check);

                    if (record.size() == high.length()) {
                        return;
                    }
                }

                check[i][j] = "no";
            }
        }
    }

    return;

}

//search coordinates for letters of the string needed to be highlight
void highlight5(string high, Grid<char> gri5, Vector<string>& record, string po, int row10, int col10, int k, Grid<string>& check55) {
    po = "";

    if (record.size() == high.length()) {
        return;
    }

    if (k == 1) {
        for (int a = -1; a < 2; ++a) {
            for (int b = -1; b < 2; ++b) {
                po = "";
                int r = 0;
                if (a == 0 && b == 0) {
                    r = 1;
                }

                if (r == 0) {
                    if (gri5.inBounds(row10+a, col10+b)) {
                        if (check55[row10+a][col10+b] == "no") {
                        if (gri5[row10+a][col10+b] == high[record.size()]) {
                            po += integerToString(row10+a);
                            po += " ";
                            po += integerToString(col10+b);
                            record.add(po);

                            check55[row10+a][col10+b] = "yes";
                            highlight5(high, gri5, record, po, row10+a, col10+b, k, check55);

                            if (record.size() == high.length()) {
                                return;
                            }
                        }
                        }
                    }
                }

            }
        }
        check55[row10][col10] = "no";
        record.remove(record.size()-1);
        return;
    }


    if (k == 0) {
        k = 1;
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                po = "";
                if (gri5[i][j] == high[0]) {
                    po += integerToString(i);
                    po += " ";
                    po += integerToString(j);
                    record.add(po);
                    row10 = i;
                    col10 = j;
                    check55[row10][col10] = "yes";

                    highlight5(high, gri5, record, po, row10, col10, k, check55);

                    if (record.size() == high.length()) {
                        return;
                    }
                }

                check55[i][j] = "no";
            }
        }
    }

    return;

}


/**
 * Function: main
 * --------------
 * Serves as the entry point to the entire program.
 */
int main() {
    GWindow gw(kBoggleWindowWidth, kBoggleWindowHeight);
    initGBoggle(gw);
    welcome();
    if (getYesOrNo("Do you need instructions?")) giveInstructions();
    do {
        playBoggle();
    } while (getYesOrNo("Would you like to play again?"));
    cout << "Thank you for playing!" << endl;
    shutdownGBoggle();
    return 0;
}

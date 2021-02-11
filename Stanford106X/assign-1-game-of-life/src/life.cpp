/**
 * File: life.cpp
 * --------------
 * Implements the Game of Life.
 */

#include <iostream>  // for cout
using namespace std;

#include "console.h" // required of all files that contain the main function
#include "simpio.h"  // for getLine
#include "gevents.h" // for mouse event detection
#include "strlib.h"

#include "life-constants.h"  // for kMaxAge
#include "life-graphics.h"   // for class LifeDisplay

#include <fstream>
#include <string>
#include <gtimer.h>


static void count (int row, int col, Grid<int>& grid, int& num);
static void rule(int num, int row, int col, Grid<int>& grid);
static void sleepy(string& rate, int& int_rate);
static void rate_decision(int int_rate, int& ms, string& quit);


/**
 * Function: welcome
 * -----------------
 * Introduces the user to the Game of Life and its rules.
 */
static void welcome() {
    cout << "Welcome to the game of Life, a simulation of the lifecycle of a bacteria colony." << endl;
    cout << "Cells live and die by the following rules:" << endl << endl;
    cout << "\tA cell with 1 or fewer neighbors dies of loneliness" << endl;
    cout << "\tLocations with 2 neighbors remain stable" << endl;
    cout << "\tLocations with 3 neighbors will spontaneously create life" << endl;
    cout << "\tLocations with 4 or more neighbors die of overcrowding" << endl << endl;
    cout << "In the animation, new cells are dark and fade to gray as they age." << endl << endl;
    getLine("Hit [enter] to continue....   ");
}


/**
 * Function: main
 * --------------
 * Provides the entry point of the entire program.
 */
int main() {

    // record whether to run the program again
    int lio = 0;

    // open the window and set a title
    LifeDisplay display;
    display.setTitle("Harvard2025 CS");
    welcome();

    do {
    lio = 0;

    cout << "You can start your colony with random cells or read from a prepared file." << endl;
    string file_name = getLine("Enter name of colony file (or RETURN to seed randomly):");


    ifstream read_file;
    read_file.open(file_name.c_str());

    // request a open file name
    if (!file_name.empty()) {
        while (read_file.fail()) {
            cout << "Unable to open the file named " << '"' << file_name << '"' << ".  Please select another file." << endl;
            file_name = getLine("Enter name of colony file (or RETURN to seed randomly):");
            read_file.open(file_name.c_str());
            if (file_name.empty()) {
                break;
            }
        }
    }


    // implement a existing pattern saved in a file
    if (!read_file.fail()) {


        int hei = 0;
        int wid = 0;


        string final;
        string line;

     // copy the pattern from existing file to program display window

        // record height and width of this pattern from the file
        for (int i = 0; hei == 0 || wid == 0; i++) {

            getline(read_file, line);

            unsigned long num = 0;
            for (unsigned long i = 0; i < line.length(); i++) {
                if (isdigit(line[i])) {
                num += 1;
                }
            }

            if (num == line.length() && hei == 0) {
                hei = stringToInteger(line);
            }
            else if (num == line.length()) {
                wid = stringToInteger(line);
            }
        }


        string apple;
        for (int i = 0; i < hei; i++) {

            getline(read_file, line);

            apple = line;
            final = final + apple;

        }

       // display the pattern, which you want to start with, on the window
        display.setDimensions(hei,wid);
        Grid<int> grid(hei, wid);
        Grid<int> grid2(hei, wid);
        for (int row = 0; row < grid.numRows(); row++) {
            for (int col = 0; col < grid.numCols(); col++) {
                grid[row][col] = 0;
                grid2[row][col] = 0;
                display.drawCellAt(row, col, 0);
            }
        }      

        for (int row = 0; row < grid.numRows(); row++) {
            for (int col = 0; col < grid.numCols(); col++) {
                if (final[row*grid.numCols() + col] == 'X') {
                    grid[row][col] = 1;
                    grid2[row][col] = 1;
                    display.drawCellAt(row, col, 1);
                }
            }
        }
        display.repaint();


        string rate;
        int int_rate;
        sleepy(rate, int_rate);


      // running the main function

        getLine("Start now?");

        int ms = 500;
        string quit;

        if (int_rate != 4) {
            rate_decision(int_rate, ms, quit);
        }

        GTimer timer(ms);
        timer.start();

        int number = 0;
        while (number != hei*wid) {

            GEvent event = waitForEvent();
            if (event.getEventClass() == TIMER_EVENT) {
                 number = 0;
                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         int num = 0;
                         count (row, col, grid, num);
                         rule(num, row, col, grid2);
                     }
                 }

                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         int age = grid2[row][col];
                         grid[row][col] = age;
                         display.drawCellAt(row, col, age);
                     }
                 }

                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         if(grid[row][col] == 0 || grid[row][col] >= kMaxAge) {
                             number += 1;
                         }
                     }

                 }

                 if (int_rate == 4) {
                    rate_decision(int_rate, ms, quit);
                    if (quit == "quit") {
                        break;
                    }
                 }

                 display.repaint();

            } else if (event.getEventType() == MOUSE_PRESSED && int_rate != 4) {
                 break;
            }
        }
        timer.stop();


        //ask user whether to run the program again or just terminate

        string ask;
        int ioi = 0;

        do {
            if (ioi == 1) {
                cout << "Please enter Yes or No." << endl;
            }

            ask = getLine("Would you like to run another? ");
            ioi = 1;

        } while (ask != "Yes" && ask != "No");

        if(ask == "Yes") {
            lio = 1;
        }
        else if (ask == "No") {
            lio = 0;
        }

        // close file
        read_file.close();
    }
    else if (file_name.empty()) {

  // implement a random pattern

    // generate a random pattern
        int hei = rand() % 21 + 40;
        int wid = rand() % 21 + 40;
        Grid<int> grid(hei, wid);
        Grid<int> grid2(hei, wid);
        for (int row = 0; row < grid.numRows(); row++) {
            for (int col = 0; col < grid.numCols(); col++) {
                grid[row][col] = 0;
                grid2[row][col] = 0;
            }
        }

        display.setDimensions(hei,wid);

        for (int row = 0; row < grid.numRows(); row++) {
            for (int col = 0; col < grid.numCols(); col++) {
                int ran = rand() % 2;
                if (ran == 0) {
                    display.drawCellAt(row, col, 0);
                }
                else
                {
                    int age = (rand() % kMaxAge) + 1;
                    display.drawCellAt(row, col, age);
                    grid[row][col] = age;
                    grid2[row][col] = age;
                }
            }
        }
        display.repaint();

        /*
        int time = hei * wid;
        for (int i = 0; i < time; i++) {
            //int hei2 = rand() % hei;
            //int wid2 = rand() % wid;
            int age = (rand() % kMaxAge) + 1;
            display.drawCellAt(hei2, wid2, age);
            grid[hei2][wid2] = age;
            grid2[hei2][wid2] = age;
        }
        */

    // running the main function
        string rate;
        int int_rate;
        string quit;
        sleepy(rate, int_rate);
        getLine("Start now?");
        int ms = 500;
        if (int_rate != 4) {
            rate_decision(int_rate, ms, quit);
        }
        GTimer timer(ms);
        timer.start();

        int number = 0;
        while (number != hei*wid) {
            GEvent event = waitForEvent();
            if (event.getEventClass() == TIMER_EVENT) {
                 number = 0;
                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         int num = 0;
                         count (row, col, grid, num);
                         rule(num, row, col, grid2);
                     }
                 }

                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         int age = grid2[row][col];
                         grid[row][col] = age;
                         display.drawCellAt(row, col, age);
                     }
                 }

                 for (int row = 0; row < grid.numRows(); row++) {
                     for (int col = 0; col < grid.numCols(); col++) {
                         if(grid[row][col] == 0 || grid[row][col] >= kMaxAge) {
                             number += 1;
                         }
                     }

                 }

                 if (int_rate == 4) {
                    rate_decision(int_rate, ms, quit);
                    if (quit == "quit") {
                        break;
                    }
                 }

                 display.repaint();

            } else if (event.getEventType() == MOUSE_PRESSED && int_rate != 4) {
                 break;
            }
        }
        timer.stop();


     // ask user whether to run the program again or just terminate
        string ask;
        int ioi = 0;

        do {
            if (ioi == 1) {
                cout << "Please enter Yes or No." << endl;
            }

            ask = getLine("Would you like to run another? ");
            ioi = 1;

        } while (ask != "Yes" && ask != "No");

        if(ask == "Yes") {
            lio = 1;
        }
        else if (ask == "No") {
            lio = 0;
        }

    }

  } while(lio == 1);

    return 0;
}


// counting numbers of neighbors of cells
static void count (int row, int col, Grid<int>& grid, int& num) {
    for (int drow = -1; drow <= 1; drow++) {
        for (int dcol = -1; dcol <=1; dcol++) {
            int row2 = row;
            int col2 = col;

            int g = 0;
            if (drow == 0 && dcol ==0) {
                g = 1;
            }

            row2 += drow;
            col2 += dcol;
            if (grid.inBounds(row2, col2) && g == 0) {
                if (grid[row2][col2]>0) {
                    num +=1;
                }
            }
        }
    }
}

// the rules of the Game of Life
static void rule(int num, int row, int col, Grid<int>& grid) {
    if (num == 0 || num ==1) {
        grid[row][col] = 0;
    }
    else if (num == 2) {
        if (grid[row][col] == 0) {
            grid[row][col] = 0;
        }
        else {
            grid[row][col] +=1;
        }
    }
    else if (num == 3) {
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
        }
        else {
            grid[row][col] +=1;
        }
    }
    else
    {
        grid[row][col] = 0;
    }

}

// decide the time interval between each successively dynamic pattern
static void sleepy(string& rate, int& int_rate) {
    cout << "You choose how fast to run the simulation." << endl;
    cout << "\t1 = As fast as this chip can go!" << endl;
    cout << "\t2 = Not too fast, this is a school zone." << endl;
    cout << "\t3 = Nice and slow so I can watch everything that happens." << endl;
    cout << "\t4 = Require enter key be pressed before advancing to next generation." << endl;

    int check = 0;
    int checkk = 0;

    do {
        check = 0;
        if (checkk == 0) {
            rate = getLine("Your Choice: ");
        }
        else if (checkk == 1) {
            rate = getLine("Enter an integer:");
        }
        else if (checkk == 2) {
            rate = getLine("Please enter a number between 1 and 4!\nYour Choice: ");
        }

        checkk = 0;

        while (rate.empty()) {
            rate = getLine("Illegal integer format. Try again.\nEnter an integer:");
        }

        for (unsigned long i = 0; i < rate.length(); i++) {
            if (isdigit(rate[i]) == false) {
                cout << "Illegal integer format. Try again." << endl;

                check = 1;
                checkk = 1;

                break;
            }
        }

        if (check == 0) {
            int_rate = stringToInteger(rate);
        }

        if (check == 0) {
            if (int_rate > 0 && int_rate <=4) {
                break;
            } else {
                check = 1;
                checkk = 2;
            }
        }

    } while (check == 1);
}

// implement the time interval between each successively dynamic pattern
static void rate_decision(int int_rate, int& ms, string& quit) {
    if (int_rate == 1) {
        ms = 40;
    }
    else if (int_rate == 2) {
        ms = 500;
    }
    else if (int_rate == 3) {
        ms = 1000;
    }
    else if (int_rate == 4) {
         quit = getLine("Please return to advance [or type out 'quit' to end]:");
    }

}


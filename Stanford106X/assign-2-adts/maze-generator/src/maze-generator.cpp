/**
 * File: maze-generator.cpp
 * ------------------------
 * Presents an adaptation of Kruskal's algorithm to generate mazes.
 */

#include <iostream>
using namespace std;

#include "console.h"
#include "simpio.h"

#include "set.h"
#include "maze-graphics.h"
#include "maze-types.h"
#include "gwindow.h"
#include "cstdlib"
#include <algorithm>

void test(Vector<Set<cell>>& totchamber, Vector<wall>& wal, int& a, int& b, int& k);


static int getMazeDimension(string prompt,
                            int minDimension = 7, int maxDimension = 50)
{
    while (true) {
        int response = getInteger(prompt);
        if (response == 0) return response;
        if (response >= minDimension && response <= maxDimension) return response;
        cout << "Please enter a number between "
             << minDimension << " and "
             << maxDimension << ", inclusive." << endl;
    }
}

int main() {

    MazeGeneratorView mazz;

    while (true) {
        int dimension = getMazeDimension("What should the dimension of your maze be [0 to exit]? ");
        if (dimension == 0) break; 

        struct cell cells[dimension * dimension];
        Set<cell> chamber[dimension * dimension];
        Vector<Set<cell>> totchamber;

        mazz.setDimension(dimension);

        int num = 0;
        for (int i = 0; i < dimension; ++i) {
            for (int k = 0; k < dimension; ++k) {
                cells[num].row = i;
                cells[num].col = k;

                chamber[num].add(cells[num]);
                totchamber.add(chamber[num]);

                ++num;
            }
        }

        struct wall walls[(dimension-1)*dimension*2];
        Vector<wall> wal;
        int num2 = 0;

        for (int p = 0; p < dimension; ++p) {
            for (int i = 0 + dimension*p, k = 1 + dimension*p; i < dimension + dimension*p - 1 && k < dimension + dimension*p; ++i, ++k) {
                walls[num2].one = cells[i];
                walls[num2].two = cells[k];
                wal.add(walls[num2]);
                ++num2;
            }
        }

        for (int p = 0; p < dimension; ++p) {
            for (int i = 0 + p, k = dimension + p; i < dimension*(dimension - 1) + p;) {
                walls[num2].one = cells[i];
                walls[num2].two = cells[k];
                wal.add(walls[num2]);
                ++num2;
                i += dimension;
                k += dimension;
            }
        }

        mazz.addAllWalls(wal);
        mazz.repaint();



        int wall_number = (dimension-1)*dimension*2;
        random_shuffle(wal.begin(), wal.end());

        for (int k = 0; k < wall_number; ++k) {

            int a = 1000000;
            int b = 1000000;

            test(totchamber, wal, a, b, k);

            if (a != b) {

                mazz.removeWall(wal[k]);
                totchamber[a] += totchamber[b];
                totchamber.remove(b);
                //totchamber[b].clear();

                mazz.repaint();

            }
        }

    }

    return 0;
}

void test(Vector<Set<cell>>& totchamber, Vector<wall>& wal, int& a, int& b, int& k) {
    for (int i = 0; i < totchamber.size(); ++i) {

        if (totchamber[i].contains(wal[k].one)) {
            a = i;
        }

        if (totchamber[i].contains(wal[k].two)) {
            b = i;
        }

    }

}

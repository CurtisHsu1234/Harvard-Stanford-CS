#include "pqueue-vector.h"
using namespace std;
#include "set.h"

VectorPQueue::VectorPQueue() {}
VectorPQueue::~VectorPQueue() {}

string fun(Vector<string>& container){
    static string peek_result;
    int index = 0;

        // compare strings
        for (int j = 0; j < container.size(); ++j) {
            if (j == 0) {
                peek_result = container[j];
            }

            int a = 0;

            if (j != 0) {
                if (container[j].length() < peek_result.length()) {
                    a = container[j].length();
                } else if (container[j].length() > peek_result.length()) {
                    a = peek_result.length();
                } else {
                    a = container[j].length();
                }

                for (int k = 0; k < a; ++k) {
                    if ((int)container[j][k] < (int)peek_result[k]) {
                        peek_result = container[j];
                        index = j;

                        break;
                    }
                    else if ((int)container[j][k] > (int)peek_result[k]) {

                        break;
                    }

                    if (k == a-1) {
                            if (container[j].length() < peek_result.length()) {
                                peek_result = container[j];
                                index = j;
                            }
                    }
                }
            }
        }

        container.remove(index);

        return peek_result;
}

const string& VectorPQueue::peek() const {
    static string peek_result;
    int index = 0;

        for (int j = 0; j < container.size(); ++j) {
            if (j == 0) {
                peek_result = container[j];
            }

            string tmp = container[j];

            int a = 0;

            if (j != 0) {
                if (container[j].length() < peek_result.length()) {
                    a = container[j].length();
                } else if (container[j].length() > peek_result.length()) {
                    a = peek_result.length();
                } else {
                    a = container[j].length();
                }

                for (int k = 0; k < a; ++k) {
                    if ((int)container[j][k] < (int)peek_result[k]) {
                        peek_result = container[j];
                        index = j;

                        break;
                    }
                    else if ((int)container[j][k] > (int)peek_result[k]) {

                        break;
                    }

                    if (k == a-1) {
                            if (container[j].length() < peek_result.length()) {
                                peek_result = container[j];
                                index = j;
                            }
                    }
                }
            }
        }

        return peek_result;
}

string VectorPQueue::extractMin() {
    string peek_result;
    peek_result = fun(container);

    logSize --;

    return peek_result;
}

void VectorPQueue::enqueue(const string& elem) {

    container.add(elem);
    logSize ++;

    return;
}

VectorPQueue *VectorPQueue::merge(VectorPQueue * one, VectorPQueue * two) {

    VectorPQueue* result = new VectorPQueue;
    result -> container = one -> container + two -> container;
    result -> logSize = result -> container.size();

    return result;
}

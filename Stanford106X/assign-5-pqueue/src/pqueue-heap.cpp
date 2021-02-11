#include "pqueue-heap.h"
#include "math.h"
using namespace std;

HeapPQueue::HeapPQueue() {}
HeapPQueue::~HeapPQueue() {}

const string& HeapPQueue::peek() const {
    static string smallest_string = container[0];

    return smallest_string;
}

string HeapPQueue::extractMin() {
    logSize--;
    string removed_string = container[0];

    container[0] = container[container.size()-1];
    container.remove(container.size()-1);
    int a = 1;
    while(true) {
        int b = 0;

        if (2*a-1 > container.size()-1 && 2*a > container.size()-1) {
            break;
        } else if (2*a-1 > container.size()-1 || 2*a > container.size()-1) {
            if (2*a-1 > container.size()-1) {
                b = 2*a + 1;
            } else {
                b = 2*a;
            }
        } else {
            if (container[2*a-1] > container[2*a+1-1]) {
                b = 2*a+1;
            } else {
                b = 2*a;
            }
        }

        if (b-1 > container.size()-1) {
            break;
        }

        if (container[a-1] > container[b-1]) {
            string u = container[a-1];
            container[a-1] = container[b-1];
            container[b-1] = u;
        } else {
            break;
        }
        a = b;
    }

    return removed_string;
}

void HeapPQueue::enqueue(const string& elem) {

    container.add(elem);
    logSize++;
    if (container.size() > 1) {
        int a = container.size();
        while (a != 1) {
            if (container[a-1] < container[a/2-1]) {
                string u = container[a-1];
                container[a-1] = container[a/2-1];
                container[a/2-1] = u;
            }
            else {
                break;
            }

            a /= 2;
        }
    }
}

HeapPQueue *HeapPQueue::merge(HeapPQueue * one, HeapPQueue * two) {
    Vector<string> three;
    three = one->container + two->container;

    int last = three.size();
    int n = 0;
    while (pow(2,n) <= last) {
        ++n;
    }
    --n;

    int a = 0;
    do {
    a = 0;
    for (int i = n; i > 0; i--) {
        //a = 0;
        if (i == n) {
            for (int k = last; k >= pow(2, n); --k) {
                if (three[k-1] < three[k/2-1]) {
                    string u = three[k-1];
                    three[k-1] = three[k/2-1];
                    three[k/2-1] = u;
                    ++a;
                }
            }
        } else {
            for (int k = pow(2, i+1)-1; k >= pow(2, i); --k) {
                if (three[k-1] < three[k/2-1]) {
                    string u = three[k-1];
                    three[k-1] = three[k/2-1];
                    three[k/2-1] = u;
                    ++a;
                }
            }
        }
    }

    } while (a != 0);

    HeapPQueue* result = new HeapPQueue;
    result -> container = three;

    result -> logSize = three.size();

    return result;
}

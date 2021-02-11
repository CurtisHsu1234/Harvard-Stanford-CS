#include "pqueue-linked-list.h"
using namespace std;

LinkedListPQueue::LinkedListPQueue() {}
LinkedListPQueue::~LinkedListPQueue() {}

const string& LinkedListPQueue::peek() const {

    return start -> name;
}

string LinkedListPQueue::extractMin() {

    string min;
    if (start != nullptr) {
        min = start -> name;
        node* tmp = start;
        start = start -> next;
        delete tmp;
        logSize--;
    }


    return min;
}

void LinkedListPQueue::enqueue(const string& elem) {
    if (start == nullptr) {
        start = new node;
        start -> name = elem;
        start -> next = nullptr;

    } else {
        node* tmp = new node;
        tmp -> name = elem;
        tmp -> next = nullptr;

        tmp -> next = start;
        node* pre;

            int p = 0;
            do {
            p = 0;
            if (tmp -> next -> name < tmp -> name) {
                if (tmp -> next -> next != nullptr) {
                    pre = tmp -> next;
                    tmp -> next = tmp -> next -> next;
                    p = 1;
                } else {
                    tmp -> next -> next = tmp;
                    tmp -> next = nullptr;
                }
            } else {
                if (tmp -> next == start) {
                    start = tmp;
                } else {
                    pre -> next = tmp;
                }
            }
            } while(p == 1);


    }

    logSize++;
}

LinkedListPQueue *LinkedListPQueue::merge(LinkedListPQueue * one, LinkedListPQueue * two) {

    string g = two -> extractMin();
    while (g != "") {
        one -> enqueue(g);
        g = two -> extractMin();
    }

    one -> logSize = one -> logSize + two -> logSize;

    return one;
}


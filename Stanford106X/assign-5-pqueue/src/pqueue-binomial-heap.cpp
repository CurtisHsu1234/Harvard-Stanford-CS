#include "pqueue-binomial-heap.h"
using namespace std;
#include "math.h"
#include "vector.h"
#include "simpio.h"

BinomialHeapPQueue::BinomialHeapPQueue() {}
BinomialHeapPQueue::~BinomialHeapPQueue() {}

const string& BinomialHeapPQueue::peek() const {
    static string min;

    if (logSize == 0) {
        return  min;
    }

    int a = 0;

        for (int i = 0; i < container.size(); ++i) {
            if (container[i] != nullptr) {
                a = i;
                break;
            }
        }

        for (int i = 0; i < container.size(); ++i) {
            if (container[i] != nullptr) {
                if (container[a] -> name > container[i] -> name) {
                    a = i;
                }
            }
        }
        min = container[a] -> name;


    return min;
}

void check(node1*& tmp3, int& j){
    node1* tmp4;
    for (int i = 0; i < tmp3 -> next.size(); ++i) {
        if (tmp3 -> name > tmp3 -> next[i] -> name) {
            string nam = tmp3 -> name;
            tmp3 -> name = tmp3 -> next[i] -> name;
            tmp3 -> next[i] -> name = nam;
            ++j;
        }
    }

        for (int i = 0; i < tmp3 -> next.size(); ++i) {
            if (tmp3 -> next[i] -> next.size() != 0) {
                    tmp4 = tmp3 -> next[i];
                    check(tmp4, j);
            }
        }

    return;
}

string find_deep(node1*& tmp, node1* tmp2, string& a) {

    if (tmp -> next.size() > 0) {
        tmp2 = tmp;
        tmp = tmp -> next[tmp -> next.size()-1];
    } else {
        if (tmp2 != nullptr) {
            if (tmp2 -> next.size() != 1) {
                cout << "error!!!!!!!!" << endl;
            }
        }
        a = tmp -> name;
        delete tmp;
        tmp = nullptr;
        return a;
    }
    find_deep(tmp, tmp2, a);

    return a;
}

string BinomialHeapPQueue::extractMin() {
    string min;

    //
    if (logSize == 0) {
        return  min;
    }
    /*
    int num = 0;
    for (int i = 0; i < container.size(); ++i) {
        if (container[i] == nullptr) {
            ++num;
        }
    }

    if (num == container.size()) {
        return min;
    }
    */

    if (container.size() == 0) {
        return min;
    }

    int a = 0;

        for (int i = 0; i < container.size(); ++i) {
            if (container[i] != nullptr) {
                a = i;
                break;
            }
        }

        for (int i = 0; i < container.size(); ++i) {
            if (container[i] != nullptr) {
                if (container[a] -> name > container[i] -> name) {
                    a = i;
                }
            }
        }
        min = container[a] -> name;

    Vector<node1*> contain2;

    for (int i = 0; i < container.size(); ++i) {
        contain2.add(nullptr);
    }

    for (int i = 0; i < a; ++i) {
        contain2[i] = container[a] -> next[i];
    }

    Vector<node1*> contain233;

    container[a] = nullptr;

    BinomialHeapPQueue* one = new BinomialHeapPQueue;
    BinomialHeapPQueue* two = new BinomialHeapPQueue;
    one -> container = container;
    two -> container = contain2;
    BinomialHeapPQueue* three = merge(one, two);

    container = three -> container;

    logSize--;

    if (min == "") {
        logSize = 0;
    }

    return min;
}




void recursion(node1* tmp2, int size, Vector<node1*>& container) {
    node1* tmp3;
    int a = 0;
    for (int i = 0; ; ++i) {
        if (pow(2, i) == size) {
            a = i;
            break;
        }
    }

    if (a > container.size()-1) {        
        int j = 0;
        do {
            j = 0;
            check(tmp2, j);
        } while (j != 0);
        container.add(tmp2);

    } else if (container[a] == nullptr) {       
        int j = 0;
        do {
            j = 0;
            check(tmp2, j);
        } while (j != 0);
        container[a] = tmp2;

    } else {
        container[a] -> next.add(tmp2);
        tmp3 = container[a];
        container[a] = nullptr;
        //check(tmp3);

        recursion(tmp3, size*2, container);
    }

}

void BinomialHeapPQueue::enqueue(const string& elem) {
    if (elem == "") {
        return;
    }

    node1* tmp = new node1;
    tmp -> name = elem;

    if (container.size() == 0) {
        container.add(tmp);
    } else {
        recursion(tmp, 1, container);
    }

    logSize++;  
}

BinomialHeapPQueue *BinomialHeapPQueue::merge(BinomialHeapPQueue * one, BinomialHeapPQueue * two) {
    if (one == nullptr || two == nullptr) {
        //return nullptr;
    }

    BinomialHeapPQueue* three = new BinomialHeapPQueue;
    three -> logSize = one -> logSize + two -> logSize;

    int a = 0;
    int b = 0;
    BinomialHeapPQueue* c = nullptr;
    if (one -> container.size() > two -> container.size()) {
        a = one -> container.size();
        b = two -> container.size();
        c = one;
    } else {
        a = two -> container.size();
        b = one -> container.size();
        c = two;
    }

    node1* tmp = nullptr;

    for (int i = 0; i < a; ++i) {
        if (i < b) {
            if (one -> container[i] == nullptr && two -> container[i] == nullptr) {

                three -> container.add(tmp);
                tmp = nullptr;
            } else if (one -> container[i] != nullptr && two -> container[i] != nullptr) {

                if (one -> container[i] -> name < two -> container[i] -> name) {
                    one -> container[i] -> next.add(two -> container[i]);
                    three -> container.add(tmp);
                    tmp = one -> container[i];
                } else {
                    two -> container[i] -> next.add(one -> container[i]);
                    three -> container.add(tmp);
                    tmp = two -> container[i];
                }
            } else {               

                if (i == 0 || tmp == nullptr) {
                    if (one -> container[i] != nullptr) {
                        three -> container.add(one -> container[i]);
                    } else {
                        three -> container.add(two -> container[i]);
                    }
                } else {
                    if (one -> container[i] != nullptr) {
                        if (one -> container[i] -> name < tmp -> name) {
                            one -> container[i] -> next.add(tmp);
                            three -> container.add(nullptr);
                            tmp = one -> container[i];
                        } else {
                            tmp -> next.add(one -> container[i]);
                            three -> container.add(nullptr);
                        }
                    } else {
                        if (two -> container[i] -> name < tmp -> name) {
                            two -> container[i] -> next.add(tmp);
                            three -> container.add(nullptr);
                            tmp = two -> container[i];
                        } else {
                            tmp -> next.add(two -> container[i]);
                            three -> container.add(nullptr);
                        }
                    }
                }
            }
        } else {            
            three -> container.add(c -> container[i]);
        }
    }

    if (tmp != nullptr) {
        three -> container.add(tmp);
    }

    int num = 0;
    for (int i = 0; i < three -> container.size(); ++i) {
        if (three -> container[i] == nullptr) {
            ++num;
        }
    }

    if (num == three -> container.size()) {
        //delete three;
        //return nullptr;
        three = new BinomialHeapPQueue;
        three -> logSize = 0;
    }

        return three;
}

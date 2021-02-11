#pragma once
#include "pqueue.h"
#include <string>
#include "vector.h"
#include "queue.h"
using namespace std;
struct node1 {
    string name;
    Vector<node1*> next;
};

class BinomialHeapPQueue : public PQueue {
public:
	BinomialHeapPQueue();
	~BinomialHeapPQueue();
	
	static BinomialHeapPQueue *merge(BinomialHeapPQueue *one, BinomialHeapPQueue *two);
	
	void enqueue(const std::string& elem);
    std::string extractMin();
    const std::string& peek() const;
	
private:
    Vector<node1*> container;

};


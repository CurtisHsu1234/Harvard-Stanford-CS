#pragma once
#include "pqueue.h"
#include <string>
#include "vector.h"
using namespace std;

struct node {
    string name;
    node* next;
};

class LinkedListPQueue : public PQueue {
public:
	LinkedListPQueue();
	~LinkedListPQueue();
	
	static LinkedListPQueue *merge(LinkedListPQueue *one, LinkedListPQueue *two);
	
	void enqueue(const std::string& elem);
    std::string extractMin();
    const std::string& peek() const;
	
private:
    node* start = nullptr;
};

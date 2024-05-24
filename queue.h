#pragma once
#include "linkedlist.h"

class Queue
{
private:
	LinkedList queue;
public:
	Queue();
	~Queue();
	void push(unsigned long long value);
	unsigned long long pop();
	LIST_DEC* front();
	unsigned long long size();
};


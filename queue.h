#pragma once
#include "linkedlist.h"
#include <iostream>
#include "vector.h"

class Queue
{
private:
	//LinkedList queue;
	//unsigned long long* array;
	Vector array;
	unsigned long long maxSize;
	unsigned long long front;
	unsigned long long rear;
	unsigned long long counter;
public:
	Queue();
	Queue(unsigned long long size);        // constructor
	~Queue();                    // destructor

	void enqueue(unsigned long long value);
	unsigned long long dequeue();
	unsigned long long peek();
	unsigned long long size();
	/*bool isEmpty();
	bool isFull();*/


	/*Queue();
	~Queue();
	void push(unsigned long long value);
	unsigned long long pop();
	LIST_DEC* front();
	unsigned long long size();*/
};


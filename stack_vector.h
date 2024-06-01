#pragma once
#include <iostream>
#include <stdlib.h>
#include "vector.h"

class Stack
{
private:
	Vector stack;
public:
	Stack();
	~Stack();
	void push(unsigned long long value);
	unsigned long long pop();
	unsigned long long peekTop();
	unsigned long long size();
	void display();
};


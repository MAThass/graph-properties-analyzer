#pragma once
#include <iostream>
#include "my_algorithm.h"


class Vector
{
private: 
	unsigned long long* data;
	unsigned long long vectorSize;
	unsigned long long capacity;

	void reallocate_vector(unsigned long long newcapacity);

public:
	Vector();
	~Vector();
	Vector(unsigned long long size);
	Vector(unsigned long long size, unsigned long long value);

	void push_back(unsigned long long value);

	void setElement(unsigned long long index, unsigned long long value);

	unsigned long long operator[](unsigned long long index);
	const unsigned long long operator[](unsigned long long index) const;

	unsigned long long getSize() const;
	unsigned long long getCapacity() const;

	void setSize(unsigned long long value);

	void clear();

	void display();
};


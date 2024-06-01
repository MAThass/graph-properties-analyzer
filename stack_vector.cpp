#include "stack_vector.h"

Stack::Stack() : stack(10)
{
	stack.setSize(0);
}

Stack::~Stack()
{
	
}

void Stack::push(unsigned long long value)
{
	stack.push_back(value);
}

unsigned long long Stack::pop()
{
	unsigned long long size = stack.getSize()-1;
	stack.setSize(size);
	return stack[size];
}

unsigned long long Stack::peekTop()
{
	return stack[stack.getSize()];
}

unsigned long long Stack::size() 
{
	return stack.getSize();
}

void Stack::display()
{
	unsigned long long size = stack.getSize();
	for (unsigned long long i = 0; i < size; ++i)
	{
		std::cout << stack[i] << " ";
	}
	std::cout << "\n";
}
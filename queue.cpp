#include "queue.h"
#include "linkedlist.h"

Queue::Queue()
{

}

Queue::~Queue()
{

}

void Queue::push(unsigned long long value)
{
	queue.push_back(value);
}

unsigned long long Queue::pop()
{
	unsigned long long value = queue.pull_front();
	queue.remove_front();
	return value;
}

LIST_DEC* Queue::front()
{
	return queue.getHead();
}

unsigned long long Queue::size()
{
	return queue.size();
}

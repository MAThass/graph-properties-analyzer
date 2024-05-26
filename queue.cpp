#include "queue.h"
//#include "linkedlist.h"

Queue::Queue(unsigned long long size)
{
    array = new unsigned long long[size];
    maxSize = size;
    front = 0;
    rear = -1;
    counter = 0;
}

Queue::~Queue()
{
    delete[] array;
}

void Queue::enqueue(unsigned long long value)
{
    rear = (rear + 1) % maxSize;
    array[rear] = value;
    counter++;
}

unsigned long long Queue::dequeue()
{
    unsigned long long value = array[front];
    front = (front + 1) % maxSize;
    counter--;

    return value;
}
unsigned long long Queue::peek() 
{

    return array[front];
}

unsigned long long Queue::size()
{
    return counter;
}
//void Queue::push(unsigned long long value)
//{
//	queue.push_back(value);
//}
//
//unsigned long long Queue::pop()
//{
//	unsigned long long value = queue.pull_front();
//	queue.remove_front();
//	return value;
//}
//
//LIST_DEC* Queue::front()
//{
//	return queue.getHead();
//}
//
//unsigned long long Queue::size()
//{
//	return queue.size();
//}

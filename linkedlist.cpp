#include <iostream>
#include <stdlib.h>
#include "linkedlist.h"
#include <time.h>

LinkedList::LinkedList() : head(nullptr), tail(nullptr), Listsize(0)
{}

LinkedList::~LinkedList()
{
	delete_all();
}

void LinkedList::push_front(unsigned long long value)
{
	LIST_DEC* newNode = new LIST_DEC(value);
	if (tail == nullptr)
	{
		head = newNode;
		tail = newNode;
	}
	else
	{
		newNode->next = head;
		//tail->next = newNode;
		head->before = newNode;
		//newNode->before = tail;
		head = newNode;
	}
	Listsize++;
}

void LinkedList::push_back(unsigned long long value)
{
	LIST_DEC* newNode = new LIST_DEC(value);
	if (head == nullptr)
	{
		head = newNode;
		tail = newNode;
	}
	else
	{
		tail->next = newNode;
		newNode->before = tail;
		tail = newNode;
	}
	Listsize++;
}

void LinkedList::remove_front()
{
	if (head == nullptr)
	{
		return;
	}
	LIST_DEC* temp = head;
	head = head->next;
	if (head != nullptr) 
	{
		head->before = nullptr;
	}
	else 
	{
		tail = nullptr;
	}
	delete temp;
	Listsize--;
}

void LinkedList::remove_back()
{
	if (tail == nullptr)
	{
		return;
	}
	LIST_DEC* temp = tail;
	tail = tail->before;
	if (tail != nullptr) 
	{
		tail->next = nullptr;
	}
	else 
	{
		head = nullptr;
	}
	delete temp;
	Listsize--;
}

void LinkedList::remove(int position)
{
	if (position < 0 || position >= Listsize)
	{
		return;
	}

	if (position == 0) 
	{
		remove_front();
		return;
	}
	else if (position == Listsize - 1) 
	{
		remove_back();
		return;
	}

	LIST_DEC* current = head;
	for (int i = 0; i < position; i++) 
	{
		current = current->next;
	}

	current->before->next = current->next;
	current->next->before = current->before;
	delete current;

	Listsize--;
}

void LinkedList::delete_all()
{
	/*LIST_DEC* current = head;
	while (current != nullptr)
	{
		LIST_DEC* next = current->next;
		delete current;
		current = next;
	}
	head = nullptr;
	tail = nullptr;
	Listsize = 0;*/
	while (head != nullptr) {
		remove_front();
	}
}

unsigned long long LinkedList::size()
{
	return Listsize;
	/*LIST_DEC* current = head;
	int index = 0;
	while (current != nullptr)
	{
		current = current->next;
		index++;
	}
	return index;*/
}

void LinkedList::display()
{
	LIST_DEC* current = head;
	std::cout << "head => ";
	while (current != nullptr)
	{
		std::cout << current->data << ",";
		current = current->next;
	}
	std::cout << "\n";
}

unsigned long long LinkedList::pull_back()
{
	if(tail != nullptr)
	{
		return tail->data;
	}
	else
	{
		return 0;
	}
}
unsigned long long LinkedList::pull_front()
{
	if(head != nullptr)
	{
		return head->data;
	}
	else
	{
		return 0;
	}
}
unsigned long long LinkedList::pull(unsigned long long position)
{
	if (position == 0)
	{
		return pull_front();
	}
	LIST_DEC* current = head;
	unsigned long long index = 0;
	while (current != nullptr && index < position)
	{
		current = current->next;
		index++;
	}
	if (current != nullptr)
	{
		return current->data;
	}
	else
	{
		return -1;
	}
}

LIST_DEC* LinkedList::getNextNode(LIST_DEC* currentNode)
{
	return currentNode->next;
}
LIST_DEC* LinkedList::getHead()
{
	return head;
}
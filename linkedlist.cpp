#include <iostream>
#include <stdlib.h>
#include "linkedlist.h"
#include <time.h>

LinkedList::LinkedList() : head(nullptr), tail(nullptr)  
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
}

void LinkedList::remove_front()
{
	if (head == nullptr)
	{
		return;
	}
	else
	{
		head = head->next;;
		delete head->before;
		head->before = nullptr;
	}
}

void LinkedList::remove_back()
{
	if (tail == nullptr)
	{
		return;
	}
	else
	{
		tail = tail->before;
		delete tail->next;
		tail->next = nullptr;
	}
}

void LinkedList::remove(int position)
{
	if (position == 0)
	{
		remove_front();
		return;
	}

	LIST_DEC* current = head;
	int index = 0;
	while (current != nullptr && index < position)
	{
		current = current->next;
		index++;
	}

	if (current == nullptr)
	{
		return; // Position is out of bounds
	}

	if (current->next != nullptr)
	{
		current->next->before = current->before;
	}
	else
	{
		tail = current->before;
	}

	if (current->before != nullptr)
	{
		current->before->next = current->next;
	}
	else
	{
		head = current->next;
	}

	delete current;
}

void LinkedList::delete_all()
{
	LIST_DEC* current = head;
	while (current != nullptr)
	{
		LIST_DEC* next = current->next;
		delete current;
		current = next;
	}
	head = nullptr;
	tail = nullptr;
}

unsigned long long LinkedList::size()
{
	LIST_DEC* current = head;
	int index = 0;
	while (current != nullptr)
	{
		current = current->next;
		index++;
	}
	return index;
}

void LinkedList::display()
{
	LIST_DEC* current = head;
	while (current != nullptr)
	{
		std::cout << current->data << ",";
		current = current->next;
	}
	std::cout << "\n";
}


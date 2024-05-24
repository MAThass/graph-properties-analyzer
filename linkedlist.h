#pragma once
#include <iostream>
#include <stdlib.h>

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

//#define INT_LENGHT 12
//
//struct LIST_1
//{
//	char value[INT_LENGHT];
//	LIST_1* next;
//};
//
//struct LIST_2
//{
//	LIST_2* before;
//	char value[INT_LENGHT];
//	LIST_2* next;
//};

struct LIST_DEC
{
	LIST_DEC* before;
	unsigned long long  data;
	LIST_DEC* next;

	LIST_DEC(unsigned long long value) : data(value), before(nullptr), next(nullptr){}
};

class LinkedList 
{
private:
	unsigned long long value;
	//LinkedList* before;
	//LinkedList* next;

	LIST_DEC* head;
	LIST_DEC* tail;
	unsigned long long Listsize;

public:
	LinkedList();
	~LinkedList();

	void push_front(unsigned long long value);
	void push_back(unsigned long long value);
	void remove_front();
	void remove_back();
	void delete_all();

	void remove(int position);

	unsigned long long pull_front();
	unsigned long long pull_back();
	unsigned long long pull(unsigned long long position);

	unsigned long long size();

	void display();

	LIST_DEC* getNextNode(LIST_DEC* currentNode);
	LIST_DEC* getHead();



};




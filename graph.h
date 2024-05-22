#pragma once
#include "linkedlist.h"
#include <list>

class Graph
{
private:
	unsigned long long order;
	LinkedList *graph;
	//std::list<unsigned long long>* graph;
public:
	//Graph() : order(0), graph(nullptr){}
	Graph(unsigned long long order);
	~Graph();

	unsigned long long getOrder();
	void setNeighbordsList();//unsigned long long index);

	void display();
	//void setOrder();


};


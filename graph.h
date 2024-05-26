#pragma once
#include "linkedlist.h"
#include "my_algorithm.h"
#include "stack.h"
#include "queue.h"

class Graph
{
private:
	unsigned long long order;
	LinkedList *graph;
	LinkedList listVertexOfComponents;
	//std::list<unsigned long long>* graph;
public:
	//Graph() : order(0), graph(nullptr){}
	Graph(unsigned long long order);
	~Graph();

	unsigned long long getOrder();
	void setNeighbordsList();//unsigned long long index);
	unsigned long long* getNeighbords();
	unsigned long long getNeighbord(unsigned long long vertex, unsigned long long index);

	void display() const;
	
	void degreeSequence();
	void numberOfComponents();
	void bipartiteness();
	void eccentricityOfVertices();
	void planarity();
	void verticesColours();
	void numberOfDifferent_C4_Subgraphs();
	void numberOfTheGraphComplement_sEdges();


};


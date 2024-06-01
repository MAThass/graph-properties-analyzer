#pragma once
#include "linkedlist.h"
#include "my_algorithm.h"
#include "stack_vector.h"
//#include "stack_list.h"
#include "queue.h"

#include "vector.h"
#include <time.h>

class Graph
{
private:
	unsigned long long order;
	//LinkedList *graph;
	//////////////////////////////////////////
	Vector* graph_vector;//
	//////////////////////////////////////////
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
	void eccentricityOfVertices_floydWarshall();

	void planarity();
	void greedy();
	void LF_method();
	void verticesColours();
	void numberOfDifferent_C4_Subgraphs();
	void numberOfTheGraphComplement_sEdges();

	//////////////////////////////////////////
	//void compare();
	//////////////////////////////////////////
};


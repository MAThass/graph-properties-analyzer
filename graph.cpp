#include "graph.h"

Graph::Graph(unsigned long long order)// : order(order) //order 1 2 ..
{
	//graph = new LinkedList[order-1];
    this->order = order;
    graph = new LinkedList[order];
    //graph = new std::list<unsigned long long>[order];
    
}

Graph::~Graph()
{
    delete[] graph;
}

unsigned long long Graph::getOrder()
{
	return order;
}

/*
void addEdge(int vertex, int neighbor)
{
    adjacencyList[vertex].push_back(neighbor);
}*/
void Graph::setNeighbordsList()// unsigned long long index)
{
    unsigned long long neighbord;
    
    for(int i = 0 ; i < order; i++)
    {
        unsigned long long numNeigh;
        std::cin >> numNeigh;

        for (int j = 0; j < numNeigh; j++)
        {
            unsigned long long neighbord;
            std::cin >> neighbord;
            graph[j].push_back(neighbord);
        }
    }
}

void Graph::display()
{
    std::cout<<"order " << order<<"\n";
    for (int i = 0; i < order; i++)
    {
        //std::cout << "vertex :" << i << "\n";
    //graph[i].display();
  

    std::cout << "\n";
    }
    std::cout << "\n\n\n";
}
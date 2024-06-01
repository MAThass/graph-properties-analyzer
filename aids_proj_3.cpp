#include <iostream>

#include <vector>

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include <stdint.h>

#include "linkedlist.h"
#include "graph.h"
#include "my_algorithm.h"
#include "queue.h"

void input(Graph** graphs , unsigned long long numGraphs)
{
    //Graph* graphs = new Graph[numGraphs];
    for (unsigned long long i = 0; i < numGraphs; i++)
    {
        unsigned long long order;
        std::cin >> order;
        graphs[i] = new Graph(order);
        graphs[i]->setNeighbordsList();
    }
}

void do_tasks(Graph** graphs, unsigned long long numGraphs)
{
    for (unsigned long long i = 0; i < numGraphs; i++)
    {
        //graphs[i]->compare();


        graphs[i]->degreeSequence();
        graphs[i]->numberOfComponents();
        graphs[i]->bipartiteness();

        graphs[i]->eccentricityOfVertices();

        //graphs[i]->eccentricityOfVertices_floydWarshall();

        graphs[i]->planarity();
        graphs[i]->verticesColours();
        graphs[i]->numberOfDifferent_C4_Subgraphs();
        graphs[i]->numberOfTheGraphComplement_sEdges();
    }
}

void delete_memory(Graph** graphs, unsigned long long numGraphs)
{
    for (unsigned long long i = 0; i < numGraphs; i++)
    {
        delete graphs[i];
    }
    delete[] graphs;
}

int main()
{

    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
 
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    /*Queue queue;
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    queue.enqueue(4);

    std::cout << queue.dequeue() << "\n";
    std::cout << queue.dequeue() << "\n";
    std::cout << queue.dequeue() << "\n";
    std::cout << queue.dequeue() << "\n";*/


    unsigned long long number_of_graphs=0;
    std::cin >> number_of_graphs;
    Graph** graphs = new Graph*[number_of_graphs];
    input(graphs, number_of_graphs);
    do_tasks(graphs, number_of_graphs);
    


    /*for (int i = 0; i < number_of_graphs; i++)
    {
        std::cout << "Graph " << (i + 1) << ":\n";
        graphs[i]->display();
    }*/

    delete_memory(graphs, number_of_graphs);

    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    _CrtDumpMemoryLeaks();
}
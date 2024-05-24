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
            //unsigned long long neighbord;
            std::cin >> neighbord;
            graph[i].push_back(neighbord);  
        }
    }
}

void Graph::display() const
{
    std::cout<<"order " << order<<"\n";
    for (int i = 0; i < order; i++)
    {
        std::cout << "vertex :" << i+1 << "\n";
        graph[i].display();
  

    std::cout << "\n";
    }
    std::cout << "\n\n\n";
}

unsigned long long Graph::getNeighbord(unsigned long long vertex, unsigned long long index)
{
    return graph[vertex].pull(index);
}

unsigned long long* Graph::getNeighbords()
{
    return nullptr;
}


void Graph::degreeSequence()
{
    unsigned long long numVertex = order;
    unsigned long long* degreeSequence = new unsigned long long[numVertex];

    for (int i = 0; i < numVertex; i++)
    {
        degreeSequence[i] = graph[i].size();
    }

    sort(degreeSequence, numVertex);

    for (int i = numVertex-1; i >= 0 ; i--)
    {
        std::cout << degreeSequence[i] << " ";
    }
    
    delete[] degreeSequence;

    std::cout << "\n";
}
void Graph::numberOfComponents()
{
    unsigned long long numberOfComponents = 0;
    bool* visited = new bool[order] {false};
    unsigned long long currentVertex = 0;
    Stack stack;

    for (unsigned long long i = 0; i < order; i++)
    {
        if (visited[i] == false)
        {
            //find a start of components
            numberOfComponents++;
            listVertexOfComponents.push_back(i);
            stack.push(i);

            while (stack.size() > 0)
            {
                currentVertex = stack.pop();
                if (visited[currentVertex] == false)
                {
                    //find free vertex
                    visited[currentVertex] = true;

                    // iterate over all neighbors
                    LIST_DEC* neighbor = graph[currentVertex].getHead();
                    while (neighbor != nullptr) 
                    {
                        if (visited[neighbor->data - 1] == false)
                        {
                            stack.push(neighbor->data - 1); // -1 beacouse we start from 1 to n
                        }
                        neighbor = neighbor->next;
                    }
                }
            }
        }
    }
    std::cout << numberOfComponents;
    delete[] visited;
    std::cout << "\n";
}

enum vertexSide
{
    noSide,
    sideA,
    sideB
};

//void Graph::bipartiteness() {
//    bool* visited = new bool[order] {false};
//    vertexSide* verticesSide = new vertexSide[order]{ noSide };
//    Stack stack;
//
//    for (unsigned long long i = 0; i < listVertexOfComponents->size(); i++) {
//        LIST_DEC* firstVertexOfComponent = listVertexOfComponents->getHead();
//
//        while (firstVertexOfComponent != nullptr) {
//            unsigned long long startVertex = firstVertexOfComponent->data - 1;
//            if (!visited[startVertex]) {
//                stack.push(startVertex);
//                verticesSide[startVertex] = sideA;
//
//                while (stack.size() > 0) {
//                    unsigned long long currentVertex = stack.pop();
//
//                    if (!visited[currentVertex]) {
//                        visited[currentVertex] = true;
//                        vertexSide currentSide = verticesSide[currentVertex];
//
//                        // Iterate over all neighbors
//                        LIST_DEC* neighbor = graph[currentVertex].getHead();
//                        while (neighbor != nullptr) {
//                            unsigned long long neighborVertex = neighbor->data - 1;
//
//                            if (!visited[neighborVertex]) {
//                                stack.push(neighborVertex);
//                                verticesSide[neighborVertex] = (currentSide == sideA) ? sideB : sideA;
//                            }
//                            else if (verticesSide[neighborVertex] == currentSide) {
//                                std::cout << "F\n";
//                                delete[] verticesSide;
//                                delete[] visited;
//                                return;
//                            }
//
//                            neighbor = neighbor->next;
//                        }
//                    }
//                }
//            }
//
//            firstVertexOfComponent = firstVertexOfComponent->next;
//        }
//    }
//
//    delete[] verticesSide;
//    delete[] visited;
//    std::cout << "T\n";
//}

void Graph::bipartiteness()
{
    bool* visited = new bool[order] {false};
    vertexSide* verticesSide = new vertexSide[order] {noSide};
    vertexSide currentSide = sideA;
    unsigned long long currentVertex = 0;
    Stack stack;

    for (unsigned long long i = 0; i < listVertexOfComponents.size(); i++)
    {
        LIST_DEC* firstVertexOfComponent = listVertexOfComponents.getHead();
        if (visited[firstVertexOfComponent->data] == false)
        {
            //find a start of components
            stack.push(firstVertexOfComponent->data);
            while (stack.size() > 0)
            {
                currentVertex = stack.pop();
                if (visited[currentVertex] == false)
                {
                    //find free vertex
                    visited[currentVertex] = true;
                    verticesSide[currentVertex] = currentSide;

                    if (currentSide == sideA) //switch side color
                        currentSide = sideB;
                    else
                        currentSide = sideA;

                    // iterate over all neighbors
                    LIST_DEC* neighbor = graph[currentVertex].getHead();
                    while (neighbor != nullptr)
                    {
                        if (visited[neighbor->data - 1] == false)
                        {
                            stack.push(neighbor->data - 1); // -1 beacouse we start from 1 to n
                        }
                        if (verticesSide[neighbor->data - 1] == verticesSide[currentVertex])
                        {
                            std::cout << "F\n";
                            delete[] verticesSide;
                            delete[] visited;
                            return;
                        }
                        else
                        {
                            verticesSide[neighbor->data - 1] = currentSide;
                        }
                        neighbor = neighbor->next;
                    }
                }
            }
        }
        firstVertexOfComponent = firstVertexOfComponent->next;

    }
    
    delete[] verticesSide;
    delete[] visited;

    std::cout << "T\n";
}

void Graph::eccentricityOfVertices()
{
    std::cout << "?\n";
}
void Graph::planarity()
{
    std::cout << "?\n";
}
void Graph::verticesColours()
{
    std::cout << "?\n";
    std::cout << "?\n";
    std::cout << "?\n";
}
void Graph::numberOfDifferent_C4_Subgraphs()
{
    std::cout << "?\n";
}
void Graph::numberOfTheGraphComplement_sEdges()
{
    unsigned long long numberOfVertex = 0;
    
    for (int i = 0; i < order; i++)
    {
        numberOfVertex += graph[i].size();
    }

    numberOfVertex /= 2;
    unsigned long long numberOfTheGraphComplement_sEdges = order * (order - 1) / 2 - numberOfVertex;
    std::cout << numberOfTheGraphComplement_sEdges;
    std::cout << "\n";
}
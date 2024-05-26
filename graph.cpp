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
    unsigned long long* degreeSequence = new unsigned long long[order];

    for (int i = 0; i < order; i++)
    {
        degreeSequence[i] = graph[i].size();
    }

    sort(degreeSequence, order);

    for (unsigned long long i = order; i-- > 0 ;)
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

//void Graph::bipartiteness()
//{
//    bool* visited = new bool[order] {false};
//    vertexSide* verticesSide = new vertexSide[order] {noSide};
//    vertexSide currentSide = sideA;
//    unsigned long long currentVertex = 0;
//    Stack stack;
//
//    for (unsigned long long i = 0; i < listVertexOfComponents.size(); i++)
//    {
//        LIST_DEC* firstVertexOfComponent = listVertexOfComponents.getHead();
//        if (visited[firstVertexOfComponent->data] == false)
//        {
//            currentSide = sideA;
//            //find a start of components
//            stack.push(firstVertexOfComponent->data);
//
//            //////////////////////////////////////////////
//            /*std::cout << "STACK push: ";
//            stack.display();*/
//
//
//            while (stack.size() > 0)
//            {
//                currentVertex = stack.pop();
//
//                ///////////////////////////////////////////////
//                /*std::cout << "STACK pop: ";
//                stack.display();
//                std::cout << currentVertex << ": color " << verticesSide[currentVertex] << '\n';*/
//
//                if (visited[currentVertex] == false)
//                {
//                    //find free vertex
//                    visited[currentVertex] = true;
//                    if (verticesSide[currentVertex] == 0)
//                        verticesSide[currentVertex] = currentSide;
//
//                    /////////////////////////////////
//                    //std::cout << currentVertex << ": color " << verticesSide[currentVertex] << '\n';
//
//                    if(verticesSide[currentVertex] == 0)
//                    {
//                        if (currentSide == sideA) //switch side color
//                            currentSide = sideB;
//                        else
//                            currentSide = sideA;
//                    }
//                    else
//                    {
//                        if (verticesSide[currentVertex] == sideA) //switch side color
//                            currentSide = sideB;
//                        else
//                            currentSide = sideA;
//                    }
//
//                    // iterate over all neighbors
//                    LIST_DEC* neighbor = graph[currentVertex].getHead();
//                    while (neighbor != nullptr)
//                    {
//                        if (visited[neighbor->data - 1] == false)
//                        {
//                            stack.push(neighbor->data - 1); // -1 beacouse we start from 1 to n
//
//                            ///////////////////////////////////////////////////
//                           /* std::cout << "STACK push neighbord: ";
//                            stack.display();*/
//
//
//                        }
//
//                        /*else {
//                            std::cout << "STACK no push neighbord: ";
//                            stack.display();
//                        }
//                        std::cout << neighbor->data - 1 << ": color " <<verticesSide[neighbor->data - 1]<<" -> " <<currentSide << '\n';*/
//
//
//                        if (verticesSide[neighbor->data - 1] == verticesSide[currentVertex])
//                        {
//                            std::cout << "F\n";
//                            delete[] verticesSide;
//                            delete[] visited;
//                            return;
//                        }
//                        else
//                        {
//                            verticesSide[neighbor->data - 1] = currentSide;
//                        }
//                        neighbor = neighbor->next;
//                    }
//                }
//            }
//        }
//        firstVertexOfComponent = firstVertexOfComponent->next;
//
//    }
//    
//    delete[] verticesSide;
//    delete[] visited;
//
//    std::cout << "T\n";
//}

void Graph::bipartiteness() {
    bool* visited = new bool[order] {false};
    vertexSide* verticesSide = new vertexSide[order]{ noSide };
    Stack stack;

    for (unsigned long long i = 0; i < listVertexOfComponents.size(); ++i) 
    {
        LIST_DEC* firstVertexOfComponent = listVertexOfComponents.getHead();
        if (!visited[firstVertexOfComponent->data]) 
        {
            stack.push(firstVertexOfComponent->data);
            verticesSide[firstVertexOfComponent->data] = sideA;

            while (stack.size() > 0) 
            {
                unsigned long long currentVertex = stack.pop();

                if (!visited[currentVertex]) 
                {
                    visited[currentVertex] = true;
                    vertexSide currentSide = verticesSide[currentVertex];
                    vertexSide nextSide = (currentSide == sideA) ? sideB : sideA;

                    // iterate over all neighbors
                    LIST_DEC* neighbor = graph[currentVertex].getHead();
                    while (neighbor != nullptr) 
                    {
                        unsigned long long neighborIndex = neighbor->data - 1;

                        if (!visited[neighborIndex]) 
                        {
                            stack.push(neighborIndex);

                            if (verticesSide[neighborIndex] == noSide) 
                            {
                                verticesSide[neighborIndex] = nextSide;
                            }
                            else if (verticesSide[neighborIndex] == currentSide) 
                            {
                                std::cout << "F\n";
                                delete[] verticesSide;
                                delete[] visited;
                                return;
                            }
                        }
                        else if (verticesSide[neighborIndex] == currentSide) 
                        {
                            std::cout << "F\n";
                            delete[] verticesSide;
                            delete[] visited;
                            return;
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
    for (unsigned long long i = 0; i < order; i++)
    {
        unsigned long long* deepLevel = new unsigned long long[order] {0};
        //deepLevel[i] = 0;
        unsigned long long eccentricity = 0;
        bool* visited = new bool[order] {false};
        Queue queue(order);
        visited[i] = true;
        queue.enqueue(i);
        //std::cout << "add to q " << i << " ";
        //std::cout << std::endl;

        while (queue.size()!=0)
        {
            int currentVertex = queue.dequeue(); // Dequeue a vertex from the queue
            //std::cout << "remove to q " << currentVertex << " ";
            //std::cout << std::endl;

            //std::cout << "Visited " << currentVertex << " "; // Print the visited vertex

            LIST_DEC* neighbor = graph[currentVertex].getHead();
            while (neighbor != nullptr)
            {
                unsigned long long neighborIndex = neighbor->data - 1;
                if (!visited[neighborIndex])
                {
                    visited[neighborIndex] = true;

                    deepLevel[neighbor->data - 1] = deepLevel[currentVertex] + 1;

                    queue.enqueue(neighborIndex);
                   // std::cout << "add to q " << neighborIndex << " ";
                    
                }
                
                neighbor = neighbor->next;
            }
            //std::cout << std::endl;
            

            /*if (queue.size() > eccentricity)
            {
                eccentricity = queue.size();
            }*/
        }
        for (int j = 0; j < order; j++)
        {
            if (deepLevel[j] > eccentricity)
            {
                eccentricity = deepLevel[j];
            }
        }
        delete[] visited;
        std::cout << eccentricity << " ";
    }
    std::cout << "\n";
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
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

void Graph::setNeighbordsList()
{
    unsigned long long neighbord;
    unsigned long long numNeigh;

    for(int i = 0 ; i < order; i++)
    {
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
            stack.push(i);
            while (stack.size() > 0)
            {
                currentVertex = stack.pop();
                if (visited[currentVertex] == false)
                {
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

void Graph::bipartiteness()
{
    vertexSide* verticesSide = new vertexSide[order]{ noSide };
    Stack stack;
    for (unsigned long long i = 0; i < order; ++i)
    {
        if (verticesSide[i] == noSide)
        {
            stack.push(i);
            verticesSide[i] = sideA;

            while (stack.size() > 0) 
            {
                unsigned long long currentVertex = stack.pop();
                vertexSide currentSide = verticesSide[currentVertex];
                vertexSide nextSide = (currentSide == sideA) ? sideB : sideA;
                // iterate over all neighbors
                LIST_DEC* neighbor = graph[currentVertex].getHead();
                while (neighbor != nullptr) 
                {
                    unsigned long long neighborIndex = neighbor->data - 1;
                
                    if (verticesSide[neighborIndex] == currentSide)
                    {
                        std::cout << "F\n";
                        delete[] verticesSide;
                        return;
                    }
                    if (verticesSide[neighborIndex] == noSide)// && !visited[neighborIndex] )
                    {
                        verticesSide[neighborIndex] = nextSide;
                        stack.push(neighborIndex);
                    }   
                    neighbor = neighbor->next;
                }
            }
        }
    }
    delete[] verticesSide;
    std::cout << "T\n";
}

void Graph::eccentricityOfVertices()
{
    for (unsigned long long i = 0; i < order; i++)
    {
        unsigned long long* distance = new unsigned long long[order] {0};
        unsigned long long eccentricity = 0;
        bool* visited = new bool[order] {false};
        Queue queue(order);
        visited[i] = true;
        queue.enqueue(i);

        while (queue.size()!=0)
        {
            unsigned long long currentVertex = queue.dequeue(); // Dequeue a vertex from the queue
            LIST_DEC* neighbor = graph[currentVertex].getHead();
            while (neighbor != nullptr)
            {
                unsigned long long neighborIndex = neighbor->data - 1;
                if (!visited[neighborIndex])
                {
                    visited[neighborIndex] = true;
                    distance[neighbor->data - 1] = distance[currentVertex] + 1;
                    queue.enqueue(neighborIndex);
                }
                
                neighbor = neighbor->next;
            }
        }
        for (int j = 0; j < order; j++)
        {
            if (distance[j] > eccentricity)
            {
                eccentricity = distance[j];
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
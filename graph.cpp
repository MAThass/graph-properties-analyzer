#include "graph.h"

Graph::Graph(unsigned long long order) : order(order),graph_vector(new Vector[order]) //graph(new LinkedList[order]), 
{
    
}

Graph::~Graph()
{
    //delete[] graph;
    delete[] graph_vector;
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
            std::cin >> neighbord;

            //graph[i].push_back(neighbord);  

            graph_vector[i].push_back(neighbord);
        }
    }
}

//void Graph::compare()
//{
//    unsigned long long tl = 0,  tv=0;
//    for (int i = 0; i < 1000; i++)
//    {
//        for (int currentVertex = 0; currentVertex < order; currentVertex++)
//        {
//            unsigned long long x;
//
//            unsigned long long tl1 = _Xtime_get_ticks();
//            LIST_DEC* neighbor = graph[currentVertex].getHead();
//            while (neighbor != nullptr)
//            {
//                x = neighbor->data;
//                neighbor = neighbor->next;
//            }
//            unsigned long long tl2 = _Xtime_get_ticks();
//            tl += tl2 - tl1;
//
//
//
//            unsigned long long tv1 = _Xtime_get_ticks();
//            unsigned long long size = graph_vector[currentVertex].getSize();
//            Vector *v = &graph_vector[currentVertex];
//            for (unsigned long long i = 0; i< size;++i)
//            {
//                x = (*v)[i];
//            }
//            unsigned long long tv2 = _Xtime_get_ticks();
//            tv += tv2 - tv1;
//        }
//    }
//
//    //std::cout << "lista: " << tl<<"\n";
//   // std::cout << "vector: " << tv << "\n";
//    if (tl > tv)
//    {
//        std::cout << "vector win o " << tl-tv << "\n";
//    }
//    else
//    {
//        std::cout << "lista win o " << tv - tl << "\n";
//    }
//}

void Graph::display() const
{
    std::cout<<"order " << order<<"\n";
    for (int i = 0; i < order; i++)
    {
        std::cout << "vertex :" << i+1 << "\n";
        graph_vector[i].display();
  

    std::cout << "\n";
    }
    std::cout << "\n\n\n";
}

//unsigned long long Graph::getNeighbord(unsigned long long vertex, unsigned long long index)
//{
//    return graph[vertex].pull(index);
//}
//
//unsigned long long* Graph::getNeighbords()
//{
//    return nullptr;
//}


void Graph::degreeSequence()
{
    unsigned long long numVertex = order;
    unsigned long long* degreeSequence = new unsigned long long[order];

    for (int i = 0; i < order; i++)
    {
        //degreeSequence[i] = graph[i].size();
        degreeSequence[i] = graph_vector[i].getSize();
    }

    qsort(degreeSequence, order);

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
                    //LIST_DEC* neighbor = graph[currentVertex].getHead();
                    //while (neighbor != nullptr) 
                    //{
                    //    if (visited[neighbor->data - 1] == false)
                    //    {
                    //        stack.push(neighbor->data - 1); // -1 beacouse we start from 1 to n
                    //    }
                    //    neighbor = neighbor->next;
                    //}
                    unsigned long long size = graph_vector[currentVertex].getSize();
                    for (unsigned long long i = 0; i < size; ++i)
                    {
                        if (visited[graph_vector[currentVertex][i]-1] == false)
                        {
                            stack.push(graph_vector[currentVertex][i] - 1); // -1 beacouse we start from 1 to n
                        }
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
                //LIST_DEC* neighbor = graph[currentVertex].getHead();
                //while (neighbor != nullptr) 
                //{
                //    unsigned long long neighborIndex = neighbor->data - 1;
                //
                //    if (verticesSide[neighborIndex] == currentSide)
                //    {
                //        std::cout << "F\n";
                //        delete[] verticesSide;
                //        return;
                //    }
                //    if (verticesSide[neighborIndex] == noSide)// && !visited[neighborIndex] )
                //    {
                //        verticesSide[neighborIndex] = nextSide;
                //        stack.push(neighborIndex);
                //    }   
                //    neighbor = neighbor->next;
                //}
                unsigned long long size = graph_vector[currentVertex].getSize();
                for (unsigned long long i = 0; i < size; ++i)
                {
                    unsigned long long neighborIndex = graph_vector[currentVertex][i] - 1;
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
                }
            }
        }
    }
    delete[] verticesSide;
    std::cout << "T\n";
}

void Graph::eccentricityOfVertices()
{
    unsigned long long* distance = new unsigned long long[order] {0};
    unsigned long long eccentricity = 0;
    bool* visited = new bool[order] {false};
    Queue queue;

    for (unsigned long long i = 0; i < order; i++)
    {
        
        visited[i] = true;
        queue.enqueue(i);

        while (queue.size()!=0)
        {
            unsigned long long currentVertex = queue.dequeue(); // Dequeue a vertex from the queue

            /*LIST_DEC* neighbor = graph[currentVertex].getHead();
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
            }*/

            unsigned long long size = graph_vector[currentVertex].getSize();
            for (unsigned long long j = 0; j < size; ++j)
            {
                unsigned long long neighborIndex = graph_vector[currentVertex][j] - 1;
                if (!visited[neighborIndex])
                {
                    visited[neighborIndex] = true;
                    distance[neighborIndex] = distance[currentVertex] + 1;
                    queue.enqueue(neighborIndex);
                }
            }
        }
        for (int j = 0; j < order; j++)
        {
            if (distance[j] > eccentricity)
            {
                eccentricity = distance[j];
            }
        }
        
        std::cout << eccentricity << " ";

        eccentricity = 0;
        for (unsigned long long j = 0; j < order; j++)
        {
            distance[j] = 0;
            visited[j] = false;
        }
    }

    delete[] visited;
    delete[] distance;
    std::cout << "\n";
}

void Graph::eccentricityOfVertices_floydWarshall()
{
    unsigned long long** distance = new unsigned long long* [order] ;
    for (unsigned long long i = 0; i < order; i++)
    {
        distance[i] = new unsigned long long[order];
        std::fill(distance[i], distance[i] + order, UINT64_MAX);
    }
    ////macierz dystansow

    /*for (unsigned long long i = 0; i < order; i++)
    {
        for (unsigned long long j = 0; j < order; j++)
        {
            std::cout << distance[i][j] << " ";
        }
        std::cout << "\n\n";
    }*/


    //inicjalizuje odleglosc z sasiadami
    for (unsigned long long i = 0; i < order; i++)
    {
        distance[i][i] = 0;
        unsigned long long size = graph_vector[i].getSize();
        for (unsigned long long neighbor = 0; neighbor < size; ++neighbor)
        {
            unsigned long long neighborIndex = graph_vector[i][neighbor] - 1;
            distance[i][neighborIndex] = 1;
        }
    }

    //for (unsigned long long i = 0; i < order; i++)
    //{
    //   // distance[i][i] = 0;
    //    unsigned long long size = graph_vector[i].getSize();
    //    for (unsigned long long neighbor = 0; neighbor < size; ++neighbor)
    //    {
    //        unsigned long long neighborIndex = graph_vector[i][neighbor] - 1;
    //        std::cout<<distance[i][neighborIndex]<<" ";
    //    }
    //    std::cout << "\n";
    //    for (unsigned long long j = 0; j < order; j++)
    //    {
    //        std::cout << distance[i][j] << " ";
    //    }
    //    std::cout << "\n\n";
    //}


    //Floyd-Warshall algorithm
    for (unsigned long long k = 0; k < order; k++)
    {
        for (unsigned long long i = 0; i < order; i++)
        {
            for (unsigned long long j = 0; j < order; j++)
            {
                if (distance[i][j] > distance[i][k] + distance[k][j])
                {
                    distance[i][j] = distance[i][k] + distance[k][j];
                }
            }
        }
    }

    //unsigned long long* eccentricity = new unsigned long long[order];
    for (unsigned long long i = 0; i < order; i++)
    {
        std::cout<< max(distance[i], order) << " ";
    }
    std::cout << "\n";

    for (unsigned long long i = 0; i < order; i++)
    {
        delete[] distance[i];
    }
    delete[] distance;

}

void Graph::planarity()
{
    std::cout << "?\n";
}

void Graph::greedy()
{
    unsigned long long* colors = new unsigned long long[order] {0};

    for (unsigned long long currentVertex = 0; currentVertex < order; ++currentVertex) {
        unsigned long long size = graph_vector[currentVertex].getSize();
        unsigned long long minPossibleColor = 1;

        bool found;
        do 
        {
            found = true;
            for (unsigned long long i = 0; i < size; ++i) 
            {
                unsigned long long neighborIndex = graph_vector[currentVertex][i] - 1;
                if (colors[neighborIndex] == minPossibleColor) 
                {
                    minPossibleColor++;
                    found = false;
                    break;
                }
            }
        } while (!found);

        colors[currentVertex] = minPossibleColor;
    }

    for (unsigned long long i = 0; i < order; ++i)
    {
        std::cout << colors[i] << " ";
    }

    std::cout << "\n";
    delete[] colors;
}



void Graph::LF_method()
{
    //unsigned long long* degree_sequence = new unsigned long long[order];
    degreeIndex* degree_sequence = new degreeIndex[order];
    for (unsigned long long i = 0; i < order; ++i)
    {
        degree_sequence[i].degree = graph_vector[i].getSize();
        degree_sequence[i].index = i;
    }
    /*for (unsigned long long i = 0; i < order; ++i)
    {
        std::cout << degree_sequence[i].index << "," << degree_sequence[i].degree << "  ";
    }
    std::cout << " \n";*/
    //unsigned long long tl1 = _Xtime_get_ticks();

    //qsort(degree_sequence, order);

    //std::cout << _Xtime_get_ticks() - tl1 << "\n";
    //msort(degree_sequence, order);
    /*for (unsigned long long i = 0; i < order; ++i)
    {
        std::cout<< degree_sequence[i].index << ","<< degree_sequence[i].degree << "  ";
    }
    std::cout << " \n";
    tl1 = _Xtime_get_ticks();*/

    msort(degree_sequence, order);

    /*std::cout << _Xtime_get_ticks() - tl1 << "\n";
    for (unsigned long long i = 0; i < order; ++i)
    {
        std::cout << degree_sequence[i].index << "," << degree_sequence[i].degree << "  ";
    }*/

    unsigned long long* colors = new unsigned long long[order] {0};

    //for (unsigned long long currentVertex = 0; currentVertex < order; ++currentVertex) {
    for (unsigned long long i = order; i-- > 0;)
    {
        unsigned long long currentVertex = degree_sequence[i].index;
        unsigned long long size = graph_vector[currentVertex].getSize();
        unsigned long long minPossibleColor = 1;

        bool found;
        do
        {
            found = true;
            for (unsigned long long j = 0; j < size; ++j)
            {
                unsigned long long neighborIndex = graph_vector[currentVertex][j] - 1;
                if (colors[neighborIndex] == minPossibleColor)
                {
                    minPossibleColor++;
                    found = false;
                    break;
                }
            }
        } while (!found);

        colors[currentVertex] = minPossibleColor;
    }

    for (unsigned long long i = 0; i < order; ++i)
    {
        std::cout << colors[i] << " ";
    }

    std::cout << "\n";
    delete[] colors;

    delete[] degree_sequence;
}

void Graph::verticesColours()
{
    greedy();
    //std::cout << "?\n";
    LF_method();
    //std::cout << "?\n";
    std::cout << "?\n";
}

void Graph::numberOfDifferent_C4_Subgraphs()
{
    unsigned long long numberOf_C4 = 0;
    unsigned long long depthLevel;
    unsigned long long currentVertex;
    unsigned long long parent;
    
    Stack stackVertexIndex;
    Stack stackDepthLevel;
    Stack stackVertexBefore;

    for (unsigned long long startOfCycle = 0; startOfCycle < order; startOfCycle++)
    {
        depthLevel = 0;
        stackVertexIndex.push(startOfCycle);
        stackDepthLevel.push(0);
        stackVertexBefore.push(INT64_MAX);
        while (stackVertexIndex.size() > 0)
        {
            currentVertex = stackVertexIndex.pop();
            depthLevel = stackDepthLevel.pop();
            parent = stackVertexBefore.pop();

            if (depthLevel == 4 )
            {
                if (currentVertex == startOfCycle)
                {
                    numberOf_C4++;
                }
                continue;
            }

            unsigned long long size = graph_vector[currentVertex].getSize();
            for (unsigned long long i = 0; i < size; ++i)
            {
                unsigned long long neighborIndex = graph_vector[currentVertex][i] - 1;
                if (neighborIndex != parent )
                {
                    stackVertexIndex.push(neighborIndex);
                    stackDepthLevel.push(depthLevel+1);
                    stackVertexBefore.push(currentVertex);
                }
            }
        }
    }
    std::cout << numberOf_C4/8; // each C4 is counted 8 times in 4 vertices and 2 directions

    std::cout << "\n";


   // std::cout << "?\n";
}

void Graph::numberOfTheGraphComplement_sEdges()
{
    unsigned long long numberOfVertex = 0;
    
    for (int i = 0; i < order; i++)
    {
        //numberOfVertex += graph[i].size();
        numberOfVertex += graph_vector[i].getSize();
    }

    numberOfVertex /= 2;
    unsigned long long numberOfTheGraphComplement_sEdges = order * (order - 1) / 2 - numberOfVertex;
    std::cout << numberOfTheGraphComplement_sEdges;
    std::cout << "\n";
}
// aids_proj_3.cpp : Ten plik zawiera funkcję „main”. W nim rozpoczyna się i kończy wykonywanie programu.
//

#include <iostream>

#include <vector>

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include "linkedlist.h"
#include "graph.h"

void input(Graph** graphs , int numGraphs)
{
    //Graph* graphs = new Graph[numGraphs];
    for (int i = 0; i < numGraphs; i++)
    {
        int order;
        std::cin >> order;
        graphs[i] = new Graph(order);
        (*graphs)[i].setNeighbordsList();
    }
}

int main()
{

    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    int number_of_graphs;
    std::cin >> number_of_graphs;
    Graph** graphs = new Graph*[number_of_graphs];
    input(graphs, number_of_graphs);

    for (int i = 0; i < number_of_graphs; i++)
    {
        std::cout << "Graph " << (i + 1) << ":\n";
        graphs[i]->display();
        std::cout << std::endl;
    }

    for (int i = 0; i < number_of_graphs; i++)
    {
        delete graphs[i];
    }
    delete[] graphs;

    
    
    delete[] graphs;
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
    _CrtDumpMemoryLeaks();
}

// Uruchomienie programu: Ctrl + F5 lub menu Debugowanie > Uruchom bez debugowania
// Debugowanie programu: F5 lub menu Debugowanie > Rozpocznij debugowanie

// Porady dotyczące rozpoczynania pracy:
//   1. Użyj okna Eksploratora rozwiązań, aby dodać pliki i zarządzać nimi
//   2. Użyj okna programu Team Explorer, aby nawiązać połączenie z kontrolą źródła
//   3. Użyj okna Dane wyjściowe, aby sprawdzić dane wyjściowe kompilacji i inne komunikaty
//   4. Użyj okna Lista błędów, aby zobaczyć błędy
//   5. Wybierz pozycję Projekt > Dodaj nowy element, aby utworzyć nowe pliki kodu, lub wybierz pozycję Projekt > Dodaj istniejący element, aby dodać istniejące pliku kodu do projektu
//   6. Aby w przyszłości ponownie otworzyć ten projekt, przejdź do pozycji Plik > Otwórz > Projekt i wybierz plik sln

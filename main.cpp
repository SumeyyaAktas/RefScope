#include <iostream>
#include <string>
#include "citation_graph/citation_graph.hpp"
#include "menu/menu.hpp"
using namespace std;



int main() {
    CitationGraph graph;
    string errorMessage;

    if (!graph.load("data/arxiv", errorMessage)) {
        cout << "Error: " << errorMessage;
        return 1;
    }
    cout << "Number of papers: " << graph.paperCount() << endl;
    cout << "Number of citations: " << graph.citationCount() << endl;
    menu(graph);

}



#include "../traversal.hpp"
#include "../../citation_graph/citation_graph.hpp"
#include <iostream>
#include <cassert>
using namespace std;

int main(){
    // Create an instance of the real citation graph.
    CitationGraph graph;
    // Store any error message return while loading the graph.
    string errorMessage;

    // Load the citation dataset from the data folder.
    if (!graph.load("traversal/tests/fixtures", errorMessage)){
        cerr << "Failed to load citation graph: " << errorMessage << endl;
        return 1;
    }

    // Display the number of papers loaded.
    cout << "Citation graph loaded successfully." << endl;
    cout << "Total papers: " << graph.paperCount() << endl;

    // Test BFS using the real CitationGraoh implementation.
    vector<int> bfsResult = bfs(graph, 0, 2);

    // Expected BFS traversal up to depth 2.
    vector<int> bfsExpected = {0, 1, 2, 3, 4};

    // Display the actual traversal.
    cout << "Actual BFS: ";
    for (int paperID : bfsResult){
        cout << paperID << " ";
    }
    cout << endl;

    // Verify that BFS returns the expected paper IDs.
    assert(bfsResult == bfsExpected);
    cout << "BFS integration test passed" << endl;

    // Test DFS using the real CitationGraph implementation
    vector<int> dfsResult = dfs(graph, 0, 3);

    // Expected DFS traversal up to depth 3.
    vector<int> dfsExpected = {0, 1, 3, 4, 2, 5};

    // Display the actual traversal.
    cout << "Actual DFS: ";
    for (int paperID : dfsResult){
        cout << paperID << " ";
    }
    cout << endl;

    // Verify that DFS returns the expected paper IDs.
    assert(dfsResult == dfsExpected);
    cout << "DFS integration test passed" << endl;

    return 0;
}
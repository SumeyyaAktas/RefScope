#include "../traversal/traversal.hpp"
#include <iostream>
#include <cassert>
using namespace std;

int main(){
    // Create citation graph for testing.
    CitationGraph graph;

    // Run BFS starting at paper 0 with a maximum depth of 1.
    vector<int> result = bfs(graph, 0, 1);

    // Papers 0, 1, and 2 should be visited.
    vector<int> expected = {0, 1, 2};

    // Check whether BFS returned the expected order.
    assert(result == expected);

    cout << "BFS depth 1 test passed" << endl;

    // Test BFS with a maximum depth of 2.
    vector<int> result2 = bfs(graph, 0, 2);
    
    // At depth 2, papers 3 and 4 should also be visited.
    vector<int> expected2 = {0, 1, 2, 3, 4};

    // Check that BFS visits all five papers in the correct order.
    assert(result2 == expected2);

    cout << "BFS depth 2 test passed" << endl;

    // Test BFS with a source paper that does not exist.
    vector<int> result3 = bfs(graph, 99, 2);

    // An invalid source should return an empty vector.
    assert(result3.empty());

    cout << "BFS invalid source test passed" << endl;

    // Test BFS when the maximum depth is 0.
    vector<int> result4 = bfs(graph, 0, 0);

    // Only the source paper should be visited.
    vector<int> expected4 = {0};

    assert(result4 == expected4);

    cout << "BFS depth 0 test passed" << endl;

    // Test BFS with an invalid negative depth.
    vector<int> result5 = bfs(graph, 0, -1);

    // A negative depth should return an empty vector.
    assert(result5.empty());

    cout << "BFS negative depth test passed" << endl;
    
    return 0;
}
#include "../traversal/traversal.hpp"
#include <iostream>
#include <cassert>
using namespace std;

int main(){
    // Create a mock citation graph for testing.
    CitationGraph graph;

    // Test BFS searching for paper 4 from paper 0.
    TraversalResult result = bfsSearch(graph, 0, 4, 2, CitationDirection::References);

    // Verify that the target paper was found.
    assert(result.targetFound);

    cout << "BFS target search test passed" << endl;
    
    // Test BFS by following incoming citations.
    TraversalResult citedByResult = bfsSearch(graph, 4, 2, 1, CitationDirection::CitedBy);

    // Paper 2 cites paper 4, so the target should be found.
    assert(citedByResult.targetFound);

    cout << "BFS incoming citation test passed" << endl;

    // Test BFS using both citation directions.
    TraversalResult bothResult = bfsSearch(graph, 3, 2, 2, CitationDirection::Both);

    // Paper 2 should be reachable through paper 4.
    assert(bothResult.targetFound);

    cout << "BFS both directions test passed" << endl;

    // Test maximum queue size during BFS.
    TraversalResult queueResult = bfsSearch(graph, 0, -1, 2, CitationDirection::References);

    // The queue should hold at most two papers at once.
    assert(queueResult.maxFrontierSize == 2);

    cout << "BFS maximum queue size test passed" << endl;

    // Test a target that cannot be reached within the depth limit.
    TraversalResult unreachableResult = bfsSearch(graph, 0, 5, 2, CitationDirection::References);

    // Paper 5 requires three citation levels from paper 0.
    assert(!unreachableResult.targetFound);

    cout << "BFS unreachable target test passed" << endl;

    // Test an invalid starting paper.
    TraversalResult invalidSource = bfsSearch(graph, 99, 4, 2, CitationDirection::References);

    assert(invalidSource.visitedOrder.empty());
    assert(!invalidSource.targetFound);
    assert(invalidSource.maxFrontierSize == 0);

    cout << "BFS invalid source test passed" << endl;

    return 0;
}
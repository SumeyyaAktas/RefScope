#include "../traversal/traversal.hpp"
#include <iostream>
#include <cassert>
using namespace std;

int main(){
    // Create the mock citation graph for testing.
    CitationGraph graph;

    // Search for paper 5 starting from paper 0.
    TraversalResult result = dfsSearch(graph, 0, 5, 3, CitationDirection::References);

    // Verify that DFS found the target paper.
    assert(result.targetFound);

    cout << "DFS target search test passed" << endl;

    // Test DFS by following incoming citations.
    TraversalResult citedByResult = dfsSearch(graph, 4, 2, 1, CitationDirection::CitedBy);

    // Paper 2 cites paper 4, so the target should be found.
    assert(citedByResult.targetFound);

    cout << "DFS incoming citation test passed" << endl;

    // Test DFS using both citation directions.
    TraversalResult bothResult = dfsSearch(graph, 3, 2, 2, CitationDirection::Both);

    // Paper 2 should be reachable through paper 4.
    assert(bothResult.targetFound);

    cout << "DFS both directions test passed" << endl;

    // Test maximum stack size during DFS.
    TraversalResult stackResult = dfsSearch(graph, 0, -1, 2, CitationDirection::References);

    // The stack should hold at most two papers at once.
    assert(stackResult.maxFrontierSize == 2);

    cout << "DFS maximum stack size test passed" << endl;

    // Test a target that cannot be reached within the depth limit.
    TraversalResult unreachableResult = dfsSearch(
        graph, 0, 5, 2, CitationDirection::References
    );

    // Paper 5 requires at least three citation levels from paper 0.
    assert(!unreachableResult.targetFound);

    cout << "DFS unreachable target test passed" << endl;

    // Test an invalid starting paper.
    TraversalResult invalidSource = dfsSearch(graph, 99, 4, 2, CitationDirection::References);

    // An invalid source should return an empty result.
    assert(invalidSource.visitedOrder.empty());
    assert(!invalidSource.targetFound);
    assert(invalidSource.maxFrontierSize == 0);

    cout << "DFS invalid source test passed" << endl;
    
    // Test an invalid target paper.
    TraversalResult invalidTarget = dfsSearch(graph, 0, 99, 2, CitationDirection::References);

    // An invalid target should return an empty result.
    assert(invalidTarget.visitedOrder.empty());
    assert(!invalidTarget.targetFound);
    assert(invalidTarget.maxFrontierSize == 0);

    cout << "DFS invalid target test passed" << endl;

    // Test a negative maximum depth.
    TraversalResult negativeDepth = dfsSearch(graph, 0, 4, -1, CitationDirection::References);

    // A negative depth should return an empty result.
    assert(negativeDepth.visitedOrder.empty());
    assert(!negativeDepth.targetFound);
    assert(negativeDepth.maxFrontierSize == 0);

    cout << "DFS negative depth test passed" << endl;
    
    return 0;
}
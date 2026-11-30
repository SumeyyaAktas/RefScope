#ifndef TRAVERSAL_HPP
#define TRAVERSAL_HPP
#include "../citation_graph/citation_graph.hpp"
#include <vector>
#include <cstddef>
using namespace std;

// Determines which direction to explore the citation graph.
enum class CitationDirection {
    References, // Papers cited by the current paper.
    CitedBy,    // Papers that cite the current paper.
    Both        // Explore citations in both directions.
};

// Stores information about a BFS or DFS traversa.
struct TraversalResult {
    // Paper IDs in the order they were visited.
    vector<int> visitedOrder;

    // Whether the target paper was found.
    bool targetFound = false;

    // Largest number of entries held in the queue or stack
    size_t maxFrontierSize = 0;
};

/*
Performs Breadth-First Search on the citation graph.
Uses a queue to explore papers level by level.
graph is the citation network, source is the starting paper,
and maxDepth limits how many citation levels are explored.
Returns the paper IDs in the order they are visited.
*/
vector<int> bfs(const CitationGraph& graph, int source, int maxDepth);

/*
Performs Depth-First Search on the citation graph.
Uses a stack to explore one citation path before backtracking.
graph is the citation network, source is the starting paper,
and maxDepth limits how far the search can go from the source.
Returns the paper IDs in the order they are visited.
*/
vector<int> dfs(const CitationGraph& graph, int source, int maxDepth);

/*
Performs BFS with additional search options.
Can search for a target paper and explore different citation directions.
Returns traversal informatino, including the maximum queue size.
*/
TraversalResult bfsSearch(const CitationGraph& graph, int source, int target, int maxDepth, CitationDirection direction);

/*
Performs DFS with additional search options.
Can search for a target paper and explore different citation directions.
Returns traversal information, including maximum stack size.
*/
TraversalResult dfsSearch(const CitationGraph& graph, int source, int target, int maxDepth, CitationDirection direction);

#endif
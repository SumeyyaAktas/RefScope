#ifndef TRAVERSAL_HPP
#define TRAVERSAL_HPP
#include "../citation_graph/citation_graph.hpp"
#include <vector>
#include <cstddef>
using namespace std;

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

#endif
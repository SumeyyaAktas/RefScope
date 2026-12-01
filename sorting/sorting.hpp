#ifndef SORTING_HPP
#define SORTING_HPP
#include "../citation_graph/citation_graph.hpp"
#include <vector>
using namespace std;

// Sort paper IDs by publication year.
vector<int> sortByYear(const CitationGraph& graph, vector<int> paperIds);

// Sort paper IDs alphabetically by title.
vector<int> sortByTitle(const CitationGraph& graph, vector<int> paperIds);

// Sort paper IDs by citation count, from highest to lowest.
vector<int> sortByCitationCount(const CitationGraph& graph, vector<int> paperIds);

#endif
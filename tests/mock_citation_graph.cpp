#include "../citation_graph/citation_graph.hpp"
#include <vector>
using namespace std;

/* 
Checks whethere the paper ID exists in our test graph.
Our test graph only contains paper 0 through 4.
*/
bool CitationGraph::isValidPaper(int paperId) const{
    return paperId >= 0 && paperId < 6;
}

// Returns the paper referenced by each paper in the test graph.
const vector<int>& CitationGraph::references(int paperId) const{
    static const vector<vector<int>> testReferences = {
        {1, 2},  // Paper 0 references papers 1 and 2
        {3},     // Paper 1 references paper 3
        {4},     // Paper 2 references paper 4
        {4},     // Paper 3 references paper 4
        {5},     // Paper 4 references paper 5
        {}       // Paper 5 references no papers.
    };
    return testReferences.at(paperId);
}

// Returns the papers that cite the given paper in our test graph.
const vector<int>& CitationGraph::citedBy(int paperId) const{
    static const vector<vector<int>> testCitedBy = {
        {},       // Paper 0 is not cited by any paper.
        {0},      // Paper 1 is cited by paper 0.
        {0},      // Paper 2 is cited by paper 0.
        {1},      // Paper 3 is cited by paper 1.
        {2, 3},   // Paper 4 is cited by papers 2 and 3.
        {4}       // Paper 5 is cited by paper 4.
    };

    return testCitedBy.at(paperId);
}
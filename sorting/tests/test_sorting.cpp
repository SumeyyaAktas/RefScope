#include "../sorting.hpp"
#include <cassert>
#include <iostream>
using namespace std;

int main() {
    // Create a citation graph for testing.
    CitationGraph graph;
    // Store any errors that occur while loading the dataset.
    string error;

    // Load the test dataset and verify that loading succeeds.
    bool loaded = graph.load("traversal/tests/fixtures", error);
    assert(loaded);

    // Create a list of paper IDs to sort.
    vector<int> paperIds = {5, 4, 3, 2, 1, 0};

    // Sort the papers by publication year.
    vector<int> sortedIds = sortByYear(graph, paperIds);

    // Check that each paper is at least as recent as the previous paper.
    for (int i = 1; i < static_cast<int>(sortedIds.size()); i++) {

        int previousYear = graph.paper(sortedIds[i - 1]).year;
        int currentYear = graph.paper(sortedIds[i]).year;

        assert(previousYear <= currentYear);
    }

    cout << "Sort by year test passed" << endl;

    // Sort the papers alphabetically by title.
    vector<int> sortedTitles = sortByTitle(graph, paperIds);

    // Check that the paper titles are in alphabetical order.
    for (int i = 1; i < static_cast<int>(sortedTitles.size()); i++) {

        string previousTitle = graph.paper(sortedTitles[i - 1]).title;
        string currentTitle = graph.paper(sortedTitles[i]).title;

        assert(previousTitle <= currentTitle);
    }

    cout << "Sort by title test passed" << endl;

    // Sort the papers by citation count, from highest to lowest.
    vector<int> sortedCitations = sortByCitationCount(graph, paperIds);

    // Check that citation counts are sorted from highest to lowest.
    for (int i = 1; i < static_cast<int>(sortedCitations.size()); i++) {

        size_t previousCount = graph.citedBy(sortedCitations[i - 1]).size();
        size_t currentCount = graph.citedBy(sortedCitations[i]).size();

        assert(previousCount >= currentCount);
    }

    cout << "Sort by citation count test passed" << endl;

    // Test sorting an empty list of papers.
    vector<int> emptyIds;

    assert(sortByYear(graph, emptyIds).empty());
    assert(sortByTitle(graph, emptyIds).empty());
    assert(sortByCitationCount(graph, emptyIds).empty());

    cout << "Empty vector sorting tests passed" << endl;

    // Test sorting a list containing only one paper.
    vector<int> singlePaper = {3};

    assert(sortByYear(graph, singlePaper) == singlePaper);
    assert(sortByTitle(graph, singlePaper) == singlePaper);
    assert(sortByCitationCount(graph, singlePaper) == singlePaper);

    cout << "Single paper sorting tests passed" << endl;

    // Create a separate graph for testing duplicate publication years.
    CitationGraph duplicateYearGraph;
    
    // Load the dataset containing duplicate publication years.
    bool duplicateLoaded = duplicateYearGraph.load("sorting/tests/sorting_test_fixtures", error);

    assert(duplicateLoaded);

    // Create an unsorted list of papers with duplicate publication years.
    vector<int> duplicateYearIds = {5, 4, 3, 2, 1, 0};

    // Sort the papers by publication year.
    vector<int> sortedDuplicateYears = sortByYear(duplicateYearGraph, duplicateYearIds);

    // Verify that papers are sorted by year and equal years keep their original order.
    vector<int> expectedOrder = {2, 0, 3, 4, 1, 5};

    assert(sortedDuplicateYears == expectedOrder);

    cout << "Duplicate publication year test passed" << endl;

    // Sort papers with duplicate citation counts.
    vector<int> sortedDuplicateCitations = sortByCitationCount(duplicateYearGraph, duplicateYearIds);

    // Verify citation counts are sorted and equal counts preserve their order.
    vector<int> expectedCitationOrder = {4, 5, 3, 2, 1, 0};

    assert(sortedDuplicateCitations == expectedCitationOrder);

    cout << "Duplicate citation count test passed" << endl;

    return 0;
}
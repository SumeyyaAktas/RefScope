#include "sorting.hpp"
using namespace std;

// Sort papers by their publication year.
vector<int> sortByYear(const CitationGraph& graph, vector<int> paperIds) {
    // Start at the second paper and compare it with earlier papers.
    for (int i = 1; i < static_cast<int>(paperIds.size()); i++) {
        // Store the current paper ID before moving other papers.
        int key = paperIds[i];
        
        // Start comparing with the paper immediately before the current one.
        int j = i - 1;

        // Get the publication year of the current paper.
        int keyYear = graph.paper(key).year;
        
        // Move backward while earlier papers have later publication years.
        while (j >= 0 && graph.paper(paperIds[j]).year > keyYear) {
            // Move the earlier paper one position to the right.
            paperIds[j + 1] = paperIds[j]; 
            // Move backward to check the next paper.
            j--;
        }
        
        // Insert the current paper into its correct position.
        paperIds[j + 1] = key;
    }
    
    return paperIds;
}

// Sort paper IDs alphabetically by title.
vector<int> sortByTitle(const CitationGraph& graph, vector<int> paperIds) {
    // Start at the second paper and examine each title.
    for (int i = 1; i < static_cast<int>(paperIds.size()); i++) {
        // Store the current paper ID before moving other papers.
        int key = paperIds[i];
        
        // Get the title of the current paper.
        string keyTitle = graph.paper(key).title;
        
        // Start comparing with the paper immediately before the current one.
        int j = i - 1;

        // Move backward while earlier paper titles come after the current title.
        while (j >= 0 && graph.paper(paperIds[j]).title > keyTitle) {
            // Move the earlier paper one position to the right.
            paperIds[j + 1] = paperIds[j];

            // Move backward to check the next paper.
            j--;
        }

        // Insert the current paper into its correct alphabetical position.
        paperIds[j + 1] = key;
    }
    
    return paperIds;
}

// Sort paper IDs by citation count, from highest to lowest.
vector<int> sortByCitationCount(const CitationGraph& graph, vector<int> paperIds) {
    // Start at the second paper and examine each citation count.
    for (int i = 1; i < static_cast<int>(paperIds.size()); i++) {
        // Store the current paper ID before moving other papers.
        int key = paperIds[i];

        // Get the number of papers that cite the current paper.
        size_t keyCount = graph.citedBy(key).size();

        // Start comparing with the paper immediately before the current one.
        int j = i - 1;

        // Move backward while earlier papers have fewer citations.
        while (j >= 0 && graph.citedBy(paperIds[j]).size() < keyCount) {
            // Move the earlier paper one position to the right.
            paperIds[j + 1] = paperIds[j];

            // Move backward to check the next paper.
            j--;
        }

        // Insert the current paper into its correct position.
        paperIds[j + 1] = key;
    }
    
    return paperIds;
}
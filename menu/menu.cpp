#include <iostream>
#include <string>
#include <chrono>
#include <limits>
#include <iomanip>
#include <vector>
#include "../sorting/sorting.hpp"
#include "../traversal/traversal.hpp"
#include "../citation_graph/citation_graph.hpp"
#include "menu.hpp"
using namespace std;


//helpers!

//validate integer was input by user
int cinVal() {
    int userinput;
    cin >> userinput;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid integer: ";
        cin >> userinput;
    }
    return userinput;
}

void compare(CitationGraph& graph) {
    int source = 0;
    int target = 0;
    int maxDepth = 0;

    cout << "========== COMPARE BFS & DFS PERFORMANCE ==========" << endl << endl;
    cout << "Enter source paper identifier: ";
    source = cinVal();
    while (!graph.isValidPaper(source)) {
        cout << "Invalid paper identifier" << endl;
        cout << "Enter source paper identifier: ";
        source = cinVal();
    }

    cout << "Enter target paper identifier: ";
    target = cinVal();
    while (!graph.isValidPaper(target)) {
        cout << "Invalid paper identifier" << endl;
        cout << "Enter target paper identifier: ";
        target = cinVal();
    }

    cout << "Enter maximum search depth: ";
    maxDepth = cinVal();
    while (maxDepth < 0) {
        cout << "Invalid depth" << endl;
        cout << "Enter maximum search depth: ";
        maxDepth = cinVal();
    }

    //BREADTH FIRST SEARCH
    auto bfsStart = chrono::steady_clock::now();

    TraversalResult bfsResult = bfsSearch(graph, source, target, maxDepth, CitationDirection::References);
    auto bfsEnd = chrono::steady_clock::now();
    double bfsTime = chrono::duration<double, milli>(bfsEnd - bfsStart).count();

    cout << "--- BFS ---" << endl;
    cout << "Nodes visited: " << bfsResult.visitedOrder.size() << endl;
    cout << "Execution time: " << fixed << setprecision(2) << bfsTime << " ms" << endl;
    cout << "Maximum queue size: " << bfsResult.maxFrontierSize << endl;
    cout << "Target found: " << (bfsResult.targetFound ? "Yes" : "No") << endl;


    //DEPTH FIRST SEARCH
    auto dfsStart = chrono::steady_clock::now();

    TraversalResult dfsResult = dfsSearch(graph, source, target, maxDepth, CitationDirection::References);

    auto dfsEnd = chrono::steady_clock::now();

    double dfsTime = chrono::duration<double, milli>(dfsEnd - dfsStart).count();
    cout << endl;
    cout << "--- DFS ---" << endl;
    cout << "Nodes visited: " << dfsResult.visitedOrder.size() << endl;
    cout << "Execution time: " << fixed << setprecision(2) << dfsTime << " ms" << endl;
    cout << "Maximum stack size: " << dfsResult.maxFrontierSize << endl;
    cout << "Target found: " << (dfsResult.targetFound ? "Yes" : "No") << endl;
}

void explore(CitationGraph& graph) {
    int paperId = 0;
    int algorithm = 0;
    int direction = 0;
    int maxDepth = 0;
    int sortChoice = 0;
    cout << endl << "==================== EXPLORE PAPER CONNECTIONS ====================" << endl;
    cout << endl;
    //paperid 
    cout << "Enter paper identifier: ";
    paperId = cinVal();
    while (!graph.isValidPaper(paperId)) {
        cout << "Invalid paper identifier" << endl;
        cout << "Enter paper identifier: ";
        paperId = cinVal();
    }

    //algorithm
    cout << endl;
    cout << "Choose algorithm: " << endl << endl << "[1] BFS " << endl << "[2] DFS " << endl << endl << "Enter option: ";
    algorithm = cinVal();

    while (algorithm < 1 || algorithm > 2) {
        cout << "Invalid selection" << endl;
        cout << "Choose algorithm: " << endl << "[1] BFS " << endl << "[2] DFS " << endl << "Enter option: ";
        algorithm = cinVal();
    }

    //direction
    cout << endl;
    cout << "Show: " << endl << endl;
    cout << "[1] Papers referenced by this paper" << endl << "[2] Papers citing this paper" << endl << "[3] Both" << endl << endl;
    cout << "Enter option: ";
    direction = cinVal();

    while (direction < 1 || direction > 3) {
        cout << "Invalid selection" << endl;
        cout << "[1] Papers referenced by this paper" << endl << "[2] Papers citing this paper" << endl << "[3] Both" << endl;
        cout << "Enter option: ";
        direction = cinVal();
    }

    //maxdepth
    cout << endl;
    cout << "Enter maximum search depth: ";
    maxDepth = cinVal();
    while (maxDepth < 0) {
        cout << "Invalid depth" << endl;
        cout << "Enter maximum search depth: ";
        maxDepth = cinVal();

    }

    //sortchoice
    cout << endl;
    cout << "Sort by:" << endl << endl;
    cout << "[1] Year (oldest first)" << endl << "[2] Title (A-Z)" << endl << "[3] Times referenced (most first)" << endl << endl;
    cout << "Enter option: ";
    sortChoice = cinVal();
    while (sortChoice < 1 || sortChoice > 3) {
        cout << "Invalid selection" << endl;
        cout << "[1] Year (oldest first)" << endl << "[2] Title (A-Z)" << endl << "[3] Times referenced (most first)" << endl << endl;
        cout << "Enter option: ";
        sortChoice = cinVal();
    }



    CitationDirection searchDirection;
    if (direction == 1) {
        searchDirection = CitationDirection::References;
    }
    else if (direction == 2) {
        searchDirection = CitationDirection::CitedBy;
    }
    else {
        searchDirection = CitationDirection::Both;
    }


    TraversalResult searchResult;
    //time starts 
    auto searchStart = chrono::steady_clock::now();

    if (algorithm == 1) {
        searchResult = bfsSearch(graph, paperId, -1, maxDepth, searchDirection);
    }

    else {
        searchResult = dfsSearch(graph, paperId, -1, maxDepth, searchDirection);
    }

    auto searchEnd = chrono::steady_clock::now();
    //time ends 
    double searchTime = chrono::duration<double, milli>(searchEnd - searchStart).count();

    //display results 

    cout << endl;
    cout << "========================== SEARCH RESULTS ==========================" << endl << endl;
    cout << "Selected paper: " << paperId << " (" << graph.paper(paperId).year << ") " << graph.paper(paperId).title << endl;
    cout << endl;

    cout << ((algorithm == 1) ? "--- BFS ---" : "--- DFS ---") << endl << endl;
    cout << "Nodes visited: " << searchResult.visitedOrder.size() << endl;
    cout << "Execution time: " << fixed << setprecision(2) << searchTime << " ms" << endl;
    cout << "Maximum " << ((algorithm == 1) ? "queue" : "stack") << " size: " << searchResult.maxFrontierSize << endl;
    cout << endl;

    vector<int> connectedPapers = searchResult.visitedOrder;

    if (!connectedPapers.empty()) {
        connectedPapers.erase(connectedPapers.begin());
    }

    cout << "Connected papers: " << connectedPapers.size() << endl << endl;

    if (sortChoice == 1) {

        connectedPapers = sortByYear(graph, connectedPapers);
    }
    else if (sortChoice == 2) {
        connectedPapers = sortByTitle(graph, connectedPapers);
    }
    else {
        connectedPapers = sortByCitationCount(graph, connectedPapers);
    }

    //TABLE HEADINGS!
    cout << left << setw(10) << "ID"
        << setw(8) << "Year"
        << setw(10) << "Links"
        << setw(12) << "Cited by"
        << "Title" << endl;


    for (int i = 0; i < connectedPapers.size() && i < 20; i++) {
        int id = connectedPapers[i];

        cout << left << setw(10) << id
            << setw(8) << graph.paper(id).year
            << setw(10) << graph.references(id).size()
            << setw(12) << graph.citedBy(id).size()
            << graph.paper(id).title << endl << endl;
    }
    cout << "===============================================================" << endl;
}





void menu(CitationGraph& graph) {
    int userSelection = 0;
    while (userSelection != 3) {
        //menu display
        cout << endl;
        cout << "===========================MAIN MENU===========================" << endl;
        cout << endl;
        cout << "[1] Compare BFS & DFS performance" << endl;
        cout << "[2] Explore & trace specific paper connections" << endl;
        cout << "[3] Exit" << endl;
        cout << endl;
        cout << "Enter option: ";
        userSelection = cinVal();
        cout << endl;

        switch (userSelection) {

        case 1:
            compare(graph);
            break;

        case 2:
            explore(graph);
            break;

        case 3:
            cout << "Exiting program.";
            break;

        default:
            cout << "Invalid selection. Please try again." << endl;
            cout << endl;
            break;
        }


    }



}

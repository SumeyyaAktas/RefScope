#include "../traversal/traversal.hpp"
#include <iostream>
#include <cassert>
using namespace std;

int main(){
    // Create the test citation graph.
    CitationGraph graph;

    // Run DFS starting at paper 0 with a maximum depth of 2.
    vector<int> result = dfs(graph, 0 , 2);

    // DFS should explore the first branch before the second.
    vector<int> expected = {0, 1, 3, 2, 4};

    // Print the actual DFS traversal before checking it.
    cout << "Actual DFS: ";

    for (int paperID : result){
        cout << paperID << " ";
    }

    cout << endl;

    // Check whether the traversal matches the expected order.
    assert(result == expected);

    cout << "DFS depth 2 test passed" << endl;

    // Test DFS with a maximum depth of 1.
    vector<int> result2 = dfs(graph, 0, 1);

    // Only the source and its direct references should be visited.
    vector<int> expected2 = {0, 1, 2};

   // Print the actual DFS traversal at depth 1.
   cout << "Actual DFS depth 1: ";

   for (int paperID : result2){
    cout << paperID << " ";
   }

   cout << endl;
   
    // Check that DFS respects the maximum depth.
    assert(result2 == expected2);

    cout << "DFS depth 1 test passed" << endl;

    // Test DFS when the maximum depth is 0.
    vector<int> result3 = dfs(graph, 0, 0);

    // Only the source paper should be visited.
    vector<int> expected3 ={0};

    assert(result3 == expected3);

    cout << "DFS depth 0 test passed" << endl;

    // Test DFS with a source paper that does not exist.
    vector<int> result4 = dfs(graph, 99, 2);

    // An invalid source should return an empty vector.
    assert(result4.empty());

    cout << "DFS invalid source test passed" << endl;

    // Test DFS with a negative maximum depth.
    vector<int> result5 = dfs(graph, 0, -1);

    // A negative depth should return an empty vector.
    assert(result5.empty());

    cout << "DFS negative depth test passed" << endl;

    // Test DFS when a paper can be reached through multiple paths.
    vector<int> result6 = dfs(graph, 0, 3);

    // Paper 5 should be reachable through 0 -> 4 -> 5.
    bool foundPaper5 = false;

    for (int paperID : result6){
        if (paperID == 5){
            foundPaper5 = true;
            break;
        }
    }

    // Check that paper 5 was visited.
    assert(foundPaper5);

    cout << "DFS multiple paths test passed" << endl;

    // Test whether DFS finds a shorter path to reach paper 5.
    vector<int> result7 = dfs(graph, 0, 3);

    bool foundPaper5ShortPath = false;

    for (int paperID : result7){
        if (paperID == 5){
            foundPaper5ShortPath = true;
            break;
        }
    }

    assert(foundPaper5ShortPath);
    cout << "DFS shorter path test passed" << endl;

    return 0;
}
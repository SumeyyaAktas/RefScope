#include "traversal.hpp"
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <utility>
using namespace std;

/*
Performs BFS on the citation graph.
Explores papers level by level up to the maximum depth.
Returns the paper IDs in the order they were visited.
*/
vector<int> bfs(const CitationGraph& graph, int source, int maxDepth){
    // Stores the order in which papers are visited.
    vector<int> visitedOrder;
    // Queue stores each paper ID and its distance from the source.
    queue<pair<int, int>> q;
    // Keeps track of visited papers to avoid duplicates and cycles.
    unordered_set<int> visited;
    
    // Check that the source paper exists and the depth is valid.
    if (!graph.isValidPaper(source) || maxDepth < 0){
        return visitedOrder;
    }

    // Add the starting paper to the queue at depth 0.
    q.push({source, 0});

    // Mark the starting paper as visited to avoid revisiting it.
    visited.insert(source);
    while (!q.empty()){
        // Get the next paper and its depth from the queue.
        pair<int, int> current = q.front();
        q.pop();

        int paperID = current.first;
        int depth = current.second;

        // Record the paper in the order it was visited.
        visitedOrder.push_back(paperID);

        // Do not explore more papers if the maximum depth is reached.
        if (depth >= maxDepth){
            continue;
        }

        // Go through each paper referenced by the current paper.
        for (int neighbor : graph.references(paperID)){
            //Only add papers that have not been visited.
            if (visited.find(neighbor) == visited.end()){
                visited.insert(neighbor);
                q.push({neighbor, depth + 1});
            }
        }
    }
    return visitedOrder;
}

/*
Performs DFS on the citation graph.
Explores one citation path as deeply as possible before backtracking.
Returns the paper IDs in the order they were visited.
*/
vector<int> dfs(const CitationGraph& graph, int source, int maxDepth){
    // Stores the order in which papers are visited.
    vector<int> visitedOrder;
    // Stack stores each paper ID and its depth from the source.
    stack<pair<int, int>> s;
    // Keeps track of visited papers to avoid duplicates and cycles.
    unordered_set<int> visited;
    // Stores the smallest depth found for each paper.
    unordered_map<int, int> bestDepth;

    // Check that the source paper exists and the depth is valid.
    if (!graph.isValidPaper(source) || maxDepth < 0){
        return visitedOrder;
    }

    // Add the starting paper to the stack at the depth 0.
    s.push({source, 0});

    // The source paper starts at depth 0.
    bestDepth[source] = 0;

    // Continue exploring while there are papers in the stack.
    while (!s.empty()){
        // Get the next paper and its depth from the stack.
        pair<int, int> current = s.top();
        s.pop();

        int paperID = current.first;
        int depth = current.second;

        // Skip this entry if a shorter path was already found.
        if (depth > bestDepth[paperID]){
            continue;
        }

        // Only record the paper the first time it was visited.
        if (visited.find(paperID) == visited.end()){
            visited.insert(paperID);
            visitedOrder.push_back(paperID);
        }

        // Stop exploring neighbors when the maximum depth is reached.
        if (depth >= maxDepth){
            continue;
        }

       // Get the current paper's references.
       const vector<int>& neighbors = graph.references(paperID);

       // Store each neighbor only once, keeping the original order.
       vector<int> uniqueNeighbors;
       unordered_set<int> seenNeighbors;

       for (int neighbor : neighbors){
        if (seenNeighbors.insert(neighbor).second){
            uniqueNeighbors.push_back(neighbor);
       }
    }

    // Processes neighbors in reverse order so the first reference is explored first.
    for (auto it = uniqueNeighbors.rbegin(); it != uniqueNeighbors.rend(); ++it){

        int neighbor = *it;
        
        // Calculate the neighbor's depth from the source.
        int nextDepth = depth + 1;

        // Check whether this paper has been discovered before.
        auto found = bestDepth.find(neighbor);

        // Add the paper if it is new or reached through a shorter path.
        if (found == bestDepth.end() || nextDepth < found->second){
            bestDepth[neighbor] = nextDepth;
            s.push({neighbor, nextDepth});
        }
       }
    }
    return visitedOrder;
}
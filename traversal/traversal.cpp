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

/*
Perform BFS with target search and citation direction options.
Also tracks the maximum queue size.
*/
TraversalResult bfsSearch(const CitationGraph& graph, int source, int target, int maxDepth, CitationDirection direction){
    // Stores the results of the search.
    TraversalResult result;

    // Queue stores each paper ID and its depth.
    queue<pair<int, int>> q;

    // Tracks visited papers to avoid duplicates and cycles.
    unordered_set<int> visited;

    // Check that the starting paper exists and the depth is valid.
    if (!graph.isValidPaper(source) || maxDepth < 0){
        return result;
    }

    // Check that the target exists, unless -1 means no target.
    if (target != -1 && !graph.isValidPaper(target)){
        return result;
    }

    // Add the starting paper to the queue at depth 0.
    q.push({source, 0});

    // Mark the starting paper as visited.
    visited.insert(source);

    // The queue initially contains one paper.
    result.maxFrontierSize = q.size();

    // Continue searching while there are papers in the queue.
    while (!q.empty()){
        // Get the next paper and its depth
        pair<int, int> current = q.front();
        q.pop();

        int paperID = current.first;
        int depth = current.second;

        // Record the paper in the visitation order.
        result.visitedOrder.push_back(paperID);

        // Check whether we found the target paper.
        if (paperID == target){
            result.targetFound = true;
            break;
        }

        // Do not explore beyond the maximum depth.
        if (depth >= maxDepth){
            continue;
        }

        // Explore papers referenced by the current paper.
        if (direction == CitationDirection::References || direction == CitationDirection:: Both){
            for (int neighbor : graph.references(paperID)){
                // Only add papers that have not been visited.
                if (visited.insert(neighbor).second){
                    q.push({neighbor, depth + 1});
                    // Update the largest queue size reached during traversal.
                    if (q.size() > result.maxFrontierSize){
                        result.maxFrontierSize = q.size();
                    }
                }
            }
        }

        // Explore papers that cite the current paper.
        if (direction == CitationDirection::CitedBy || direction == CitationDirection::Both){
            for (int neighbor : graph.citedBy(paperID)){
                // Only add papers that have not been visited.
                if (visited.insert(neighbor).second){
                    q.push({neighbor, depth + 1});

                    // Update the maximum queue size.
                    if (q.size() > result.maxFrontierSize){
                        result.maxFrontierSize = q.size();
                    }
                }
            }
        }
    }

    return result;
}

/*
Performs DFS with target search and citation direction options.
Also tracks the maximum stack size.
*/
TraversalResult dfsSearch(const CitationGraph& graph, int source, int target, int maxDepth, CitationDirection direction){
    // Stores the results of the search.
    TraversalResult result;

    // Stack stores each paper ID and its depth.
    stack<pair<int, int>> s;

    // Tracks visited papers to avoid duplicates.
    unordered_set<int> visited;

    // Stores the shortest discovered depth for each paper.
    unordered_map<int, int> bestDepth;

    // Check that the starting paper exists and the depth is valid.
    if (!graph.isValidPaper(source) || maxDepth < 0){
        return result;
    }

    // Check that the target exists, unless -1 means no target.
    if (target != -1 && !graph.isValidPaper(target)){
        return result;
    }

    // Add the starting paper to the stack at depth 0.
    s.push({source, 0});

    // Record the starting paper's depth.
    bestDepth[source] = 0;

    // The stack initially contains one paper.
    result.maxFrontierSize = s.size();
    
    // Continue searching while there are papers in the stack.
    while (!s.empty()){
        // Get the next paper and its depth.
        pair<int, int> current = s.top();
        s.pop();

        int paperID = current.first;
        int depth = current.second;

        // Skip entries if a shorter path was already discovered.
        if (depth > bestDepth[paperID]){
            continue;
        }

        // Record the paper only the first time it is visited.
        if (visited.insert(paperID).second){
            result.visitedOrder.push_back(paperID);
        }

        // Check whether the target paper was found.
        if (paperID == target){
            result.targetFound = true;
            break;
        }

        // Do not explore beyond the maximum depth.
        if (depth >= maxDepth){
            continue;
        }

        // Stores the neighboring papers to explore.
        vector<int> neighbors;

        // Collect papers referenced by the current paper.
        if (direction == CitationDirection::References || direction == CitationDirection::Both){
            const vector<int>& refs = graph.references(paperID);

            for (int neighbor : refs){
                neighbors.push_back(neighbor);
            }
        }

        // Collect papers that cite the current paper.
        if (direction == CitationDirection::CitedBy || direction == CitationDirection::Both){
            const vector<int>& citingPapers = graph.citedBy(paperID);

            for (int neighbor : citingPapers){
                neighbors.push_back(neighbor);
            }
        }

        // Remove duplicate neighbors while keeping their original order.
        vector<int> uniqueNeighbors;
        unordered_set<int> seenNeighbors;

        for (int neighbor : neighbors){
            if (seenNeighbors.insert(neighbor).second){
                uniqueNeighbors.push_back(neighbor);
            }
        }

        // Push neighbors in reverse so the first neighbor is explored first.
        for (auto it = uniqueNeighbors.rbegin(); it != uniqueNeighbors.rend(); ++it){
            int neighbor = *it;
            int nextDepth = depth + 1;

            // Check whether this paper has been discovered before.
            auto found = bestDepth.find(neighbor);

            // Add the paper if it is new or reached through a shorter path.
            if (found == bestDepth.end() || nextDepth < found->second){
                bestDepth[neighbor] = nextDepth;
                s.push({neighbor, nextDepth});

                // Update the maximum stack size.
                if (s.size() > result.maxFrontierSize){
                    result.maxFrontierSize = s.size();
                }
            }
        }
    }

    return result;
}
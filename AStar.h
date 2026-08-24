#ifndef ASTAR_H
#define ASTAR_H

#include "Graph.h"
#include "MinHeap.h"
#include <vector>
#include <cmath>
#include <limits>
using namespace std;

// Result structure for A-Star algorithm
struct AStarResult {
    vector<double> gScore;     // gScore[i] = actual cost from start to node i
    vector<double> fScore;     // fScore[i] = gScore[i] + heuristic to goal
    vector<int> parents;       // parents[i] = parent of node i in path
    bool pathExists;           // Does a path exist to destination?
    int maxNodeId;            // Maximum node ID in result
    
    AStarResult(int maxId) : maxNodeId(maxId) {
        gScore.resize(maxId + 1);
        fScore.resize(maxId + 1);
        parents.resize(maxId + 1);
        pathExists = false;
    }
};

// A-Star class - Find shortest path with heuristic
class AStar {
private:
    CityGraph& graph;  // Reference to the city graph
    
    // Calculate heuristic (straight-line distance between two nodes)
    double heuristic(int nodeA, int nodeB);
    
public:
    // Constructor
    AStar(CityGraph& g);
    
    // Find shortest path from source to destination using A-star
    AStarResult findPath(int sourceNode, int destNode);
    
    // Reconstruct path from source to destination using parent array
    vector<int> reconstructPath(int destNode, const vector<int>& parents);
    
    // Calculate total distance of a path
    double calculatePathDistance(const vector<int>& path);
    
    // Calculate total time of a path
    double calculatePathTime(const vector<int>& path);
};

#endif // ASTAR_H
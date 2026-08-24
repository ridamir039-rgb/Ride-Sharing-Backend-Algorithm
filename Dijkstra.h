#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Graph.h"
#include "MinHeap.h"
#include <vector>
#include <limits>
using namespace std;

// Result structure for Dijkstra's algorithm
struct DijkstraResult {
    vector<double> distances;  // distances[i] = shortest distance to node i
    vector<int> parents;       // parents[i] = parent of node i in shortest path
    bool pathExists;           // Does a path exist to destination?
    int maxNodeId;            // Maximum node ID in result
    
    DijkstraResult(int maxId) : maxNodeId(maxId) {
        distances.resize(maxId + 1);  // +1 because IDs start at 0
        parents.resize(maxId + 1);
        pathExists = false;
    }
};

// Dijkstra class - Find shortest paths in graph
class Dijkstra {
private:
    CityGraph& graph;  // Reference to the city graph
    
public:
    // Constructor
    Dijkstra(CityGraph& g);
    
    // Find shortest path from source to all other nodes (by time)
    DijkstraResult findShortestPaths(int sourceNode);
    
    // Find shortest path from source to specific destination
    DijkstraResult findPath(int sourceNode, int destNode);
    
    // Reconstruct path from source to destination using parent array
    vector<int> reconstructPath(int destNode, const vector<int>& parents);
    
    // Find nearest accessible node to a given node (useful for drivers/riders)
    int findNearestNode(int sourceNode, const vector<int>& targetNodes);
    
    // Calculate total distance of a path
    double calculatePathDistance(const vector<int>& path);
    
    // Calculate total time of a path
    double calculatePathTime(const vector<int>& path);
};

#endif // DIJKSTRA_H
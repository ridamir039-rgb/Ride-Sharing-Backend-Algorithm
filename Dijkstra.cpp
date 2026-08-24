#include <iostream>
#include <vector>
#include <limits>
#include "Graph.h"
#include "Dijkstra.h"
#include "MinHeap.h"
using namespace std;

const double INF = numeric_limits<double>::max();

// Constructor
Dijkstra::Dijkstra(CityGraph& g) : graph(g) {
}

// Find shortest paths from source to all nodes (using time as weight)
DijkstraResult Dijkstra::findShortestPaths(int sourceNode) {
    // Get maximum node ID from graph for proper array size
    int maxId = graph.getMaxNodeId();
    
    // Initialize result with correct size
    DijkstraResult result(maxId);
    
    // Set all distances to infinity
    for (int i = 0; i <= maxId; i++) {
        result.distances[i] = INF;
        result.parents[i] = -1;  // No parent yet
    }
    
    // Distance to source is 0
    result.distances[sourceNode] = 0.0;
    
    // Create min heap for priority queue
    MinHeap<int> pq;
    pq.insert(0.0, sourceNode);
    
    // Process nodes in order of distance
    while (!pq.empty()) {
        // Get node with minimum distance
        HeapNode<int> current = pq.extractMin();
        int currentNode = current.data;
        double currentDist = current.priority;
        
        // Skip if we found a better path already
        if (currentDist > result.distances[currentNode]) {
            continue;
        }
        
        // Check if node exists and is accessible
        if (!graph.hasNode(currentNode)) {
            continue;
        }
        
        // Get all neighbors
        LinkedList<Edge>& neighbors = graph.getNeighbors(currentNode);
        
        // Check each neighbor
        for (const Edge& edge : neighbors) {
            int neighborNode = edge.to;
            double edgeTime = edge.time;
            
            // Calculate new distance through current node
            double newDist = result.distances[currentNode] + edgeTime;
            
            // If we found a shorter path, update it
            if (newDist < result.distances[neighborNode]) {
                result.distances[neighborNode] = newDist;
                result.parents[neighborNode] = currentNode;
                
                // Add to priority queue
                pq.insert(newDist, neighborNode);
            }
        }
    }
    
    return result;
}

// Find shortest path from source to specific destination
DijkstraResult Dijkstra::findPath(int sourceNode, int destNode) {
    // Run Dijkstra from source
    DijkstraResult result = findShortestPaths(sourceNode);
    
    // Check if path exists
    if (result.distances[destNode] < INF) {
        result.pathExists = true;
    } else {
        result.pathExists = false;
    }
    
    return result;
}

// Reconstruct path from source to destination
vector<int> Dijkstra::reconstructPath(int destNode, const vector<int>& parents) {
    vector<int> path;
    
    // Check if destination is valid
    if (destNode < 0 || destNode >= (int)parents.size()) {
        return path;  // Return empty path - invalid node
    }
    
    // Check if destination is reachable
    if (parents[destNode] == -1 && destNode != 0) {
        return path;  // Return empty path (no path exists)
    }
    
    // Backtrack from destination to source
    int current = destNode;
    while (current != -1) {
        path.push_back(current);
        // Check bounds before accessing
        if (current < 0 || current >= (int)parents.size()) {
            break;  // Safeguard against out-of-bounds
        }
        current = parents[current];
    }
    
    // Reverse path (was destination to source, now source to destination)
    vector<int> reversedPath;
    for (int i = path.size() - 1; i >= 0; i--) {
        reversedPath.push_back(path[i]);
    }
    
    return reversedPath;
}

// Find nearest node from source to any of the target nodes
int Dijkstra::findNearestNode(int sourceNode, const vector<int>& targetNodes) {
    // Run Dijkstra from source
    DijkstraResult result = findShortestPaths(sourceNode);
    
    // Find target node with minimum distance
    int nearestNode = -1;
    double minDistance = INF;
    
    for (int i = 0; i < targetNodes.size(); i++) {
        int targetNode = targetNodes[i];
        
        if (result.distances[targetNode] < minDistance) {
            minDistance = result.distances[targetNode];
            nearestNode = targetNode;
        }
    }
    
    return nearestNode;
}

// Calculate total distance of a path
double Dijkstra::calculatePathDistance(const vector<int>& path) {
    double totalDistance = 0.0;

    // If path has fewer than 2 nodes, there is no travel segment
    if (path.size() < 2) {
        return 0.0;
    }
    
    // Sum up distances between consecutive nodes
    for (int i = 0; i < path.size() - 1; i++) {
        int from = path[i];
        int to = path[i + 1];
        
        // Find the edge between these nodes
        LinkedList<Edge>& neighbors = graph.getNeighbors(from);
        
        for (const Edge& edge : neighbors) {
            if (edge.to == to) {
                totalDistance += edge.distance;
                break;
            }
        }
    }
    
    return totalDistance;
}

// Calculate total time of a path
double Dijkstra::calculatePathTime(const vector<int>& path) {
    double totalTime = 0.0;

    // If path has fewer than 2 nodes, there is no travel segment
    if (path.size() < 2) {
        return 0.0;
    }
    
    // Sum up time between consecutive nodes
    for (int i = 0; i < path.size() - 1; i++) {
        int from = path[i];
        int to = path[i + 1];
        
        // Find the edge between these nodes
        LinkedList<Edge>& neighbors = graph.getNeighbors(from);
        
        for (const Edge& edge : neighbors) {
            if (edge.to == to) {
                totalTime += edge.time;
                break;
            }
        }
    }
    
    return totalTime;
}

#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include "Graph.h"
#include "AStar.h"
#include "MinHeap.h"
using namespace std;

const double INF = numeric_limits<double>::max();

AStar::AStar(CityGraph& g) : graph(g) {
}

// Calculate heuristic - Euclidean distance (straight-line)
double AStar::heuristic(int nodeA, int nodeB) {
    // Get both nodes
    const Node& a = graph.getNode(nodeA);
    const Node& b = graph.getNode(nodeB);
    
    // Calculate Euclidean distance
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    
    double distance = sqrt(dx * dx + dy * dy);
    
    // Convert to estimated time (assume average speed)
    // Average speed = 1 km in 1.5 minutes
    double estimatedTime = distance * 1.5;
    
    return estimatedTime;
}

// Find shortest path from source to destination using A-star
AStarResult AStar::findPath(int sourceNode, int destNode) {
    // Get maximum node ID from graph
    int maxId = graph.getMaxNodeId();
    
    // Initialize result
    AStarResult result(maxId);
    
    // Set all scores to infinity
    for (int i = 0; i <= maxId; i++) {
        result.gScore[i] = INF;
        result.fScore[i] = INF;//infinity
        result.parents[i] = -1;
    }
    
    // Set start node scores
    result.gScore[sourceNode] = 0.0;
    result.fScore[sourceNode] = heuristic(sourceNode, destNode);
    
    // Create min heap (priority queue) - order by fScore
    MinHeap<int> openSet;
    openSet.insert(result.fScore[sourceNode], sourceNode);
    
    // Track which nodes are in open set
    vector<bool> inOpenSet(maxId + 1, false);
    inOpenSet[sourceNode] = true;
    
    // Process nodes in order of fScore
    while (!openSet.empty()) {
        // Get node with lowest fScore
        HeapNode<int> current = openSet.extractMin();
        int currentNode = current.data;
        
        inOpenSet[currentNode] = false;
        
        // Check if we reached the goal
        if (currentNode == destNode) {
            result.pathExists = true;
            return result;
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
            
            // Calculate tentative gScore
            double tentativeGScore = result.gScore[currentNode] + edgeTime;
            
            // If we found a better path to neighbor
            if (tentativeGScore < result.gScore[neighborNode]) {
                // Update scores
                result.parents[neighborNode] = currentNode;
                result.gScore[neighborNode] = tentativeGScore;
                result.fScore[neighborNode] = tentativeGScore + heuristic(neighborNode, destNode);
                
                // Add to open set if not already there
                if (!inOpenSet[neighborNode]) {
                    openSet.insert(result.fScore[neighborNode], neighborNode);
                    inOpenSet[neighborNode] = true;
                }
            }
        }
    }
    
    // No path found
    result.pathExists = false;
    return result;
}

// Reconstruct path from source to destination
vector<int> AStar::reconstructPath(int destNode, const vector<int>& parents) {
    vector<int> path;
    
    // Check if destination is valid
    if (destNode < 0 || destNode >= (int)parents.size()) {
        return path;  // Return empty path - invalid node
    }
    
    // Check if destination is reachable
    if (parents[destNode] == -1 && destNode != 0) {
        return path;  // Return empty path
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

// Calculate total distance of a path
double AStar::calculatePathDistance(const vector<int>& path) {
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
double AStar::calculatePathTime(const vector<int>& path) {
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

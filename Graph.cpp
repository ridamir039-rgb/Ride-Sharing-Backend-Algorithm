#include <iostream>
#include <iomanip>
#include "Graph.h"
#include "MapInitializer.h"
#include "Dijkstra.h"
#include "AStar.h"
#include "MinHeap.h"
#include "Driver.h"
#include "Rider.h"
#include "Ride.h"
using namespace std;

CityGraph::CityGraph(int capacity) {
    // Create hashmaps with given capacity
    nodes = HashMap<int, Node>(capacity);
    adjList = HashMap<int, LinkedList<Edge>>(capacity);
    
    // Start counters at zero
    nodeCount = 0;
    edgeCount = 0;
    maxNodeId = -1;  // No nodes yet
}

// Destructor - Clean up when graph is destroyed
CityGraph::~CityGraph() {
    clear();  // Free all memory
}

// Add a node to the graph
void CityGraph::addNode(int id, int x, int y, NodeType type, CityZone zone) {
    // Create new node
    Node newNode(id, x, y, type, zone);
    
    // Add to nodes hashmap
    nodes.insert(id, newNode);
    
    // Create empty edge list for this node
    LinkedList<Edge> emptyList;
    adjList.insert(id, emptyList);
    
    // Update maximum node ID
    if (id > maxNodeId) {
        maxNodeId = id;
    }
    
    // Increase node count
    nodeCount++;
}

// Add an edge between two nodes (undirected - both directions)
void CityGraph::addEdge(int from, int to, double distance, double time, string roadType) {
    // Check if both nodes exist
    if (!nodes.contains(from)) {
        return;  // From node doesn't exist
    }
    if (!nodes.contains(to)) {
        return;  // To node doesn't exist
    }
    
    // Get both nodes
    Node& fromNode = nodes.get(from);
    Node& toNode = nodes.get(to);
    
    // Check if both nodes are accessible (not buildings/parks)
    if (!fromNode.isAccessible()) {
        return;  // Can't connect to non-accessible node
    }
    if (!toNode.isAccessible()) {
        return;  // Can't connect to non-accessible node
    }
    
    // Add edge from -> to
    LinkedList<Edge>& fromEdges = adjList.get(from);
    fromEdges.pushBack(Edge(to, distance, time, roadType));
    
    // Add edge to -> from (undirected graph)
    LinkedList<Edge>& toEdges = adjList.get(to);
    toEdges.pushBack(Edge(from, distance, time, roadType));
    
    // Increase edge count
    edgeCount++;
}

// Get a node by its ID
Node& CityGraph::getNode(int id) {
    return nodes.get(id);
}

// Get a node by its ID (const version)
const Node& CityGraph::getNode(int id) const {
    return nodes.get(id);
}

// Get all neighbors (edges) of a node
LinkedList<Edge>& CityGraph::getNeighbors(int nodeId) {
    return adjList.get(nodeId);
}

// Get all neighbors (edges) of a node (const version)
const LinkedList<Edge>& CityGraph::getNeighbors(int nodeId) const {
    return adjList.get(nodeId);
}

// Check if a node exists in the graph
bool CityGraph::hasNode(int id) const {
    return nodes.contains(id);
}

// Check if an edge exists between two nodes
bool CityGraph::hasEdge(int from, int to,bool weight) const {
    // Check if from node exists
    if (!nodes.contains(from)) {
        return false;
    }
    
    // Get all edges from 'from' node
    const LinkedList<Edge>& edges = adjList.get(from);
    
    // Search through edges to find 'to' node
    for (const Edge& e : edges) {
        if (e.to == to) {
            return true;  // Edge found!
        }
    }
    
    return false;  // Edge not found
}

// Get total number of nodes
int CityGraph::getNodeCount() const {
    return nodeCount;
}

// Get total number of edges
int CityGraph::getEdgeCount() const {
    return edgeCount;
}

// Get maximum node ID
int CityGraph::getMaxNodeId() const {
    return maxNodeId;
}

// Display graph statistics
void CityGraph::displayStats() const {
    // Initialize counters for node types
    int roadNodes = 0;
    int buildingNodes = 0;
    int restrictedNodes = 0;
    int highwayNodes = 0;
    int parkNodes = 0;
    
    // Initialize counters for zones
    int downtownNodes = 0;
    int residentialNodes = 0;
    int industrialNodes = 0;
    int suburbNodes = 0;
    
    // Count all nodes (assuming 20x20 grid = 400 nodes)
    for (int i = 0; i < 400; i++) {
        if (nodes.contains(i)) {
            const Node& node = nodes.get(i);
            
            // Count by node type
            if (node.type == ROAD) {
                roadNodes++;
            } else if (node.type == BUILDING) {
                buildingNodes++;
            } else if (node.type == RESTRICTED) {
                restrictedNodes++;
            } else if (node.type == HIGHWAY) {
                highwayNodes++;
            } else if (node.type == PARK) {
                parkNodes++;
            }
            
            // Count by zone
            if (node.zone == DOWNTOWN) {
                downtownNodes++;
            } else if (node.zone == RESIDENTIAL) {
                residentialNodes++;
            } else if (node.zone == INDUSTRIAL) {
                industrialNodes++;
            } else if (node.zone == SUBURBS) {
                suburbNodes++;
            }
        }
    }
    
    // Print statistics
    cout << "\n========== CITY MAP STATISTICS ==========\n";
    cout << "Total Nodes: " << nodeCount << "\n\n";
    
    cout << "Node Types:\n";
    cout << "  Road Intersections: " << roadNodes << "\n";
    cout << "  Highway Intersections: " << highwayNodes << "\n";
    cout << "  Buildings: " << buildingNodes << "\n";
    cout << "  Parks: " << parkNodes << "\n";
    cout << "  Restricted Areas: " << restrictedNodes << "\n\n";
    
    cout << "City Zones:\n";
    cout << "  Downtown: " << downtownNodes << " nodes\n";
    cout << "  Residential: " << residentialNodes << " nodes\n";
    cout << "  Industrial: " << industrialNodes << " nodes\n";
    cout << "  Suburbs: " << suburbNodes << " nodes\n\n";
    
    cout << "Total Edges: " << edgeCount << " (undirected)\n";
    cout << "========================================\n\n";
}

// Display the city grid visually
void CityGraph::displayGrid(int gridSize) const {
    cout << "\n========== CITY GRID VISUALIZATION ==========\n";
    cout << "Legend: . = Road, # = Building, X = Restricted, H = Highway, P = Park\n\n";
    
    // Print column numbers at top
    cout << "    ";
    for (int x = 0; x < gridSize; x++) {
        cout << setw(2) << x;
    }
    cout << "\n";
    
    // Print each row
    for (int y = 0; y < gridSize; y++) {
        // Print row number
        cout << setw(2) << y << "  ";
        
        // Print each column in this row
        for (int x = 0; x < gridSize; x++) {
            int nodeId = y * gridSize + x;
            
            if (nodes.contains(nodeId)) {
                const Node& node = nodes.get(nodeId);
                
                // Print symbol based on node type
                if (node.type == ROAD) {
                    cout << ". ";
                } else if (node.type == BUILDING) {
                    cout << "# ";
                } else if (node.type == RESTRICTED) {
                    cout << "X ";
                } else if (node.type == HIGHWAY) {
                    cout << "H ";
                } else if (node.type == PARK) {
                    cout << "P ";
                }
            } else {
                cout << "  ";  // Empty space
            }
        }
        
        // Add zone labels on the right
        if (y == 3) {
            cout << "  <- Industrial";
        }
        if (y == 9) {
            cout << "  <- Downtown Center";
        }
        if (y == 15) {
            cout << "  <- Residential";
        }
        
        cout << "\n";
    }
    cout << "============================================\n";
}

// Display all connections for a specific node
void CityGraph::displayNodeConnections(int nodeId) const {
    // Check if node exists
    if (!nodes.contains(nodeId)) {
        cout << "Node " << nodeId << " does not exist!\n";
        return;
    }
    
    // Get the node
    const Node& node = nodes.get(nodeId);
    
    // Print node header
    cout << "\n========== NODE " << nodeId << " CONNECTIONS ==========\n";
    node.display();
    
    // Check if node is accessible
    if (!node.isAccessible()) {
        cout << "Node not accessible (no connections)\n";
        return;
    }
    
    // Get all edges from this node
    const LinkedList<Edge>& edges = adjList.get(nodeId);
    
    // Check if node has any connections
    if (edges.empty()) {
        cout << "No connections\n";
        return;
    }
    
    // Print all connections
    cout << "Connected to:\n";
    for (const Edge& edge : edges) {
        cout << "  -> Node " << setw(3) << edge.to 
             << " | Dist: " << fixed << setprecision(2) << edge.distance << " km"
             << " | Time: " << edge.time << " min"
             << " | Type: " << edge.roadType << "\n";
    }
    cout << "==========================================\n";
}

// Clear all data from the graph
void CityGraph::clear() {
    nodes.clear();      // Clear all nodes
    adjList.clear();    // Clear all edges
    nodeCount = 0;      // Reset node counter
    edgeCount = 0;      // Reset edge counter
    maxNodeId = -1;     // Reset max node ID
}

// ============================================
// DIJKSTRA IMPLEMENTATION - ALL FUNCTIONS
// ============================================

const double INF = numeric_limits<double>::max();
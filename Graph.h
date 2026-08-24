#ifndef GRAPH_H             // Preprocessor directive → standard C++ 
#define GRAPH_H             // Preprocessor directive → standard C++

// Header files included:
#include "Node.h"          // Node class (for individual graph nodes)
#include "Edge.h"          // Edge class (represents connections between nodes)
#include "HashMap.h"       // HashMap template class (used for storing nodes & adjacency lists)
#include "LinkedList.h"    // LinkedList template class (used for adjacency list storage)

class CityGraph {           // Defines the graph class itself

private:
    HashMap<int, Node> nodes;                        // HashMap from HashMap.h → stores Node objects keyed by int
    HashMap<int, LinkedList<Edge>> adjList;          // HashMap from HashMap.h → stores adjacency list (LinkedList<Edge> from LinkedList.h, Edge from Edge.h)
    int nodeCount;                                   // plain int → C++ primitive Number of nodes currently in the graph.
    int edgeCount;                                   // plain int → C++ primitive Number of edges currently in the graph.
    int maxNodeId;                                   // plain int → C++ primitive Tracks the highest node ID added (useful for iterating or adding nodes).
    
public:
    CityGraph(int capacity = 500);                  // Constructor → defined in Graph.cpp, no header needed for declaration
    ~CityGraph();                                   // Destructor → standard C++ object destruction
    
    void addNode(int id, int x, int y, NodeType type, CityZone zone);  
        // NodeType from Node.h (enum Nodetype inside Node), CityZone from Node.h  enum
    
    void addEdge(int from, int to, double distance, double time, string roadType);  
        // Edge class from Edge.h, string from <string> standard library
    
    Node& getNode(int id);                           // Node from Node.h
    const Node& getNode(int id) const;              // Node from Node.h
    
    LinkedList<Edge>& getNeighbors(int nodeId);     // LinkedList from LinkedList.h, Edge from Edge.h
    const LinkedList<Edge>& getNeighbors(int nodeId) const;  // same as above
    
    bool hasNode(int id) const;                    // plain bool → C++ primitive
    bool hasEdge(int from, int to,bool) const;          // Edge from Edge.h (used internally)

    int getNodeCount() const;                      // plain int
    int getEdgeCount() const;                      // plain int
    int getMaxNodeId() const;                      // plain int
    
    
    void displayStats() const;                     // method defined in Graph.cpp
    void displayGrid(int gridSize = 20) const;     // method defined in Graph.cpp
    void displayNodeConnections(int nodeId) const; // method defined in Graph.cpp
    
    void clear();                                  // uses HashMap.clear() and LinkedList.clear() internally
};
#endif // GRAPH_H

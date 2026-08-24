#ifndef RIDER_H
#define RIDER_H

#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include "Ride.h"
#include "HashMap.h"
#include "Dijkstra.h"
#include "AStar.h"
using namespace std;

class Driver;

// Rider class - Represents an Uber rider/passenger
class Rider {
private:
    int riderId;
    string name;
    int currentNode;           // Current location (node ID)
    vector<int> rideHistory;   // List of completed ride IDs
    double totalSpent;         // Total money spent on rides
    double rating;             // Rider rating
    
public:
    // Constructor
    Rider();
    Rider(int id, string name, int startNode);
    
    // Getters
    int getRiderId() const;
    string getName() const;
    int getCurrentNode() const;
    double getTotalSpent() const;
    double getRating() const;
    vector<int> getRideHistory() const;
    
    // Setters
    void setCurrentNode(int nodeId);
    void setRating(double newRating);
    
    // Actions
    void addRideToHistory(int rideId);
    void addSpending(double amount);
    
    // Display
    void display() const;
    
    // App-specific methods
    void requestRide(int destNode, HashMap<int, Driver>& drivers, HashMap<int, Ride>& rides, Dijkstra& dijkstra, AStar& astar, HashMap<string, vector<int>>& routeCache, int& nextRideId);
    void viewMyRideHistory(const HashMap<int, Ride>& rides) const;
    void viewMySpending() const;
};

#endif // RIDER_H
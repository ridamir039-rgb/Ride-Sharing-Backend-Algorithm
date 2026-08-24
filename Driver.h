#ifndef DRIVER_H
#define DRIVER_H

#include <string>
#include <iostream>
#include <iomanip>
#include "Ride.h"
#include "HashMap.h"
#include "Rider.h"
using namespace std;

// Driver status enum
enum DriverStatus {
    AVAILABLE,      // Ready to accept rides
    EN_ROUTE,       // Going to pickup location
    BUSY,           // Has passenger, heading to destination
    OFFLINE         // Not working
};

// Driver class - Represents an Uber driver
class Driver {
private:
    int driverId;
    string name;
    int currentNode;        // Current location (node ID)
    DriverStatus status;
    double totalEarnings;
    double rating;
    int totalRides;         // Number of completed rides
    
public:
    // Constructor
    Driver();
    Driver(int id, string name, int startNode);
    
    // Getters
    int getDriverId() const;
    string getName() const;
    int getCurrentNode() const;
    DriverStatus getStatus() const;
    double getTotalEarnings() const;
    double getRating() const;
    int getTotalRides() const;
    
    // Setters
    void setCurrentNode(int nodeId);
    void setStatus(DriverStatus newStatus);
    void setRating(double newRating);
    
    // Actions
    void addEarnings(double amount);
    void completeRide();
    
    // Status helpers
    bool isAvailable() const;
    string getStatusString() const;
    
    // Display
    void display() const;
    
    // App-specific methods
    void viewAssignedRides(const HashMap<int, Ride>& rides) const;
    void completeMyRide(int rideId, HashMap<int, Ride>& rides, HashMap<int, Rider>& riders);
    void viewMyEarnings() const;
};

#endif // DRIVER_H
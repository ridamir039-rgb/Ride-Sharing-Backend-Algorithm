#ifndef RIDE_H
#define RIDE_H

#include <string>
#include <vector>
#include <iostream>
using namespace std;

// Ride status enum
enum RideStatus {
    PENDING,        // Ride requested, driver assigned
    IN_PROGRESS,    // Driver picked up rider, heading to destination
    COMPLETED,      // Ride finished successfully
    CANCELLED       // Ride was cancelled
};

// Ride class - Represents a single ride transaction
class Ride {
private:
    int rideId;
    int riderId;
    int driverId;
    int pickupNode;
    int destinationNode;
    RideStatus status;
    
    double fare;
    double distance;        // Total distance in km
    double duration;        // Total time in minutes
    
    vector<int> route;      // Path taken (list of node IDs)
    
    string requestTime;     // When ride was requested
    string pickupTime;      // When rider was picked up
    string dropoffTime;     // When ride was completed
    
public:
    // Constructor
    Ride();
    Ride(int rideId, int riderId, int driverId, int pickup, int destination);
    
    // Getters
    int getRideId() const;
    int getRiderId() const;
    int getDriverId() const;
    int getPickupNode() const;
    int getDestinationNode() const;
    RideStatus getStatus() const;
    double getFare() const;
    double getDistance() const;
    double getDuration() const;
    vector<int> getRoute() const;
    
    // Setters
    void setStatus(RideStatus newStatus);
    void setFare(double amount);
    void setDistance(double dist);
    void setDuration(double time);
    void setRoute(const vector<int>& path);
    void setPickupTime(string time);
    void setDropoffTime(string time);
    
    // Calculate fare based on distance and time
    void calculateFare(double baseFare, double perKmRate, double perMinRate);
    
    // Status helpers
    string getStatusString() const;
    bool isCompleted() const;
    bool isActive() const;
    
    // Display
    void display() const;
    void displayDetailed() const;
};

#endif // 
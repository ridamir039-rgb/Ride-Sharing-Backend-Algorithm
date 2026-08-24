#include <iostream>
#include "Ride.h"
using namespace std;

// Default constructor
Ride::Ride() {
    rideId = -1;
    riderId = -1;
    driverId = -1;
    pickupNode = -1;
    destinationNode = -1;
    status = PENDING;
    fare = 0.0;
    distance = 0.0;
    duration = 0.0;
    requestTime = "";
    pickupTime = "";
    dropoffTime = "";
}

// Parameterized constructor
Ride::Ride(int id, int rider, int driver, int pickup, int destination) {
    rideId = id;
    riderId = rider;
    driverId = driver;
    pickupNode = pickup;
    destinationNode = destination;
    status = PENDING;
    fare = 0.0;
    distance = 0.0;
    duration = 0.0;
    requestTime = "Now";
    pickupTime = "";
    dropoffTime = "";
}

// Getters
int Ride::getRideId() const {
    return rideId;
}

int Ride::getRiderId() const {
    return riderId;
}

int Ride::getDriverId() const {
    return driverId;
}

int Ride::getPickupNode() const {
    return pickupNode;
}

int Ride::getDestinationNode() const {
    return destinationNode;
}

RideStatus Ride::getStatus() const {
    return status;
}

double Ride::getFare() const {
    return fare;
}

double Ride::getDistance() const {
    return distance;
}

double Ride::getDuration() const {
    return duration;
}

vector<int> Ride::getRoute() const {
    return route;
}

// Setters
void Ride::setStatus(RideStatus newStatus) {
    status = newStatus;
}

void Ride::setFare(double amount) {
    fare = amount;
}

void Ride::setDistance(double dist) {
    distance = dist;
}

void Ride::setDuration(double time) {
    duration = time;
}

void Ride::setRoute(const vector<int>& path) {
    route = path;
}

void Ride::setPickupTime(string time) {
    pickupTime = time;
}

void Ride::setDropoffTime(string time) {
    dropoffTime = time;
}

// Calculate fare
void Ride::calculateFare(double baseFare, double perKmRate, double perMinRate) {
    fare = baseFare + (distance * perKmRate) + (duration * perMinRate);
}

// Get status as string
string Ride::getStatusString() const {
    if (status == PENDING) {
        return "Pending Pickup";
    } else if (status == IN_PROGRESS) {
        return "In Progress";
    } else if (status == COMPLETED) {
        return "Completed";
    } else if (status == CANCELLED) {
        return "Cancelled";
    }
    return "Unknown";
}

// Check if ride is completed
bool Ride::isCompleted() const {
    return status == COMPLETED;
}

// Check if ride is active
bool Ride::isActive() const {
    return status == PENDING || status == IN_PROGRESS;
}

// Display ride info
void Ride::display() const {
    cout << "Ride #" << rideId << " - " << getStatusString() << "\n";
    cout << "  Driver: #" << driverId << " | Rider: #" << riderId << "\n";
    cout << "  Pickup: Node " << pickupNode << " → Destination: Node " << destinationNode << "\n";
    cout << "  Fare: $" << fare << "\n";
}
//file functions


// Display detailed ride info
void Ride::displayDetailed() const {
    display();
    cout << "  Distance: " << distance << " km\n";
    cout << "  Duration: " << duration << " minutes\n";
    cout << "  Route: ";
    
    if (route.size() > 0) {
        for (int i = 0; i < route.size() && i < 5; i++) {
            cout << route[i];
            if (i < route.size() - 1 && i < 4) cout << " -> ";
        }
        if (route.size() > 5) {
            cout << " ... -> " << route[route.size() - 1];
        }
        cout << "\n";
    } else {
        cout << "Not calculated\n";
    }
}

#include "Driver.h"
#include <iomanip>
#include <string>
#include "HashMap.h"
#include "Ride.h"
#include "Rider.h"

using namespace std;

Driver::Driver() {
    driverId = -1;
    name = "";
    currentNode = 0;
    status = OFFLINE;
    totalEarnings = 0.0;
    rating = 5.0;
    totalRides = 0;
}

Driver::Driver(int id, string driverName, int startNode) {
    driverId = id;
    name = driverName;
    currentNode = startNode;
    status = AVAILABLE;
    totalEarnings = 0.0;
    rating = 5.0;
    totalRides = 0;
}

int Driver::getDriverId() const { return driverId; }
string Driver::getName() const { return name; }
int Driver::getCurrentNode() const { return currentNode; }
DriverStatus Driver::getStatus() const { return status; }
double Driver::getTotalEarnings() const { return totalEarnings; }
double Driver::getRating() const { return rating; }
int Driver::getTotalRides() const { return totalRides; }

void Driver::setCurrentNode(int nodeId) { currentNode = nodeId; }
void Driver::setStatus(DriverStatus newStatus) { status = newStatus; }
void Driver::setRating(double newRating) { rating = newRating; }

void Driver::addEarnings(double amount) { totalEarnings += amount; }

void Driver::completeRide() {
    totalRides++;
    status = AVAILABLE;
}

bool Driver::isAvailable() const { return status == AVAILABLE; }

string Driver::getStatusString() const {
    if (status == AVAILABLE) return "Available";
    if (status == EN_ROUTE) return "En Route to Pickup";
    if (status == BUSY) return "Busy with Passenger";
    if (status == OFFLINE) return "Offline";
    return "Unknown";
}

void Driver::display() const {
    cout << "Driver #" << driverId << ": " << name << "\n";
    cout << "  Status: " << getStatusString() << "\n";
    cout << "  Location: Node " << currentNode << "\n";
    cout << "  Rating: " << rating << "/5.0\n";
    cout << "  Total Rides: " << totalRides << "\n";
    cout << "  Total Earnings: $" << totalEarnings << "\n";
}

void Driver::viewAssignedRides(const HashMap<int, Ride>& rides) const {
    cout << "\n===== MY ASSIGNED RIDES =====\n";
    bool found = false;
    for (auto it = const_cast<HashMap<int, Ride>&>(rides).begin(); it != const_cast<HashMap<int, Ride>&>(rides).end(); ++it) {
        const auto& entry = *it;
        const Ride& r = entry.value;
        if (r.getDriverId() == driverId && r.getStatus() == IN_PROGRESS) {
            cout << "Ride #" << r.getRideId() << " | Rider ID: " << r.getRiderId()
                 << " | Pickup: Node " << r.getPickupNode()
                 << " | Destination: Node " << r.getDestinationNode()
                 << " | Fare: $" << fixed << setprecision(2) << r.getFare() << "\n";
            found = true;
        }
    }
    if (!found) cout << "No active rides assigned.\n";
}

void Driver::completeMyRide(int rideId, HashMap<int, Ride>& rides, HashMap<int, Rider>& riders) {
    if (!rides.contains(rideId)) {
        cout << "Ride not found.\n";
        return;
    }
    
    Ride& r = rides.get(rideId);
    if (r.getDriverId() != driverId) {
        cout << "✗ This ride is not assigned to you!\n";
        return;
    }
    
    if (r.getStatus() == COMPLETED) {
        cout << "Ride already completed.\n";
        return;
    }
    
    int riderId = r.getRiderId();
    if (!riders.contains(riderId)) {
        cout << "Rider data missing.\n";
        return;
    }

    Rider& ri = riders.get(riderId);
    int dest = r.getDestinationNode();

    r.setStatus(COMPLETED);
    currentNode = dest;
    addEarnings(r.getFare());
    completeRide();
    status = AVAILABLE;
    ri.setCurrentNode(dest);
    ri.addRideToHistory(r.getRideId());
    ri.addSpending(r.getFare());
    cout << "✓ Ride completed! Earned $" << fixed << setprecision(2) << r.getFare() << "\n";
}

void Driver::viewMyEarnings() const {
    cout << "\n===== MY EARNINGS =====\n";
    cout << "Total Rides Completed: " << totalRides << "\n";
    cout << "Total Earnings: $" << fixed << setprecision(2) << totalEarnings << "\n";
    cout << "Current Rating: " << rating << "/5.0\n";
    cout << "Current Status: " << (status == AVAILABLE ? "AVAILABLE" : 
           status == BUSY ? "BUSY" : "EN_ROUTE") << "\n";
}


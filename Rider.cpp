#include "Rider.h"
#include "Driver.h"
using namespace std;

Rider::Rider() {
    riderId = -1;
    name = "";
    currentNode = 0;
    totalSpent = 0.0;
    rating = 5.0;
}

Rider::Rider(int id, string riderName, int startNode) {
    riderId = id;
    name = riderName;
    currentNode = startNode;
    totalSpent = 0.0;
    rating = 5.0;
}

int Rider::getRiderId() const { return riderId; }
string Rider::getName() const { return name; }
int Rider::getCurrentNode() const { return currentNode; }
double Rider::getTotalSpent() const { return totalSpent; }
double Rider::getRating() const { return rating; }
vector<int> Rider::getRideHistory() const { return rideHistory; }

void Rider::setCurrentNode(int nodeId) { currentNode = nodeId; }
void Rider::setRating(double newRating) { rating = newRating; }

void Rider::addRideToHistory(int rideId) { rideHistory.push_back(rideId); }
void Rider::addSpending(double amount) { totalSpent += amount; }

void Rider::display() const {
    cout << "Rider #" << riderId << ": " << name << "\n";
    cout << "  Location: Node " << currentNode << "\n";
    cout << "  Rating: " << rating << "/5.0\n";
    cout << "  Total Rides: " << (int)rideHistory.size() << "\n";
    cout << "  Total Spent: $" << totalSpent << "\n";
}

void Rider::requestRide(int destNode, HashMap<int, Driver>& drivers, HashMap<int, Ride>& rides, Dijkstra& dijkstra, AStar& astar, HashMap<string, vector<int>>& routeCache, int& nextRideId) {
    if (drivers.empty()) {
        cout << "No drivers available in the system.\n";
        return;
    }
    
    // Find available drivers
    vector<int> availableNodes;
    for (auto it = drivers.begin(); it != drivers.end(); ++it) {
        auto& entry = *it;
        if (entry.value.getStatus() == AVAILABLE) {
            availableNodes.push_back(entry.value.getCurrentNode());
        }
    }
    
    if (availableNodes.empty()) {
        cout << "✗ No available drivers at the moment. Please try again later.\n";
        return;
    }
    
    int nearestNode = dijkstra.findNearestNode(currentNode, availableNodes);
    int chosenDriverId = -1;
    
    for (auto it = drivers.begin(); it != drivers.end(); ++it) {
        auto& entry = *it;
        if (entry.value.getCurrentNode() == nearestNode && entry.value.getStatus() == AVAILABLE) {
            chosenDriverId = entry.key;
            break;
        }
    }
    
    if (chosenDriverId == -1) {
        for (auto it = drivers.begin(); it != drivers.end(); ++it) {
            auto& entry = *it;
            if (entry.value.getStatus() == AVAILABLE) {
                chosenDriverId = entry.key;
                break;
            }
        }
    }
    
    Driver& driver = drivers.get(chosenDriverId);
    
    cout << "\n✓ Driver assigned: " << driver.getName() << " (ID: " << driver.getDriverId() << ")\n";
    cout << "Driver location: Node " << driver.getCurrentNode() << "\n";
    cout << "Your location: Node " << currentNode << "\n";

    // Calculate pickup time
    driver.setStatus(EN_ROUTE);
    AStarResult toPickup = astar.findPath(driver.getCurrentNode(), currentNode);
    vector<int> pickupRoute = astar.reconstructPath(currentNode, toPickup.parents);
    double timeToPickup = 0.0;
    if (pickupRoute.size() > 0) timeToPickup = astar.calculatePathTime(pickupRoute);
    cout << "Estimated pickup time: " << fixed << setprecision(1) << timeToPickup << " minutes\n";

    // Create ride
    Ride ride(nextRideId, riderId, driver.getDriverId(), currentNode, destNode);
    rides.insert(nextRideId, ride);

    // Pickup
    driver.setCurrentNode(currentNode);
    driver.setStatus(BUSY);
    Ride& activeRide = rides.get(nextRideId);
    activeRide.setStatus(IN_PROGRESS);

    // Calculate route to destination (check cache)
    string routeKey = to_string(currentNode) + "," + to_string(destNode);
    vector<int> rideRoute;
    
    if (routeCache.contains(routeKey)) {
        rideRoute = routeCache.get(routeKey);
        cout << "✓ Using cached route!\n";
    } else {
        AStarResult toDest = astar.findPath(currentNode, destNode);
        rideRoute = astar.reconstructPath(destNode, toDest.parents);
        routeCache.insert(routeKey, rideRoute);
    }

    double rideDist = 0.0, rideTime = 0.0;
    if (rideRoute.size() > 0) {
        rideDist = astar.calculatePathDistance(rideRoute);
        rideTime = astar.calculatePathTime(rideRoute);
    } else {
        cout << "✗ No route to destination found.\n";
        return;
    }
    
    activeRide.setRoute(rideRoute);
    activeRide.setDistance(rideDist);
    activeRide.setDuration(rideTime);

    // Calculate fare
    double baseFare = 5.0, perKmRate = 2.0, perMinRate = 0.5;
    activeRide.calculateFare(baseFare, perKmRate, perMinRate);

    cout << "\n===== RIDE SUMMARY =====\n";
    cout << "Ride ID: " << nextRideId << "\n";
    cout << "Distance: " << rideDist << " km\n";
    cout << "Duration: " << rideTime << " minutes\n";
    cout << "Estimated Fare: $" << activeRide.getFare() << "\n";
    cout << "Status: In Progress\n";
    
    nextRideId++;
}

void Rider::viewMyRideHistory(const HashMap<int, Ride>& rides) const {
    cout << "\n===== MY RIDE HISTORY =====\n";
    if (rideHistory.empty()) {
        cout << "No rides taken yet.\n";
        return;
    }
    
    for (int rideId : rideHistory) {
        if (rides.contains(rideId)) {
            const Ride& ride = rides.get(rideId);
            cout << "Ride #" << ride.getRideId() 
                 << " | Driver ID: " << ride.getDriverId()
                 << " | Distance: " << fixed << setprecision(2) << ride.getDistance() << " km"
                 << " | Fare: $" << ride.getFare()
                 << " | Status: " << (ride.getStatus() == COMPLETED ? "COMPLETED" : "IN_PROGRESS") << "\n";
        }
    }
}

void Rider::viewMySpending() const {
    cout << "\n===== MY SPENDING =====\n";
    cout << "Total Rides Taken: " << rideHistory.size() << "\n";
    cout << "Total Spent: $" << fixed << setprecision(2) << totalSpent << "\n";
    cout << "Current Rating: " << rating << "/5.0\n";
    cout << "Current Location: Node " << currentNode << "\n";
}

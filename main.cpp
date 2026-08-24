#include <iostream>
#include <iomanip>
#include<vector>
#include <algorithm>
#include "Graph.h"
#include "MapInitializer.h"
#include "Dijkstra.h"
#include "AStar.h"
#include "MinHeap.h"
#include "Driver.h"
#include "Rider.h"
#include "Ride.h"
#include "Hashmap.h"
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

const double INF = numeric_limits<double>::max();

// USER ACCOUNT STRUCTURE

struct UserAccount {
    string username;
    string password;
    int userId;
    string userType; // "DRIVER" or "RIDER"
    
    UserAccount() : userId(-1) {}
    UserAccount(string u, string p, int id, string type) 
        : username(u), password(p), userId(id), userType(type) {}
};

// UBER APP - INTERACTIVE CLI WITH LOGIN

class UberApp {
public:
    UberApp()
      : cityMap(500), dijkstra(cityMap), astar(cityMap) {
        // Load map from city_map.csv file
        cout << "========================================\n";
        cout << "   Loading City Map...\n";
        cout << "========================================\n";
        
        ifstream mapFile("city_map.txt");
        if (!mapFile.is_open()) {
            cerr << "\nERROR: city_map.txt not found!\n";
            cerr << "Please create city_map.txt in the project directory.\n";
            cerr << "Format: from_node,to_node,distance\n";
            exit(1);
        }
        
        string line;
        int edgeCount = 0;
        
        while (getline(mapFile, line)) {
    // Skip empty lines and comments
    if (line.empty() || line[0] == '#') continue;
    
    stringstream ss(line);
    string from_str, to_str, weight_str;
    
    if (getline(ss, from_str, ',') && 
        getline(ss, to_str, ',') && 
        getline(ss, weight_str, ',')) {
        
        try {
            int from = stoi(from_str);
            int to = stoi(to_str);
            double weight = stod(weight_str);
            
            // First ensure both nodes exist
            if (!cityMap.hasNode(from)) {
                cityMap.addNode(from, 0, 0, ROAD, DOWNTOWN);
            }
            if (!cityMap.hasNode(to)) {
                cityMap.addNode(to, 0, 0, ROAD, DOWNTOWN);
            }
            
            // Then add the edge
            //weight/30.0 assumes average speed of 30 units/hour and used for calculating time
            cityMap.addEdge(from, to, weight, weight / 30.0, "STREET");
            edgeCount++;

        } catch (...) {
            // Skip invalid lines
        }
    }
}
        
        mapFile.close();
        cout << "Map loaded successfully!\n";
        cout << "  Total edges: " << edgeCount << "\n";
        cout << "========================================\n\n";
        
        loadAppState();
        loadUserAccounts();
        loadData();
    }

    ~UberApp() {
        saveAppState();
        saveUserAccounts();
        saveData();
    }
void run() {
    printHeader();
    bool appRunning = true;  
    while (appRunning) {
        bool loggedIn = false;
        while (!loggedIn && appRunning) {
            printLoginMenu();
            int choice = readInt("Select an option: ");
            switch (choice) {
                case 1: loggedIn = loginDriver(); break;
                case 2: loggedIn = loginRider(); break;
                case 3: registerDriver(); break;
                case 4: registerRider(); break;
                case 0: 
                    cout << "Goodbye!\n"; 
                    appRunning = false;  
                    break;
                default: cout << "Invalid option.\n"; break;
            }
            cout << "\n";
        }
        
        // Main Menu (after login)
        bool inMainMenu = true;
        while (loggedIn && inMainMenu && appRunning) {
            printMainMenu();
            int choice = readInt("Select an option: ");
            
            if (currentUserType == "DRIVER") {
                switch (choice) {
                    case 1: viewMyProfile(); break;
                    case 2: updateMyLocation(); break;
                    case 3: viewAssignedRides(); break;
                    case 4: completeMyRide(); break;
                    case 5: viewMyEarnings(); break;
                    case 6: showCityStats(); break;
                    case 7: viewAllRideHistory(); break;
                    case 8: saveData(); break;
                    case 9: 
                        logout(); 
                        loggedIn = false;     
                        inMainMenu = false;  
                        break;
                    case 0: 
                        cout << "Saving and exiting...\n";
                        saveData();           
                        appRunning = false;   
                        inMainMenu = false;
                        break;
                    default: cout << "Invalid option.\n"; break;
                }
            } else if (currentUserType == "RIDER") {
                switch (choice) {
                    case 1: viewMyProfile(); break;
                    case 2: updateMyLocation(); break;
                    case 3: requestRide(); break;
                    case 4: viewMyRideHistory(); break;
                    case 5: viewMySpending(); break;
                    case 6: showCityStats(); break;
                    case 7: viewAllRideHistory(); break;
                    case 8: saveData(); break;
                    case 9: 
                        logout(); 
                        loggedIn = false;      
                        inMainMenu = false;   
                        break;
                    case 0: 
                        cout << "Saving and exiting...\n";
                        saveData();            
                        appRunning = false;    
                        inMainMenu = false;
                        break;
                    default: cout << "Invalid option.\n"; break;
                }
            }
            cout << "\n";
        }
    }
}

private:
    CityGraph cityMap;
    Dijkstra dijkstra;
    AStar astar;
    HashMap<int, Driver> drivers;
    HashMap<int, Rider> riders;
    HashMap<int, Ride> rides;
    HashMap<string, UserAccount> userAccounts;
    
    int nextDriverId = 1;
    int nextRiderId = 1;
    int nextRideId = 1;
    
    // Current logged in user
    string currentUsername;
    string currentUserType;
    int currentUserId;
    
    HashMap<string, vector<int>> routeCache;

    void printHeader() {
        cout << "\n";
        cout << "  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][]    \n";
        cout << "  [][][]    [][][]    [][][][][][]    [][][][][][][]    [][][][][][][] \n";
        cout << "  [][][]    [][][]    [][]    [][]    [][]              [][]      [][]  \n";
        cout << "  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][][]  \n";
        cout << "  [][][]    [][][]    [][][][][]      [][][][][][][]    [][][][][][] \n";
        cout << "  [][][][][][][][]    [][]    [][]    [][]              [][]   [][]\n";
        cout << "  [][][][][][][][]    [][][][][][]    [][][][][][][]    [][]     [][]\n";
        cout << "  [][][][][][][][]    [][][][][]      [][][][][][][]    [][]       [][]\n";
        cout << "\n";
        cout << "=====================================\n";
        cout << "     Your Ride, Your Way, Your App\n";
        cout << "=====================================\n\n";
    }

    void printLoginMenu() {
        cout << "\n===== LOGIN / REGISTER =====\n";
        cout << "1) Login as Driver\n";
        cout << "2) Login as Rider\n";
        cout << "3) Register as Driver\n";
        cout << "4) Register as Rider\n";
        cout << "0) Exit\n";
    }

    void printMainMenu() {
        cout << "\n===== MAIN MENU (" << currentUserType << ": " << currentUsername << ") =====\n";
        if (currentUserType == "DRIVER") {
            cout << "1) View My Profile\n";
            cout << "2) Update My Location\n";
            cout << "3) View Assigned Rides\n";
            cout << "4) Complete Ride\n";
            cout << "5) View My Earnings\n";
            cout << "6) Show City Stats\n";
            cout << "7) View All Ride History\n";
            cout << "8) Save Data\n";
            cout << "9) Logout\n";
            cout << "0) Exit App\n";
        } else {
            cout << "1) View My Profile\n";
            cout << "2) Update My Location\n";
            cout << "3) Request Ride\n";
            cout << "4) View My Ride History\n";
            cout << "5) View My Spending\n";
            cout << "6) Show City Stats\n";
            cout << "7) View All Ride History\n";
            cout << "8) Save Data\n";
            cout << "9) Logout\n";
            cout << "0) Exit App\n";
        }
    }

    int readInt(const string& prompt) {
        cout << prompt;
        int v;
        while (!(cin >> v)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid number. " << prompt;
        }
        return v;
    }

    string readLine(const string& prompt) {
        cout << prompt;
        string s;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, s);
        return s;
    }

    // AUTHENTICATION FUNCTIONS
    
    bool loginDriver() {
        string username = readLine("Enter username: ");//readInt and readline
        cout << "Enter password: ";
        string password;
        cin >> password;
        
        if (userAccounts.contains(username)) {
            UserAccount& acc = userAccounts.get(username);
            if (acc.password == password && acc.userType == "DRIVER") {
                currentUsername = username;
                currentUserType = "DRIVER";
                currentUserId = acc.userId;
                cout << "\n✓ Login successful! Welcome, Driver " << username << "!\n";
                return true;
            }
        }
        cout << "\n✗ Invalid credentials or account not found.\n";
        return false;
    }

    bool loginRider() {
        string username = readLine("Enter username: ");
        cout << "Enter password: ";
        string password;
        cin >> password;
        
        if (userAccounts.contains(username)) {
            UserAccount& acc = userAccounts.get(username);
            if (acc.password == password && acc.userType == "RIDER") {
                currentUsername = username;
                currentUserType = "RIDER";
                currentUserId = acc.userId;
                cout << "\n✓ Login successful! Welcome, " << username << "!\n";
                return true;
            }
        }
        cout << "\n✗ Invalid credentials or account not found.\n";
        return false;
    }

    void registerDriver() {
        string username = readLine("Choose username: ");
        if (userAccounts.contains(username)) {
            cout << "Username already exists!\n";
            return;
        }
        
        cout << "Choose password: ";
        string password;
        cin >> password;
        
        string name = readLine("Enter your full name: ");
        int node = readInt("Enter starting location node (0-399): ");
        
        Driver d(nextDriverId, name, node);
        drivers.insert(nextDriverId, d);
        
        UserAccount acc(username, password, nextDriverId, "DRIVER");
        userAccounts.insert(username, acc);
        
        cout << "\n✓ Driver account created successfully! Please login.\n";
        nextDriverId++;
    }

    void registerRider() {
        string username = readLine("Choose username: ");
        if (userAccounts.contains(username)) {
            cout << "Username already exists!\n";
            return;
        }
        
        cout << "Choose password: ";
        string password;
        cin >> password;
        
        string name = readLine("Enter your full name: ");
        int node = readInt("Enter current location node (0-399): ");
        
        Rider r(nextRiderId, name, node);
        riders.insert(nextRiderId, r);
        
        UserAccount acc(username, password, nextRiderId, "RIDER");
        userAccounts.insert(username, acc);
        
        cout << "\n✓ Rider account created successfully! Please login.\n";
        nextRiderId++;
    }

    void logout() {
        cout << "Logged out successfully. Goodbye, " << currentUsername << "!\n";
        currentUsername = "";
        currentUserType = "";
        currentUserId = -1;
    }

    // USER-SPECIFIC FUNCTIONS
    
    void viewMyProfile() {
        if (currentUserType == "DRIVER") {
            if (drivers.contains(currentUserId)) {
                Driver& d = drivers.get(currentUserId);
                cout << "\n===== MY DRIVER PROFILE =====\n";
                d.display();
            }
        } else if (currentUserType == "RIDER") {
            if (riders.contains(currentUserId)) {
                Rider& r = riders.get(currentUserId);
                cout << "\n===== MY RIDER PROFILE =====\n";
                r.display();
            }
        }
    }

    void updateMyLocation() {
        int newNode = readInt("Enter new location node (0-399): ");
        if (currentUserType == "DRIVER") {
            if (drivers.contains(currentUserId)) {
                drivers.get(currentUserId).setCurrentNode(newNode);
                cout << "✓ Location updated successfully!\n";
            }
        } else if (currentUserType == "RIDER") {
            if (riders.contains(currentUserId)) {
                riders.get(currentUserId).setCurrentNode(newNode);
                cout << "✓ Location updated successfully!\n";
            }
        }
    }

    void viewAssignedRides() {
        if (drivers.contains(currentUserId)) {
            drivers.get(currentUserId).viewAssignedRides(rides);
        }
    }

    void completeMyRide() {
        int rideId = readInt("Enter ride ID to complete: ");
        if (drivers.contains(currentUserId)) {
            drivers.get(currentUserId).completeMyRide(rideId, rides, riders);
        }
    }

    void viewMyEarnings() {
        if (drivers.contains(currentUserId)) {
            drivers.get(currentUserId).viewMyEarnings();
        }
    }

    void requestRide() {
        int destNode = readInt("Enter destination node (0-399): ");
        if (riders.contains(currentUserId)) {
            riders.get(currentUserId).requestRide(destNode, drivers, rides, dijkstra, astar, routeCache, nextRideId);
        }
    }

    void viewMyRideHistory() {
        if (riders.contains(currentUserId)) {
            riders.get(currentUserId).viewMyRideHistory(rides);
        }
    }

    void viewMySpending() {
        if (riders.contains(currentUserId)) {
            Rider& r = riders.get(currentUserId);
            cout << "\n===== MY SPENDING =====\n";
            cout << "Total Rides Taken: " << r.getRideHistory().size() << "\n";
            cout << "Total Spent: $" << fixed << setprecision(2) << r.getTotalSpent() << "\n";
            cout << "Current Rating: " << r.getRating() << "/5.0\n";
            cout << "Current Location: Node " << r.getCurrentNode() << "\n";
        }
    }

    void viewAllRideHistory() {
        if (rides.empty()) { 
            cout << "No rides in history.\n"; 
            return; 
        }
        cout << "\n===== ALL RIDE HISTORY =====\n";
        for (auto it = rides.begin(); it != rides.end(); ++it) {
            auto& entry = *it;
            Ride& r = entry.value;
            cout << "Ride #" << r.getRideId() << " | Rider ID: " << r.getRiderId() 
                 << " | Driver ID: " << r.getDriverId() << " | Status: " 
                 << (r.getStatus() == COMPLETED ? "COMPLETED" : "IN_PROGRESS")
                 << " | Fare: $" << fixed << setprecision(2) << r.getFare() << "\n";
        }
    }

    void showCityStats() {
        cityMap.displayStats();
        cityMap.displayGrid(20);
    }

    // FILE HANDLING FUNCTIONS
    
    void saveData() {
        saveDrivers();
        saveRiders();
        saveRides();
        saveRouteCache();
        saveUserAccounts();
        saveAppState();
        cout << " All data saved successfully!\n";
    }

    void loadData() {
        loadDrivers();
        loadRiders();
        loadRides();
        loadRouteCache();
        cout << " All data loaded successfully!\n";
    }

    void saveUserAccounts() {
        ofstream fa("user_accounts.csv");
        if (fa) {
            fa << "username,password,userId,userType\n";
            for (auto it = userAccounts.begin(); it != userAccounts.end(); ++it) {
                auto& entry = *it;
                UserAccount& acc = entry.value;
                fa << acc.username << "," << acc.password << "," 
                   << acc.userId << "," << acc.userType << "\n";
            }
            fa.close();
        }
    }

    void loadUserAccounts() {
        HashMap<string, UserAccount> newAccounts;
        ifstream fa("user_accounts.csv");
        string line;
        if (fa) {
            getline(fa, line);
            while (getline(fa, line)) {
                stringstream ss(line);
                string tok;
                vector<string> cols;
                while (getline(ss, tok, ',')) {
                    cols.push_back(tok);
                }
                if (cols.size() >= 4) {
                    UserAccount acc(cols[0], cols[1], stoi(cols[2]), cols[3]);
                    newAccounts.insert(cols[0], acc);
                }
            }
            fa.close();
            userAccounts = newAccounts;
            cout << "User accounts loaded (" << userAccounts.size() << " accounts).\n";
        }
    }

    void saveDrivers() {
        ofstream fd("drivers.csv");
        if (fd) {
            fd << "id,name,node,status,earnings,rating,rides\n";
            for (auto it = drivers.begin(); it != drivers.end(); ++it) {
                auto& entry = *it;
                Driver& d = entry.value;
                fd << d.getDriverId() << "," << d.getName() << "," 
                   << d.getCurrentNode() << "," << d.getStatus() << "," 
                   << d.getTotalEarnings() << "," << d.getRating() << "," 
                   << d.getTotalRides() << "\n";
            }
            fd.close();
            cout << "Drivers saved.\n";
        } else {
            cout << "Error: Could not save drivers.\n";
        }
    }

    void loadDrivers() {
        HashMap<int, Driver> newDrivers;
        ifstream fd("drivers.csv");
        string line;
        if (fd) {
            getline(fd, line);
            while (getline(fd, line)) {
                stringstream ss(line);
                string tok;
                vector<string> cols;
                while (getline(ss, tok, ',')) cols.push_back(tok);
                if (cols.size() >= 7) {
                    int id = stoi(cols[0]);
                    string name = cols[1];
                    int node = stoi(cols[2]);
                    int status = stoi(cols[3]);
                    int totalRides = stoi(cols[6]);

                    Driver d(id, name, node);
                    d.setStatus((DriverStatus)status);
                    for (int i = 0; i < totalRides; i++) {
                        d.completeRide();
                    }
                    newDrivers.insert(id, d);
                    nextDriverId = max(nextDriverId, id + 1);
                }
            }
            fd.close();
            drivers = newDrivers;
            cout << "Drivers loaded (" << drivers.size() << " drivers).\n";
        }
    }

    void saveRiders() {
        ofstream fr("riders.csv");
        if (fr) {
            fr << "id,name,node,rating,rides,spent\n";
            for (auto it = riders.begin(); it != riders.end(); ++it) {
                auto& entry = *it;
                Rider& r = entry.value;
                fr << r.getRiderId() << "," << r.getName() << "," 
                   << r.getCurrentNode() << "," << r.getRating() << "," 
                   << (int)r.getRideHistory().size() << "," 
                   << r.getTotalSpent() << "\n";
            }
            fr.close();
            cout << "Riders saved.\n";
        } else {
            cout << "Error: Could not save riders.\n";
        }
    }

    void loadRiders() {
        HashMap<int, Rider> newRiders;
        ifstream fr("riders.csv");
        string line;
        if (fr) {
            getline(fr, line);
            while (getline(fr, line)) {
                stringstream ss(line);
                string tok;
                vector<string> cols;
                while (getline(ss, tok, ',')) cols.push_back(tok);
                if (cols.size() >= 6) {
                    int id = stoi(cols[0]);
                    string name = cols[1];
                    int node = stoi(cols[2]);

                    Rider r(id, name, node);
                    newRiders.insert(id, r);
                    nextRiderId = max(nextRiderId, id + 1);
                }
            }
            fr.close();
            riders = newRiders;
            cout << "Riders loaded (" << riders.size() << " riders).\n";
        }
    }

    void saveRides() {
        ofstream fride("rides.csv");
        if (fride) {
            fride << "rideId,riderId,driverId,pickup,destination,status,distance,duration,fare,route\n";
            for (auto it = rides.begin(); it != rides.end(); ++it) {
                auto& entry = *it;
                Ride& r = entry.value;
                fride << r.getRideId() << "," << r.getRiderId() << "," 
                      << r.getDriverId() << "," << r.getPickupNode() << "," 
                      << r.getDestinationNode() << "," << r.getStatus() << "," 
                      << r.getDistance() << "," << r.getDuration() << "," 
                      << r.getFare() << ",";
                
                vector<int> route = r.getRoute();
                for (size_t i = 0; i < route.size(); i++) {
                    fride << route[i];
                    if (i < route.size() - 1) fride << ";";
                }
                fride << "\n";
            }
            fride.close();
            cout << "Rides saved.\n";
        } else {
            cout << "Error: Could not save rides.\n";
        }
    }

    void loadRides() {
        HashMap<int, Ride> newRides;
        ifstream fride("rides.csv");
        string line;
        if (fride) {
            getline(fride, line);
            while (getline(fride, line)) {
                stringstream ss(line);
                string tok;
                vector<string> cols;
                while (getline(ss, tok, ',')) cols.push_back(tok);
                if (cols.size() >= 10) {
                    int rideId = stoi(cols[0]);
                    int riderId = stoi(cols[1]);
                    int driverId = stoi(cols[2]);
                    int pickup = stoi(cols[3]);
                    int destination = stoi(cols[4]);
                    int status = stoi(cols[5]);
                    double distance = stod(cols[6]);
                    double duration = stod(cols[7]);
                    string routeStr = cols[9];

                    Ride r(rideId, riderId, driverId, pickup, destination);
                    r.setStatus((RideStatus)status);
                    r.setDistance(distance);
                     r.setDuration(duration);
                    
                    vector<int> route;
                    stringstream routeSS(routeStr);
                    string nodeStr;
                    while (getline(routeSS, nodeStr, ';')) {
                        if (!nodeStr.empty()) route.push_back(stoi(nodeStr));
                    }
                    r.setRoute(route);
                    
                    double baseFare = 5.0, perKmRate = 2.0, perMinRate = 0.5;
                    r.calculateFare(baseFare, perKmRate, perMinRate);

                    newRides.insert(rideId, r);
                    nextRideId = max(nextRideId, rideId + 1);
                }
            }
            fride.close();
            rides = newRides;
            cout << "Rides loaded (" << rides.size() << " rides).\n";
        }
    }

    void saveRouteCache() {
        ofstream fc("routes_cache.txt");
        if (fc) {
            for (auto it = routeCache.begin(); it != routeCache.end(); ++it) {
                auto& entry = *it;
                fc << entry.key << ":";
                vector<int>& route = entry.value;
                for (size_t i = 0; i < route.size(); i++) {
                    fc << route[i];
                    if (i < route.size() - 1) fc << ";";
                }
                fc << "\n";
            }
            fc.close();
            cout << "Route cache saved (" << routeCache.size() << " routes).\n";
        }
    }

    void loadRouteCache() {
        HashMap<string, vector<int>> newCache;
        ifstream fc("routes_cache.txt");
        string line;
        if (fc) {
            while (getline(fc, line)) {
                size_t colonPos = line.find(':');
                if (colonPos != string::npos) {
                    string key = line.substr(0, colonPos);
                    string routeStr = line.substr(colonPos + 1);
                    
                    vector<int> route;
                    stringstream ss(routeStr);
                    string nodeStr;
                    while (getline(ss, nodeStr, ';')) {
                        if (!nodeStr.empty()) route.push_back(stoi(nodeStr));
                    }
                    newCache.insert(key, route);
                }
            }
            fc.close();
            routeCache = newCache;
            cout << "Route cache loaded (" << routeCache.size() << " routes).\n";
        }
    }

    void saveAppState() {
        ofstream fs("app_state.txt");
        if (fs) {
            fs << nextDriverId << "\n";
            fs << nextRiderId << "\n";
            fs << nextRideId << "\n";
            fs.close();
        }
    }

    void loadAppState() {
        ifstream fs("app_state.txt");
        if (fs) {
            fs >> nextDriverId;
            fs >> nextRiderId;
            fs >> nextRideId;
            fs.close();
            cout << "App state loaded (Next IDs: Driver=" << nextDriverId 
                 << ", Rider=" << nextRiderId << ", Ride=" << nextRideId << ")\n";
        }
    }
};

int main() {
    UberApp app;
    app.run();
    return 0;
}
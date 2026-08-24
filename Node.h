#ifndef NODE_H
#define NODE_H

#include <string>
#include <iostream>
using namespace std;

enum NodeType {
    ROAD,           
    BUILDING,       
    RESTRICTED,     
    HIGHWAY,        
    PARK            
};

enum CityZone {
    DOWNTOWN,       
    RESIDENTIAL,  
    INDUSTRIAL,     
    SUBURBS         
};

struct Node {
    int id;
    int x, y;           
    NodeType type;
    CityZone zone;
    string name;
    
    Node() {
        id = -1;
        x = 0;
        y = 0;
        type = ROAD;
        zone = DOWNTOWN;
        name = "Undefined";
    }
    
    Node(int id, int x, int y, NodeType type, CityZone zone) : id(id), x(x), y(y), type(type), zone(zone) {
        // Convert id to string and create the name
        name = "Node_" + to_string(id);
    }
    
    bool isAccessible() const {
        return (type == ROAD || type == HIGHWAY);
    }
    
    string getTypeString() const {
        switch(type) {
            case ROAD: return "Road";
            case BUILDING: return "Building";
            case RESTRICTED: return "Restricted";
            case HIGHWAY: return "Highway";
            case PARK: return "Park";
            default: return "Unknown";
        }
    }
    
    string getZoneString() const {
        switch(zone) {
            case DOWNTOWN: return "Downtown";
            case RESIDENTIAL: return "Residential";
            case INDUSTRIAL: return "Industrial";
            case SUBURBS: return "Suburbs";
            default: return "Unknown";
        }
    }
    
    void display() const {
        cout << "ID: " << id << " | Pos: ("  << x << "," << y << ")"<< " | Type: " << getTypeString() << " | Zone: " << getZoneString() << endl;
    }
};

#endif 
#ifndef EDGE_H
#define EDGE_H

#include <string>
using namespace std;

struct Edge {
    int to;             
    double distance;    
    double time;        
    string roadType;    

    Edge() {
        to = -1;
        distance = 0.0;
        time = 0.0;
        roadType = "undefined";
    }

    Edge(int to, double distance, double time, string roadType) : to(to), distance(distance), time(time), roadType(roadType) {}
};

#endif 
#ifndef MAPINITIALIZER_H
#define MAPINITIALIZER_H

#include "Graph.h"
#include <cstdlib>
#include <ctime>

// Function to initialize 20x20 realistic city map
inline void initializeCityMap(CityGraph& graph) {
    srand(time(0));

    // Step 1: Create all 400 nodes and assign zones
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 20; x++) {
            int nodeId = y * 20 + x;

            // Determine zone based on position
            CityZone zone;
            if (y >= 8 && y <= 11 && x >= 8 && x <= 11) {
                zone = DOWNTOWN;  // Center
            } else if (x <= 9 && y <= 7) {
                zone = INDUSTRIAL;  // Top-left
            } else if ((x >= 12 && y <= 9) || (x <= 7 && y >= 12)) {
                zone = RESIDENTIAL;  // Top-right and bottom-left
            } else {
                zone = SUBURBS;  // Rest
            }

            graph.addNode(nodeId, x, y, ROAD, zone);
        }
    }

    // Step 2: Create main highway system

    // Main horizontal highway through middle (y = 10)
    for (int x = 0; x < 20; x++) {
        graph.getNode(10 * 20 + x).type = HIGHWAY;
    }

    // Main vertical highway through middle (x = 10)
    for (int y = 0; y < 20; y++) {
        graph.getNode(y * 20 + 10).type = HIGHWAY;
    }

    // Ring road around downtown
    // Top of ring (y = 7)
    for (int x = 7; x <= 12; x++) {
        if (graph.getNode(7 * 20 + x).type != HIGHWAY)
            graph.getNode(7 * 20 + x).type = HIGHWAY;
    }
    // Bottom of ring (y = 12)
    for (int x = 7; x <= 12; x++) {
        if (graph.getNode(12 * 20 + x).type != HIGHWAY)
            graph.getNode(12 * 20 + x).type = HIGHWAY;
    }
    // Left of ring (x = 7)
    for (int y = 7; y <= 12; y++) {
        if (graph.getNode(y * 20 + 7).type != HIGHWAY)
            graph.getNode(y * 20 + 7).type = HIGHWAY;
    }
    // Right of ring (x = 12)
    for (int y = 7; y <= 12; y++) {
        if (graph.getNode(y * 20 + 12).type != HIGHWAY)
            graph.getNode(y * 20 + 12).type = HIGHWAY;
    }

    // Secondary highway (y = 5)
    for (int x = 0; x < 20; x++) {
        if (graph.getNode(5 * 20 + x).type != HIGHWAY)
            graph.getNode(5 * 20 + x).type = HIGHWAY;
    }

    // Step 3: Place buildings based on zones (clustered)
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 20; x++) {
            int nodeId = y * 20 + x;
            Node& node = graph.getNode(nodeId);

            // Don't place buildings on highways
            if (node.type == HIGHWAY) continue;

            // Check if neighbors are buildings (creates clusters)
            bool hasNeighborBuilding = false;
            if (x > 0 && graph.getNode(nodeId - 1).type == BUILDING) hasNeighborBuilding = true;
            if (y > 0 && graph.getNode(nodeId - 20).type == BUILDING) hasNeighborBuilding = true;

            // Increased chance if neighbor is building (clustering effect)
            int densityBonus = hasNeighborBuilding ? 20 : 0;
            int rand_val = rand() % 100;

            bool placeBuilding = false;
            switch(node.zone) {
                case DOWNTOWN: placeBuilding = (rand_val < (60 + densityBonus)); break;
                case INDUSTRIAL: placeBuilding = (rand_val < (40 + densityBonus)); break;
                case RESIDENTIAL: placeBuilding = (rand_val < (20 + densityBonus)); break;
                case SUBURBS: placeBuilding = (rand_val < (8 + densityBonus)); break;
            }

            if (placeBuilding) {
                node.type = BUILDING;
            }
        }
    }

    // Step 4: Add parks in residential areas
    // Park 1: Residential north (top-right)
    for (int y = 1; y <= 3; y++) {
        for (int x = 15; x <= 17; x++) {
            int nodeId = y * 20 + x;
            if (graph.getNode(nodeId).type == ROAD) {
                graph.getNode(nodeId).type = PARK;
            }
        }
    }

    // Park 2: Residential south (bottom-left)
    for (int y = 14; y <= 16; y++) {
        for (int x = 2; x <= 4; x++) {
            int nodeId = y * 20 + x;
            if (graph.getNode(nodeId).type == ROAD) {
                graph.getNode(nodeId).type = PARK;
            }
        }
    }

    // Step 5: Add restricted areas in industrial zone
    // Industrial restricted zone 1
    for (int y = 1; y <= 2; y++) {
        for (int x = 1; x <= 3; x++) {
            int nodeId = y * 20 + x;
            if (graph.getNode(nodeId).type == ROAD) {
                graph.getNode(nodeId).type = RESTRICTED;
            }
        }
    }

    // Industrial restricted zone 2
    for (int y = 3; y <= 5; y++) {
        for (int x = 6; x <= 8; x++) {
            int nodeId = y * 20 + x;
            if (graph.getNode(nodeId).type == ROAD || graph.getNode(nodeId).type == BUILDING) {
                graph.getNode(nodeId).type = RESTRICTED;
            }
        }
    }

    // Step 6: Add edges with realistic weights based on zones
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 20; x++) {
            int currentId = y * 20 + x;
            Node& currentNode = graph.getNode(currentId);

            if (!currentNode.isAccessible()) continue;

            // Right neighbor (horizontal)
            if (x < 19) {
                int rightId = currentId + 1;
                Node& rightNode = graph.getNode(rightId);

                if (rightNode.isAccessible()) {
                    string roadType;
                    double distance = 1.0;
                    double time;

                    // Highway connections (fast)
                    if (currentNode.type == HIGHWAY && rightNode.type == HIGHWAY) {
                        roadType = "highway";
                        time = 0.5;
                    }
                    // Highway exit
                    else if (currentNode.type == HIGHWAY || rightNode.type == HIGHWAY) {
                        roadType = "highway_exit";
                        time = 0.8;
                    }
                    // Downtown streets (slow - congestion)
                    else if (currentNode.zone == DOWNTOWN || rightNode.zone == DOWNTOWN) {
                        roadType = "downtown_street";
                        time = 2.0;
                    }
                    // Residential streets (medium)
                    else if (currentNode.zone == RESIDENTIAL || rightNode.zone == RESIDENTIAL) {
                        roadType = "residential_street";
                        time = 1.3;
                    }
                    // Industrial/Suburbs (medium-fast)
                    else {
                        roadType = "street";
                        time = 1.0;
                    }

                    graph.addEdge(currentId, rightId, distance, time, roadType);
                }
            }

            // Bottom neighbor (vertical)
            if (y < 19) {
                int bottomId = currentId + 20;
                Node& bottomNode = graph.getNode(bottomId);

                if (bottomNode.isAccessible()) {
                    string roadType;
                    double distance = 1.0;
                    double time;

                    if (currentNode.type == HIGHWAY && bottomNode.type == HIGHWAY) {
                        roadType = "highway";
                        time = 0.5;
                    }
                    else if (currentNode.type == HIGHWAY || bottomNode.type == HIGHWAY) {
                        roadType = "highway_exit";
                        time = 0.8;
                    }
                    else if (currentNode.zone == DOWNTOWN || bottomNode.zone == DOWNTOWN) {
                        roadType = "downtown_street";
                        time = 2.0;
                    }
                    else if (currentNode.zone == RESIDENTIAL || bottomNode.zone == RESIDENTIAL) {
                        roadType = "residential_street";
                        time = 1.3;
                    }
                    else {
                        roadType = "street";
                        time = 1.0;
                    }

                    graph.addEdge(currentId, bottomId, distance, time, roadType);
                }
            }

            // Diagonal shortcuts (only in non-downtown areas, 10% chance)
            if (x < 19 && y < 19 && rand() % 100 < 10) {
                int diagId = currentId + 21;
                Node& diagNode = graph.getNode(diagId);

                if (diagNode.isAccessible() &&
                    currentNode.type != HIGHWAY && diagNode.type != HIGHWAY &&
                    currentNode.zone != DOWNTOWN && diagNode.zone != DOWNTOWN) {
                    graph.addEdge(currentId, diagId, 1.41, 1.8, "shortcut");
                }
            }
        }
    }
}

#endif // MAPINITIALIZER_H
#  Vector Vault : Ride Sharing Backend Algorithm

> A console-based ride-sharing backend simulation built in C++ for the Data Structures & Algorithms course (CS-201-L) at the University of Engineering and Technology, Taxila.

---

##  Overview

**Vector Vault** models the core computational challenges of platforms like Uber and InDrive — matching riders to the nearest available driver and computing optimal travel routes using graph-based algorithms.The system is built entirely in C++ using custom-implemented data structures, with full data persistence across sessions via CSV files.

---

## Features

-  Driver & rider registration, login, and profile management
-  Weighted graph-based city map with dynamic traffic weights
-  Nearest driver matching using **Dijkstra's Algorithm**
-  Optimal route planning using **A\* (A-Star) Algorithm**
-  Full ride lifecycle: `Requested → Ongoing → Completed`
-  Persistent CSV storage for drivers, riders, rides, and route cache
-  Performance metrics: execution times, memory usage, Dijkstra vs A\* comparison
-  Error handling: input validation, empty queue protection, driver state guards

---

##  Algorithms

| Algorithm | Purpose | Time Complexity |
|-----------|---------|----------------|
| Dijkstra's | Find nearest available driver from rider's location | O((V + E) log V) |
| A\* | Compute optimal route from pickup to drop-off | O(E) |

---

## Data Structures

| Structure | C++ Type | Purpose |
|-----------|----------|---------|
| Hash Map | `unordered_map<int, Driver/Rider/Ride>` | O(1) entity lookup by ID |
| Priority Queue | `priority_queue` with custom comparator | Efficient min-cost node extraction |
| Adjacency List | `vector<vector<pair<int, double>>>` | City road network representation |
| Spatial Index | `unordered_map<int, vector<int>>` | Group drivers by location cell |
| FIFO Queue | `queue<int>` | Fair ride request processing |
| Vector | `vector<Driver>` | Sequential driver/ride storage |
| Enum | `enum class Status` | Type-safe driver availability states |

---

## System Architecture

```
├── Presentation Layer     → Console menu-driven interface
├── Business Logic Layer   → Dijkstra & A* implementations
├── Data Management Layer  → Driver, Rider, Ride OOP classes
├── Graph Management Layer → Weighted adjacency list graph
└── Persistence Layer      → CSV file I/O (DataManager)
```

---

##  File Structure

| File | Description |
|------|-------------|
| `drivers.csv` | Driver profiles and earnings |
| `riders.csv` | Rider profiles and spending |
| `rides.csv` | Complete ride transaction history |
| `user_accounts.csv` | Login credentials (hashed) |
| `city_map.txt` | Graph nodes and edges for routing |

---

##  Core Classes

| Class | Responsibility |
|-------|---------------|
| `Graph` | City map — nodes, edges, adjacency queries |
| `Dijkstra` | Nearest driver computation |
| `Astar` | Optimal route planning |
| `Driver` | Driver profile, earnings, status |
| `Rider` | Rider profile, ride history, spending |
| `Ride` | Ride state, fare calculation |
| `UberApp` | Login, registration, session management |
| `DataManager` | Save/load all persistent data |
| `HashMap` | Custom hash map implementation |

---

##  How to Run

```bash
# Clone the repository
git clone https://github.com/ridamir039-rgb/Ride-Sharing-Backend-Algorithm.git
cd vector-vault

# Compile
g++ -o vectorvault main.cpp -std=c++17

# Run
./vectorvault
```

---

## Course

**Data Structures and Algorithms — CS-201-L**
University of Engineering and Technology, Taxila

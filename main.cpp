#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

struct Driver {
    int id;
    int location;
    bool available;

    Driver(int id, int location) {
        this->id = id;
        this->location = location;
        available = true;
    }
};

struct Rider {
    int id;
    int pickupLocation;

    Rider(int id, int pickupLocation) {
        this->id = id;
        this->pickupLocation = pickupLocation;
    }
};

class Graph {
private:
    int V;
    vector<vector<pair<int, int>>> adj;

public:
    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    void addEdge(int u, int v, int wt) {
        adj[u].push_back({v, wt});
        adj[v].push_back({u, wt});
    }

    vector<int> dijkstra(int src) {
        vector<int> dist(V, INT_MAX);
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int currDist = pq.top().first;
            int node = pq.top().second;
            pq.pop();

            if (currDist > dist[node])
                continue;

            for (auto neighbour : adj[node]) {
                int nextNode = neighbour.first;
                int weight = neighbour.second;

                if (dist[node] + weight < dist[nextNode]) {
                    dist[nextNode] = dist[node] + weight;
                    pq.push({
                        dist[nextNode],
                        nextNode
                    });
                }
            }
        }
        return dist;
    }
};

struct MatchResult {
    int eta;
    int driverId;
    int location;

    bool operator>(const MatchResult& other) const {
        return eta > other.eta;
    }
};

class RideMatchingEngine {
private:
    Graph cityGraph;
    vector<Driver> drivers;
    unordered_map<int, string> locationNames;

public:
    RideMatchingEngine() : cityGraph(6) {
        locationNames[0] = "Airport";
        locationNames[1] = "Mall";
        locationNames[2] = "University";
        locationNames[3] = "Hospital";
        locationNames[4] = "Railway Station";
        locationNames[5] = "Tech Park";

        buildCity();
        addDrivers();
    }

    void buildCity() {
        cityGraph.addEdge(0, 1, 4);
        cityGraph.addEdge(0, 4, 7);
        cityGraph.addEdge(1, 2, 3);
        cityGraph.addEdge(1, 3, 5);
        cityGraph.addEdge(2, 5, 4);
        cityGraph.addEdge(3, 5, 2);
        cityGraph.addEdge(4, 5, 6);
    }

    void addDrivers() {
        drivers.push_back(Driver(101, 0));
        drivers.push_back(Driver(102, 3));
        drivers.push_back(Driver(103, 1));
        drivers.push_back(Driver(104, 4));
    }

    void displayLocations() {
        cout << "\nAVAILABLE LOCATIONS\n";
        cout << "---------------------\n";
        for (auto x : locationNames) {
            cout << x.first
                 << " -> "
                 << x.second
                 << endl;
        }
    }

    void displayDrivers() {
        cout << "\nACTIVE DRIVERS\n";
        cout << "---------------------\n";
        for (auto driver : drivers) {
            if (driver.available) {
                cout << "Driver "
                     << driver.id
                     << " -> "
                     << locationNames[driver.location]
                     << endl;
            }
        }
    }

    priority_queue<
        MatchResult,
        vector<MatchResult>,
        greater<MatchResult>
    >
    findDrivers(int pickupLocation) {
        auto dist = cityGraph.dijkstra(pickupLocation);
        priority_queue<
            MatchResult,
            vector<MatchResult>,
            greater<MatchResult>
        > minHeap;

        for (auto driver : drivers) {
            if (driver.available) {
                MatchResult result;
                result.driverId = driver.id;
                result.location = driver.location;
                result.eta = dist[driver.location];
                minHeap.push(result);
            }
        }
        return minHeap;
    }

    void requestRide(int pickupLocation) {
        auto candidates = findDrivers(pickupLocation);

        if (candidates.empty()) {
            cout << "\nNo drivers available.\n";
            return;
        }

        cout << "\n=================================\n";
        cout << "MATCHING DRIVERS...\n";
        cout << "=================================\n";

        vector<MatchResult> topDrivers;
        while (!candidates.empty()) {
            topDrivers.push_back(candidates.top());
            candidates.pop();
        }

        cout << "\nRanked Drivers:\n\n";
        for (auto d : topDrivers) {
            cout << "Driver "
                 << d.driverId
                 << " | ETA = "
                 << d.eta
                 << " mins\n";
        }

        MatchResult assigned = topDrivers[0];

        cout << "\n---------------------------------\n";
        cout << "ASSIGNED DRIVER : "
             << assigned.driverId
             << endl;
        cout << "ETA : "
             << assigned.eta
             << " mins\n";
        cout << "---------------------------------\n";

        simulateCancellation(topDrivers);
    }

    void simulateCancellation(vector<MatchResult>& topDrivers) {
        char choice;
        cout << "\nSimulate driver cancellation? (y/n): ";
        cin >> choice;

        if (choice != 'y' && choice != 'Y')
            return;

        cout << "\nALERT!\n";
        cout << "Driver "
             << topDrivers[0].driverId
             << " cancelled.\n";

        if (topDrivers.size() < 2) {
            cout << "\nNo backup driver found.\n";
            return;
        }

        MatchResult nextBest = topDrivers[1];

        cout << "\nReassigning ride...\n";
        cout << "\nNEW DRIVER : "
             << nextBest.driverId
             << endl;
        cout << "NEW ETA : "
             << nextBest.eta
             << " mins\n";
    }
};

int main() {
    RideMatchingEngine engine;

    cout << "========================================\n";
    cout << " REAL-TIME RIDE MATCHING ENGINE\n";
    cout << "========================================\n";

    engine.displayLocations();
    engine.displayDrivers();

    int pickup;
    cout << "\nEnter Rider Pickup Location ID : ";
    cin >> pickup;

    if (pickup < 0 || pickup > 5) {
        cout << "\nInvalid location.\n";
        return 0;
    }

    engine.requestRide(pickup);

    cout << "\n========================================\n";
    cout << " END OF SIMULATION\n";
    cout << "========================================\n";

    return 0;
}
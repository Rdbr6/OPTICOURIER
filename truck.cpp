#include "truck.h"
#include <iostream>

using namespace std;

// ─────────────────────────────────────────────
//  initialize
//  Creates one Truck per capacity value given.
//  All trucks start at the depot with empty load.
// ─────────────────────────────────────────────
void TruckManager::initialize(const vector<int>& capacities, int depot) {
    trucks.clear();

    for (int i = 0; i < (int)capacities.size(); i++) {
        Truck t;
        t.id             = i + 1;           // trucks are numbered from 1
        t.capacity       = capacities[i];
        t.currentLoad    = 0;
        t.totalCollected = 0;
        t.depot          = depot;
        t.totalDistance  = 0.0;
        t.totalTime      = 0.0;

        // Route starts at the depot
        t.route.push_back(depot);

        trucks.push_back(t);
    }

    cout << "Initialized " << trucks.size() << " trucks at depot: "
         << CITY_NAMES[depot] << "\n";
}

// ─────────────────────────────────────────────
//  getTrucks
// ─────────────────────────────────────────────
vector<Truck>& TruckManager::getTrucks() {
    return trucks;
}

// ─────────────────────────────────────────────
//  getTruck
// ─────────────────────────────────────────────
Truck& TruckManager::getTruck(int index) {
    return trucks[index];
}
const Truck& TruckManager::getTruck(int index) const {
    return trucks[index];
}

// ─────────────────────────────────────────────
//  getCount
// ─────────────────────────────────────────────
int TruckManager::getCount() const {
    return (int)trucks.size();
}

// ─────────────────────────────────────────────
//  print  (debug)
// ─────────────────────────────────────────────
void TruckManager::print() const {
    cout << "\n=== TRUCKS ===\n";
    for (const Truck& t : trucks) {
        cout << "Truck " << t.id
             << " | capacity: "  << t.capacity
             << " | depot: "     << CITY_NAMES[t.depot]
             << " | collected: " << t.totalCollected
             << " | distance: "  << t.totalDistance << " km"
             << " | time: "      << t.totalTime     << " hours\n";

        cout << "  Route: ";
        for (int i = 0; i < (int)t.route.size(); i++) {
            if (i > 0) cout << " -> ";
            cout << CITY_NAMES[t.route[i]];
        }
        cout << "\n";
    }
}
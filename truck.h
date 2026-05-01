#ifndef TRUCK_H
#define TRUCK_H

#include "graph.h"
#include <vector>
#include <string>

// ─────────────────────────────────────────────
//  TRUCK
//  Represents a single truck in the simulation.
//  A truck starts at the depot, collects collets
//  from cities, returns to depot when full,
//  and keeps going until all collets are collected.
// ─────────────────────────────────────────────
struct Truck {
    int id;                         // truck number (1, 2, 3...)
    int capacity;                   // maximum collets it can carry
    int currentLoad;                // how many collets it currently carries
    int totalCollected;             // total collets collected across all trips
    int depot;                      // index of the starting/return city

    double totalDistance;           // total km driven across all trips
    double totalTime;               // total hours driven across all trips

    // The full route across all trips as a flat list of city indices
    // depot returns are included naturally in the sequence
    // e.g: 0 -> 8 -> 6 -> 0 -> 1 -> 3 -> 0
    std::vector<int> route;

    // Cities assigned to this truck to collect from
    std::vector<int> assignedCities;

    std::vector<CityDemand> truckDemands;
};

// ─────────────────────────────────────────────
//  TRUCK MANAGER
//  Handles creation and basic operations on trucks
// ─────────────────────────────────────────────
class TruckManager {
public:
    // Creates x trucks with given capacities, all starting from depot
    void initialize(const std::vector<int>& capacities, int depot);

    // Returns all trucks
    std::vector<Truck>& getTrucks();

    // Returns a single truck by index
    Truck& getTruck(int index);
    const Truck& getTruck(int index) const;

    // Returns number of trucks
    int getCount() const;

    // Prints a summary of all trucks (for debugging)
    void print() const;

private:
    std::vector<Truck> trucks;
};

#endif // TRUCK_H
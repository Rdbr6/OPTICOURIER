#ifndef ROUTER_H
#define ROUTER_H

#include "graph.h"
#include "bellman_ford.h"
#include "truck.h"
#include <vector>
#include <map>

// ─────────────────────────────────────────────
//  ROUTER
//  Solves the Capacitated Vehicle Routing Problem.
//  Assigns cities to trucks and simulates all trips
//  until every collet is collected.
// ─────────────────────────────────────────────
class Router {
public:
    // Main entry point.
    // Takes the truck manager, Bellman-Ford results,
    // all city demands, depot index, and optimization mode ('T' or 'D')
    void solve(TruckManager& tm,
               const BellmanFord& bf,
               std::vector<CityDemand>& demands,
               int depot,
               char mode);

private:
    // ── PHASE 1 — Assignment ──

    // Assigns cities to trucks using Clarke-Wright savings algorithm
    void assignCities(TruckManager& tm,
                      const BellmanFord& bf,
                      std::vector<CityDemand>& demands,
                      int depot,
                      char mode);

    // ── PHASE 2 — Trip Simulation ──

    // Simulates all trips for all trucks until all collets collected
    void simulateTrips(TruckManager& tm,
                       const BellmanFord& bf,
                       std::vector<CityDemand>& demands,
                       int depot,
                       char mode);

    // Simulates one full trip for a single truck
    // Returns true if the truck collected anything
    bool simulateOneTripForTruck(Truck& truck,
                                 const BellmanFord& bf,
                                 std::vector<CityDemand>& demands,
                                 char mode);

    // ── PHASE 3 — Optimization ──

    // Applies 2-opt local search to improve a truck's assigned city order
    void twoOpt(Truck& truck,
                const BellmanFord& bf,
                char mode);

    // ── HELPERS ──

    // Returns the cost (distance or time) between two cities based on mode
    double getCost(int from, int to, const BellmanFord& bf, char mode) const;

    // Returns total cost of traveling through a sequence of cities
    double routeCost(const std::vector<int>& cities,
                     int depot,
                     const BellmanFord& bf,
                     char mode) const;
};

#endif // ROUTER_H
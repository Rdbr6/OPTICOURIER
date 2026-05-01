#include "router.h"
#include <iostream>
#include <algorithm>
#include <numeric>

using namespace std;

// ─────────────────────────────────────────────
//  getCost
// ─────────────────────────────────────────────
double Router::getCost(int from, int to, const BellmanFord& bf, char mode) const {
    if (mode == 'T')
        return bf.getTime(from, to);
    else
        return bf.getDistance(from, to);
}

// ─────────────────────────────────────────────
//  routeCost
// ─────────────────────────────────────────────
double Router::routeCost(const vector<int>& cities, int depot,
                         const BellmanFord& bf, char mode) const {
    if (cities.empty()) return 0.0;

    double cost = getCost(depot, cities[0], bf, mode);
    for (int i = 0; i < (int)cities.size() - 1; i++)
        cost += getCost(cities[i], cities[i + 1], bf, mode);
    cost += getCost(cities.back(), depot, bf, mode);
    return cost;
}

// ─────────────────────────────────────────────
//  twoOpt
// ─────────────────────────────────────────────
void Router::twoOpt(Truck& truck, const BellmanFord& bf, char mode) {
    vector<int>& cities = truck.assignedCities;
    int n = (int)cities.size();
    if (n < 2) return;

    bool improved = true;
    while (improved) {
        improved = false;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                vector<int> newCities = cities;
                reverse(newCities.begin() + i, newCities.begin() + j + 1);

                double oldCost = routeCost(cities,    truck.depot, bf, mode);
                double newCost = routeCost(newCities, truck.depot, bf, mode);

                if (newCost < oldCost) {
                    cities   = newCities;
                    improved = true;
                }
            }
        }
    }
}

// ─────────────────────────────────────────────
//  assignCities
//  Assigns cities to trucks using Clarke-Wright.
//  Each truck gets its own merge budget based
//  on its own capacity.
// ─────────────────────────────────────────────
void Router::assignCities(TruckManager& tm, const BellmanFord& bf,
                           vector<CityDemand>& demands, int depot, char mode) {

    // ── STEP 1: Calculate total collets and each truck's fair share ──
    int totalCollets = 0;
    for (auto& d : demands)
        totalCollets += d.collets;

    int totalCapacity = 0;
    for (int i = 0; i < tm.getCount(); i++)
        totalCapacity += tm.getTruck(i).capacity;

    // Each truck's share is proportional to its capacity
    // share[i] = how many collets truck i should collect in total
    vector<int> share(tm.getCount());
    int assigned = 0;
    for (int i = 0; i < tm.getCount(); i++) {
        if (i == tm.getCount() - 1) {
            // Last truck gets the remainder to avoid rounding errors
            share[i] = totalCollets - assigned;
        } else {
            share[i] = (int)((double)tm.getTruck(i).capacity
                       / totalCapacity * totalCollets);
            assigned += share[i];
        }
    }

    cout << "Total collets: " << totalCollets << "\n";
    for (int i = 0; i < tm.getCount(); i++)
        cout << "Truck " << i + 1 << " quota: " << share[i] << " collets\n";

    // ── STEP 2: Assign city visits to trucks based on quota ──
    // For each city, split its collets across trucks proportionally
    // We track how many collets each truck is responsible for per city
    // using a separate demand copy per truck

    // truckDemands[t] = list of (cityIndex, collets) for truck t
    vector<vector<CityDemand>> truckDemands(tm.getCount());

    for (auto& d : demands) {
        int remaining = d.collets;
        int city = d.cityIndex;

        for (int t = 0; t < tm.getCount() && remaining > 0; t++) {
            if (share[t] <= 0) continue;

            // How many collets should this truck take from this city?
            int take = min(remaining, share[t]);
            truckDemands[t].push_back({city, take});
            share[t]  -= take;
            remaining -= take;
        }

        // If any collets still unassigned, give to last truck
        if (remaining > 0) {
            truckDemands[tm.getCount() - 1].push_back({city, remaining});
        }
    }

    // ── STEP 3: Order each truck's cities by proximity (nearest neighbor) ──
    for (int t = 0; t < tm.getCount(); t++) {
        if (truckDemands[t].empty()) continue;

        vector<CityDemand> ordered;
        vector<bool> visited(truckDemands[t].size(), false);
        int currentCity = depot;

        while (ordered.size() < truckDemands[t].size()) {
            double bestCost = INF;
            int bestIdx = -1;

            for (int i = 0; i < (int)truckDemands[t].size(); i++) {
                if (visited[i]) continue;
                double cost = getCost(currentCity,
                                      truckDemands[t][i].cityIndex,
                                      bf, mode);
                if (cost < bestCost) {
                    bestCost = cost;
                    bestIdx  = i;
                }
            }

            if (bestIdx == -1) break;
            visited[bestIdx] = true;
            ordered.push_back(truckDemands[t][bestIdx]);
            currentCity = truckDemands[t][bestIdx].cityIndex;
        }

        truckDemands[t] = ordered;

        // Set assigned cities on the truck
        for (auto& cd : truckDemands[t])
            tm.getTruck(t).assignedCities.push_back(cd.cityIndex);

        // Apply 2-opt
        twoOpt(tm.getTruck(t), bf, mode);
    }

    // ── STEP 4: Store per-truck demands so simulator knows quotas ──
    // We update the global demands to reflect per-truck responsibility
    // by storing truckDemands in each truck for the simulator to use
    for (int t = 0; t < tm.getCount(); t++)
        tm.getTruck(t).truckDemands = truckDemands[t];
}

// ─────────────────────────────────────────────
//  simulateOneTripForTruck
//  Sends truck out, visits cities collecting
//  collets, returns to depot when full or done.
// ─────────────────────────────────────────────
bool Router::simulateOneTripForTruck(Truck& truck, const BellmanFord& bf,
                                      vector<CityDemand>& demands, char mode) {
    bool collectedAnything = false;
    truck.currentLoad = 0;
    int currentCity = truck.depot;

    for (auto& td : truck.truckDemands) {
        int cityIndex = td.cityIndex;

        // Find remaining collets in global demands for this city
        CityDemand* globalDemand = nullptr;
        for (auto& d : demands)
            if (d.cityIndex == cityIndex) { globalDemand = &d; break; }

        if (!globalDemand || globalDemand->collets <= 0) continue;

        // This truck's remaining quota for this city
        CityDemand* myDemand = nullptr;
        for (auto& d : truck.truckDemands)
            if (d.cityIndex == cityIndex) { myDemand = &d; break; }

        if (!myDemand || myDemand->collets <= 0) continue;

        // Collect up to capacity, quota, and available collets
        int canCollect = min({globalDemand->collets,
                              myDemand->collets,
                              truck.capacity - truck.currentLoad});
        if (canCollect <= 0) continue;

        // Travel to city
        vector<int> path;
        if (mode == 'T')
            path = bf.getTimePath(currentCity, cityIndex);
        else
            path = bf.getDistancePath(currentCity, cityIndex);

        for (int i = 1; i < (int)path.size(); i++)
            truck.route.push_back(path[i]);

        truck.totalDistance  += bf.getDistance(currentCity, cityIndex);
        truck.totalTime      += bf.getTime(currentCity, cityIndex);

        globalDemand->collets -= canCollect;
        myDemand->collets     -= canCollect;
        truck.currentLoad     += canCollect;
        truck.totalCollected  += canCollect;
        collectedAnything      = true;
        currentCity            = cityIndex;

        // If full, return to depot
        if (truck.currentLoad >= truck.capacity) {
            vector<int> returnPath;
            if (mode == 'T')
                returnPath = bf.getTimePath(currentCity, truck.depot);
            else
                returnPath = bf.getDistancePath(currentCity, truck.depot);

            for (int i = 1; i < (int)returnPath.size(); i++)
                truck.route.push_back(returnPath[i]);

            truck.totalDistance += bf.getDistance(currentCity, truck.depot);
            truck.totalTime     += bf.getTime(currentCity, truck.depot);
            currentCity          = truck.depot;
            truck.currentLoad    = 0;
        }
    }

    // Return to depot if not already there
    if (currentCity != truck.depot && collectedAnything) {
        vector<int> returnPath;
        if (mode == 'T')
            returnPath = bf.getTimePath(currentCity, truck.depot);
        else
            returnPath = bf.getDistancePath(currentCity, truck.depot);

        for (int i = 1; i < (int)returnPath.size(); i++)
            truck.route.push_back(returnPath[i]);

        truck.totalDistance += bf.getDistance(currentCity, truck.depot);
        truck.totalTime     += bf.getTime(currentCity, truck.depot);
    }

    return collectedAnything;
}

// ─────────────────────────────────────────────
//  simulateTrips
//  Keeps sending trucks out until all collets
//  are collected.
// ─────────────────────────────────────────────
void Router::simulateTrips(TruckManager& tm, const BellmanFord& bf,
                            vector<CityDemand>& demands, int depot, char mode) {
    bool anyRemaining = true;
    while (anyRemaining) {
        anyRemaining = false;

        for (int i = 0; i < tm.getCount(); i++)
            simulateOneTripForTruck(tm.getTruck(i), bf, demands, mode);

        // Check if any collets remain
        for (auto& d : demands)
            if (d.collets > 0) { anyRemaining = true; break; }
    }
}

// ─────────────────────────────────────────────
//  solve
// ─────────────────────────────────────────────
void Router::solve(TruckManager& tm, const BellmanFord& bf,
                   vector<CityDemand>& demands, int depot, char mode) {
    cout << "\nAssigning cities to trucks...\n";
    assignCities(tm, bf, demands, depot, mode);

    cout << "Simulating trips...\n";
    simulateTrips(tm, bf, demands, depot, mode);

    cout << "Routing complete.\n";
}
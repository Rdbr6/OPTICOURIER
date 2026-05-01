#ifndef OUTPUT_H
#define OUTPUT_H

#include "truck.h"
#include "bellman_ford.h"
#include <vector>

// ─────────────────────────────────────────────
//  OUTPUT
//  Handles all result printing for the simulation.
// ─────────────────────────────────────────────
class Output {
public:
    // Prints the full simulation results for all trucks
    void printResults(const TruckManager& tm,
                      char mode) const;

    // Exports all route data to a JSON file for visualization
    void exportJSON(const TruckManager& tm,
                    char mode,
                    const std::string& filename) const;

private:
    // Prints the result for a single truck
    void printTruck(const Truck& truck,
                    char mode) const;

    // Returns the makespan — the time/distance of the
    // slowest/longest truck since all drive simultaneously
    double getMakespan(const TruckManager& tm,
                       char mode) const;
};

#endif // OUTPUT_H
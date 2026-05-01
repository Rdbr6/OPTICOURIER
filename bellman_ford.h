#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H

#include "graph.h"
#include <vector>

// ─────────────────────────────────────────────
//  BELLMAN FORD RESULT
//  Stores the output of one Bellman-Ford run
//  from a single source city.
// ─────────────────────────────────────────────
struct BellmanFordResult {
    int source;                     // the city we ran Bellman-Ford from
    std::vector<double> dist;       // dist[i]  = shortest distance (km) to city i
    std::vector<double> time;       // time[i]  = shortest time (hours) to city i
    std::vector<int>    prevDist;   // prevDist[i] = previous city on shortest distance path to i
    std::vector<int>    prevTime;   // prevTime[i] = previous city on shortest time path to i
};

// ─────────────────────────────────────────────
//  BELLMAN FORD CLASS
// ─────────────────────────────────────────────
class BellmanFord {
public:
    // Runs Bellman-Ford from every city in the graph.
    // Call this once at the start of the program.
    void computeAll(const Graph& graph);

    // Returns the shortest DISTANCE path from city 'from' to city 'to'
    // as an ordered list of city indices.
    std::vector<int> getDistancePath(int from, int to) const;

    // Returns the shortest TIME path from city 'from' to city 'to'
    // as an ordered list of city indices.
    std::vector<int> getTimePath(int from, int to) const;

    // Returns the shortest distance (km) between two cities
    double getDistance(int from, int to) const;

    // Returns the shortest time (hours) between two cities
    double getTime(int from, int to) const;

private:
    // One BellmanFordResult per source city (50 total)
    std::vector<BellmanFordResult> results;

    // Runs Bellman-Ford from a single source city
    BellmanFordResult runFrom(int source, const std::vector<Edge>& edges) const;

    // Reconstructs a path from source to target using a prev[] array
    std::vector<int> reconstructPath(int source, int target, const std::vector<int>& prev) const;
};

#endif // BELLMAN_FORD_H
#include "bellman_ford.h"
#include <iostream>
#include <algorithm>

using namespace std;

// ─────────────────────────────────────────────
//  computeAll
//  Runs Bellman-Ford from every city.
//  Stores 50 results in the results vector.
// ─────────────────────────────────────────────
void BellmanFord::computeAll(const Graph& graph) {
    const vector<Edge>& edges = graph.getEdges();
    results.clear();
    results.resize(CITY_COUNT);

    for (int i = 0; i < CITY_COUNT; i++) {
        results[i] = runFrom(i, edges);
    }

    cout << "Bellman-Ford complete. Shortest paths computed from all " 
         << CITY_COUNT << " cities.\n";
}

// ─────────────────────────────────────────────
//  runFrom
//  Core Bellman-Ford algorithm from one source.
//  Runs V-1 relaxation passes over all edges.
// ─────────────────────────────────────────────
BellmanFordResult BellmanFord::runFrom(int source, const vector<Edge>& edges) const {
    BellmanFordResult result;
    result.source = source;

    // Initialize all distances and times to infinity
    result.dist.assign(CITY_COUNT, INF);
    result.time.assign(CITY_COUNT, INF);

    // Initialize all previous cities to -1 (no path yet)
    result.prevDist.assign(CITY_COUNT, -1);
    result.prevTime.assign(CITY_COUNT, -1);

    // Distance and time from source to itself is 0
    result.dist[source] = 0.0;
    result.time[source] = 0.0;

    // ── RELAXATION ──
    // Repeat V-1 times (49 times for 50 cities)
    for (int pass = 0; pass < CITY_COUNT - 1; pass++) {
        bool updated = false;

        for (const Edge& e : edges) {

            // Relax distance
            if (result.dist[e.from] < INF) {
                double newDist = result.dist[e.from] + e.distance;
                if (newDist < result.dist[e.to]) {
                    result.dist[e.to]     = newDist;
                    result.prevDist[e.to] = e.from;
                    updated = true;
                }
            }

            // Relax time
            if (result.time[e.from] < INF) {
                double newTime = result.time[e.from] + e.time;
                if (newTime < result.time[e.to]) {
                    result.time[e.to]     = newTime;
                    result.prevTime[e.to] = e.from;
                    updated = true;
                }
            }
        }

        // Early exit — if nothing was updated this pass,
        // no future pass will change anything either
        if (!updated) break;
    }

    return result;
}

// ─────────────────────────────────────────────
//  reconstructPath
//  Follows prev[] backwards from target to source,
//  then reverses to get the forward path.
// ─────────────────────────────────────────────
vector<int> BellmanFord::reconstructPath(int source, int target, const vector<int>& prev) const {
    vector<int> path;
    int current = target;

    // Walk backwards through prev[] until we reach the source
    while (current != -1) {
        path.push_back(current);
        if (current == source) break;
        current = prev[current];

        // Safety check — if we loop more than CITY_COUNT times
        // something is wrong (disconnected graph etc.)
        if ((int)path.size() > CITY_COUNT) {
            cout << "WARNING: Could not reconstruct path from "
                 << CITY_NAMES[source] << " to "
                 << CITY_NAMES[target] << "\n";
            return {};
        }
    }

    // Reverse to get source -> target order
    reverse(path.begin(), path.end());
    return path;
}

// ─────────────────────────────────────────────
//  getDistancePath
// ─────────────────────────────────────────────
vector<int> BellmanFord::getDistancePath(int from, int to) const {
    return reconstructPath(from, to, results[from].prevDist);
}

// ─────────────────────────────────────────────
//  getTimePath
// ─────────────────────────────────────────────
vector<int> BellmanFord::getTimePath(int from, int to) const {
    return reconstructPath(from, to, results[from].prevTime);
}

// ─────────────────────────────────────────────
//  getDistance
// ─────────────────────────────────────────────
double BellmanFord::getDistance(int from, int to) const {
    return results[from].dist[to];
}

// ─────────────────────────────────────────────
//  getTime
// ─────────────────────────────────────────────
double BellmanFord::getTime(int from, int to) const {
    return results[from].time[to];
}
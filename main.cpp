#include <iostream>
#include <fstream>
#include <sstream>
#include "graph.h"
#include "bellman_ford.h"
#include "truck.h"
#include "router.h"
#include "output.h"

using namespace std;

int main() {
    // ─────────────────────────────────────────────
    //  STEP 1 — Load the graph
    // ─────────────────────────────────────────────
    Graph graph;
    if (!graph.loadFromFile("map.txt")) {
        cerr << "Failed to load map.txt. Exiting.\n";
        return 1;
    }

    // ─────────────────────────────────────────────
    //  STEP 2 — Run Bellman-Ford from all cities
    // ─────────────────────────────────────────────
    BellmanFord bf;
    bf.computeAll(graph);

    // ─────────────────────────────────────────────
    //  STEP 3 — Read input.txt
    // ─────────────────────────────────────────────
    ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        cerr << "ERROR: Could not open input.txt\n";
        return 1;
    }

    // Read depot city
    string depotName;
    getline(inputFile, depotName);
    // Trim whitespace
    auto trim = [](string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end   = s.find_last_not_of(" \t\r\n");
        s = (start == string::npos) ? "" : s.substr(start, end - start + 1);
    };
    trim(depotName);

    int depot = graph.getCityIndex(depotName);
    if (depot == -1) {
        cerr << "ERROR: Unknown depot city '" << depotName << "'\n";
        return 1;
    }

    // Read number of trucks and optimization mode
    int numTrucks;
    char mode;
    inputFile >> numTrucks >> mode;
    inputFile.ignore();

    if (mode != 'T' && mode != 'D') {
        cerr << "ERROR: Mode must be T (time) or D (distance). Got: " << mode << "\n";
        return 1;
    }

    // Read truck capacities
    vector<int> capacities;
    string capsLine;
    getline(inputFile, capsLine);
    stringstream capsStream(capsLine);
    int cap;
    while (capsStream >> cap)
        capacities.push_back(cap);

    if ((int)capacities.size() != numTrucks) {
        cerr << "ERROR: Expected " << numTrucks << " truck capacities, got "
             << capacities.size() << "\n";
        return 1;
    }

    // Read city demands
    vector<CityDemand> demands;
    string demandLine;
    while (getline(inputFile, demandLine)) {
        trim(demandLine);
        if (demandLine.empty()) continue;

        stringstream ds(demandLine);
        string cityName;
        int collets;

        // Format: CityName | collets
        getline(ds, cityName, '|');
        ds >> collets;
        trim(cityName);

        int cityIdx = graph.getCityIndex(cityName);
        if (cityIdx == -1) {
            cerr << "WARNING: Unknown city '" << cityName << "' in demands — skipping.\n";
            continue;
        }

        demands.push_back({cityIdx, collets});
    }

    inputFile.close();

    if (demands.empty()) {
        cerr << "ERROR: No valid city demands found in input.txt\n";
        return 1;
    }

    // ─────────────────────────────────────────────
    //  STEP 4 — Initialize trucks
    // ─────────────────────────────────────────────
    TruckManager tm;
    tm.initialize(capacities, depot);

    // ─────────────────────────────────────────────
    //  STEP 5 — Solve routing problem
    // ─────────────────────────────────────────────
    Router router;
    router.solve(tm, bf, demands, depot, mode);

    // ─────────────────────────────────────────────
    //  STEP 6 — Print results
    // ─────────────────────────────────────────────
    Output output;
    output.printResults(tm, mode);
    output.exportJSON(tm, mode, "routes.json");

    return 0;
}
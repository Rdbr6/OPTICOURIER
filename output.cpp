#include "output.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

// ─────────────────────────────────────────────
//  getMakespan
//  Since all trucks drive simultaneously,
//  the total elapsed time/distance is determined
//  by the slowest/longest truck.
// ─────────────────────────────────────────────
double Output::getMakespan(const TruckManager& tm, char mode) const {
    double makespan = 0.0;
    for (int i = 0; i < tm.getCount(); i++) {
        const Truck& t = tm.getTruck(i);
        double value = (mode == 'T') ? t.totalTime : t.totalDistance;
        if (value > makespan)
            makespan = value;
    }
    return makespan;
}

// ─────────────────────────────────────────────
//  printTruck
//  Prints the full result for a single truck.
// ─────────────────────────────────────────────
void Output::printTruck(const Truck& truck, char mode) const {
    cout << "Truck " << truck.id
         << " (capacity: " << truck.capacity << "):\n";

    // Print full route
    cout << "  Route: ";
    for (int i = 0; i < (int)truck.route.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << CITY_NAMES[truck.route[i]];
    }
    cout << "\n";

    // Print stats
    cout << fixed << setprecision(2);
    cout << "  Total collets collected : " << truck.totalCollected << "\n";
    cout << "  Total distance          : " << truck.totalDistance << " km\n";
    cout << "  Total time              : " << truck.totalTime << " hours\n";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  printResults
//  Prints results for all trucks and the
//  overall makespan at the end.
// ─────────────────────────────────────────────
void Output::printResults(const TruckManager& tm, char mode) const {
    cout << "\n";
    cout << "========================================\n";
    cout << "  OPTIMIZATION MODE: ";
    if (mode == 'T') cout << "TIME\n";
    else             cout << "DISTANCE\n";
    cout << "========================================\n\n";

    // Print each truck
    for (int i = 0; i < tm.getCount(); i++)
        printTruck(tm.getTruck(i), mode);

    // Print overall makespan
    double makespan = getMakespan(tm, mode);
    double totalDist = 0.0;
    double totalTime = 0.0;
    for (int i = 0; i < tm.getCount(); i++) {
        totalDist += tm.getTruck(i).totalDistance;
        totalTime += tm.getTruck(i).totalTime;
    }

    cout << "========================================\n";
    if (mode == 'T') {
        cout << "  TOTAL ELAPSED TIME (MAKESPAN) : "
             << fixed << setprecision(2) << makespan << " hours\n";
    } else {
        cout << "  LONGEST SINGLE ROUTE          : "
             << fixed << setprecision(2) << makespan << " km\n";
    }
    cout << "  TOTAL DISTANCE ALL TRUCKS     : "
         << fixed << setprecision(2) << totalDist << " km\n";
    cout << "  TOTAL TIME ALL TRUCKS         : "
         << fixed << setprecision(2) << totalTime << " hours\n";
    cout << "========================================\n";
}

// ─────────────────────────────────────────────
//  exportJSON
//  Writes all truck routes and stats to a
//  JSON file for the HTML visualization.
// ─────────────────────────────────────────────
void Output::exportJSON(const TruckManager& tm, char mode,
                        const std::string& filename) const {
    ofstream f(filename);
    if (!f.is_open()) {
        cerr << "ERROR: Could not write " << filename << "\n";
        return;
    }

    f << "{\n";
    f << "  \"mode\": \"" << (mode == 'T' ? "TIME" : "DISTANCE") << "\",\n";
    f << "  \"makespan\": " << fixed << setprecision(2)
      << getMakespan(tm, mode) << ",\n";

    // ── City coordinates (approximate geographic positions) ──
    // Normalized to a 0-1 scale based on Romania's bounding box
    // Longitude: 20.2 (west) to 29.7 (east)
    // Latitude:  43.6 (south) to 48.3 (north)
    auto normLon = [](double lon) { return (lon - 20.2) / (29.7 - 20.2); };
    auto normLat = [](double lat) { return 1.0 - (lat - 43.6) / (48.3 - 43.6); };

    // city index → {longitude, latitude}
    double coords[CITY_COUNT][2] = {
        {26.10, 44.43},  // 0  Bucuresti
        {23.59, 46.77},  // 1  Cluj-Napoca
        {21.23, 45.75},  // 2  Timisoara
        {27.60, 47.16},  // 3  Iasi
        {28.65, 44.18},  // 4  Constanta
        {23.79, 44.32},  // 5  Craiova
        {25.58, 45.65},  // 6  Brasov
        {28.05, 45.43},  // 7  Galati
        {26.02, 44.94},  // 8  Ploiesti
        {21.93, 47.07},  // 9  Oradea
        {27.97, 45.27},  // 10 Braila
        {21.32, 46.17},  // 11 Arad
        {24.87, 44.85},  // 12 Pitesti
        {24.15, 45.80},  // 13 Sibiu
        {26.91, 46.57},  // 14 Bacau
        {24.55, 46.55},  // 15 Targu Mures
        {23.58, 47.66},  // 16 Baia Mare
        {26.82, 45.15},  // 17 Buzau
        {22.88, 47.79},  // 18 Satu Mare
        {26.63, 47.75},  // 19 Botosani
        {24.37, 45.10},  // 20 Ramnicu Valcea
        {26.25, 47.65},  // 21 Suceava
        {26.37, 46.93},  // 22 Piatra Neamt
        {22.65, 44.63},  // 23 Drobeta-Turnu Severin
        {23.28, 45.05},  // 24 Targu Jiu
        {29.00, 45.18},  // 25 Tulcea
        {25.33, 43.97},  // 26 Alexandria
        {22.90, 45.88},  // 27 Deva
        {27.37, 44.56},  // 28 Slobozia
        {21.88, 45.30},  // 29 Resita
        {25.45, 44.93},  // 30 Targoviste
        {27.18, 45.70},  // 31 Focsani
        {24.50, 47.13},  // 32 Bistrita
        {25.97, 43.90},  // 33 Giurgiu
        {27.73, 46.64},  // 34 Vaslui
        {23.87, 47.15},  // 35 Dej
        {24.35, 46.16},  // 36 Medias
        {26.78, 46.25},  // 37 Onesti
        {25.80, 46.37},  // 38 Miercurea Ciuc
        {25.79, 45.87},  // 39 Sfantu Gheorghe
        {23.57, 46.07},  // 40 Alba Iulia
        {23.05, 47.20},  // 41 Zalau
        {23.78, 46.57},  // 42 Turda
        {21.90, 45.69},  // 43 Lugoj
        {22.91, 45.75},  // 44 Hunedoara
        {26.92, 46.92},  // 45 Roman
        {25.03, 45.27},  // 46 Campulung
        {25.55, 45.35},  // 47 Sinaia
        {28.06, 44.34},  // 48 Cernavoda
        {28.58, 43.82}   // 49 Mangalia
    };

    // ── Export city list ──
    f << "  \"cities\": [\n";
    for (int i = 0; i < CITY_COUNT; i++) {
        f << "    {\"name\": \"" << CITY_NAMES[i] << "\","
          << " \"x\": " << fixed << setprecision(4) << normLon(coords[i][0]) << ","
          << " \"y\": " << fixed << setprecision(4) << normLat(coords[i][1]) << "}";
        if (i < CITY_COUNT - 1) f << ",";
        f << "\n";
    }
    f << "  ],\n";

    // ── Export trucks ──
    f << "  \"trucks\": [\n";
    for (int i = 0; i < tm.getCount(); i++) {
        const Truck& t = tm.getTruck(i);
        f << "    {\n";
        f << "      \"id\": " << t.id << ",\n";
        f << "      \"capacity\": " << t.capacity << ",\n";
        f << "      \"totalCollected\": " << t.totalCollected << ",\n";
        f << "      \"totalDistance\": " << fixed << setprecision(2)
          << t.totalDistance << ",\n";
        f << "      \"totalTime\": " << fixed << setprecision(2)
          << t.totalTime << ",\n";
        f << "      \"route\": [";
        for (int j = 0; j < (int)t.route.size(); j++) {
            f << t.route[j];
            if (j < (int)t.route.size() - 1) f << ", ";
        }
        f << "]\n";
        f << "    }";
        if (i < tm.getCount() - 1) f << ",";
        f << "\n";
    }
    f << "  ]\n";
    f << "}\n";

    f.close();
    cout << "Routes exported to " << filename << "\n";
}
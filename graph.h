#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>

// ─────────────────────────────────────────────
//  CONSTANTS
// ─────────────────────────────────────────────
const int CITY_COUNT = 50;
const double HIGHWAY_SPEED = 120.0;  // km/h
const double NORMAL_SPEED  = 80.0;   // km/h
const double INF = 1e18;             // "infinity" for unreachable paths

// ─────────────────────────────────────────────
//  CITY NAMES
//  Index 0..49 maps to a Romanian city name
// ─────────────────────────────────────────────
const std::string CITY_NAMES[CITY_COUNT] = {
    "Bucuresti",    // 0
    "Cluj-Napoca",  // 1
    "Timisoara",    // 2
    "Iasi",         // 3
    "Constanta",    // 4
    "Craiova",      // 5
    "Brasov",       // 6
    "Galati",       // 7
    "Ploiesti",     // 8
    "Oradea",       // 9
    "Braila",       // 10
    "Arad",         // 11
    "Pitesti",      // 12
    "Sibiu",        // 13
    "Bacau",        // 14
    "Targu Mures",  // 15
    "Baia Mare",    // 16
    "Buzau",        // 17
    "Satu Mare",    // 18
    "Botosani",     // 19
    "Ramnicu Valcea", // 20
    "Suceava",      // 21
    "Piatra Neamt", // 22
    "Drobeta-Turnu Severin", // 23
    "Targu Jiu",    // 24
    "Tulcea",       // 25
    "Alexandria",   // 26
    "Deva",         // 27
    "Slobozia",     // 28
    "Resita",       // 29
    "Targoviste",   // 30
    "Focsani",      // 31
    "Bistrita",     // 32
    "Giurgiu",      // 33
    "Vaslui",       // 34
    "Dej",          // 35
    "Medias",       // 36
    "Onesti",       // 37
    "Miercurea Ciuc", // 38
    "Sfantu Gheorghe", // 39
    "Alba Iulia",   // 40
    "Zalau",        // 41
    "Turda",        // 42
    "Lugoj",        // 43
    "Hunedoara",    // 44
    "Roman",        // 45
    "Campulung",    // 46
    "Sinaia",       // 47
    "Cernavoda",    // 48
    "Mangalia"      // 49
};

// ─────────────────────────────────────────────
//  ROAD TYPE
// ─────────────────────────────────────────────
enum class RoadType {
    HIGHWAY,  // H — 120 km/h
    NORMAL    // N — 80 km/h
};

// ─────────────────────────────────────────────
//  EDGE
//  Represents a directed road from one city to another.
//  Both distance (km) and time (hours) are stored.
// ─────────────────────────────────────────────
struct Edge {
    int     from;
    int     to;
    double  distance;   // km
    double  time;       // hours = distance / speed
    RoadType type;
};

// ─────────────────────────────────────────────
//  CITY DEMAND
//  Represents a city that has collets to collect
// ─────────────────────────────────────────────
struct CityDemand {
    int cityIndex;
    int collets;
};

// ─────────────────────────────────────────────
//  GRAPH
// ─────────────────────────────────────────────
class Graph {
public:
    // Loads the graph from a .txt file.
    // Returns true on success, false if file cannot be opened.
    bool loadFromFile(const std::string& filename);

    // Returns all edges in the graph (directed, so each road appears twice)
    const std::vector<Edge>& getEdges() const;

    // Returns the index of a city by name (-1 if not found)
    int getCityIndex(const std::string& name) const;

    // Returns the name of a city by index
    std::string getCityName(int index) const;

    // Prints the graph to console (for debugging)
    void print() const;

private:
    std::vector<Edge> edges;  // all directed edges

    // Computes travel time from distance and road type
    static double computeTime(double distance, RoadType type);
};

#endif // GRAPH_H
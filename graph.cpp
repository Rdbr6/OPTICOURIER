#include "graph.h"
#include <fstream>
#include <sstream>
#include <iostream>

// ─────────────────────────────────────────────
//  PRIVATE HELPER — computeTime
// ─────────────────────────────────────────────
double Graph::computeTime(double distance, RoadType type) {
    if (type == RoadType::HIGHWAY)
        return distance / HIGHWAY_SPEED;
    else
        return distance / NORMAL_SPEED;
}

// ─────────────────────────────────────────────
//  loadFromFile
//  Reads map.txt line by line.
//  Expected format per line:
//  <cityA> | <cityB> | <distance> | <H or N>
// ─────────────────────────────────────────────
bool Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ERROR: Could not open file: " << filename << "\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {

        // Skip empty lines or comment lines starting with #
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream ss(line);
        std::string cityA, cityB, roadTypeStr;
        double distance;
        char delimiter;

        // Parse: CityA | CityB | distance | H/N
        std::getline(ss, cityA, '|');
        std::getline(ss, cityB, '|');
        ss >> distance >> delimiter >> roadTypeStr;

        // Trim whitespace from city names
        auto trim = [](std::string& s) {
            size_t start = s.find_first_not_of(" \t\r\n");
            size_t end   = s.find_last_not_of(" \t\r\n");
            s = (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
        };
        trim(cityA);
        trim(cityB);
        trim(roadTypeStr);

        // Validate city names
        int indexA = getCityIndex(cityA);
        int indexB = getCityIndex(cityB);
        if (indexA == -1) {
            std::cerr << "WARNING: Unknown city '" << cityA << "' — skipping line.\n";
            continue;
        }
        if (indexB == -1) {
            std::cerr << "WARNING: Unknown city '" << cityB << "' — skipping line.\n";
            continue;
        }

        // Parse road type
        RoadType type;
        if (roadTypeStr == "H")
            type = RoadType::HIGHWAY;
        else if (roadTypeStr == "N")
            type = RoadType::NORMAL;
        else {
            std::cerr << "WARNING: Unknown road type '" << roadTypeStr << "' — skipping line.\n";
            continue;
        }

        double time = computeTime(distance, type);

        // Add both directions (undirected graph)
        edges.push_back({indexA, indexB, distance, time, type});
        edges.push_back({indexB, indexA, distance, time, type});
    }

    file.close();
    return true;
}

// ─────────────────────────────────────────────
//  getEdges
// ─────────────────────────────────────────────
const std::vector<Edge>& Graph::getEdges() const {
    return edges;
}

// ─────────────────────────────────────────────
//  getCityIndex
//  Searches CITY_NAMES[] for the given name.
//  Returns -1 if not found.
// ─────────────────────────────────────────────
int Graph::getCityIndex(const std::string& name) const {
    for (int i = 0; i < CITY_COUNT; i++) {
        if (CITY_NAMES[i] == name)
            return i;
    }
    return -1;
}

// ─────────────────────────────────────────────
//  getCityName
// ─────────────────────────────────────────────
std::string Graph::getCityName(int index) const {
    if (index < 0 || index >= CITY_COUNT)
        return "UNKNOWN";
    return CITY_NAMES[index];
}

// ─────────────────────────────────────────────
//  print  (debug)
// ─────────────────────────────────────────────
void Graph::print() const {
    std::cout << "Graph has " << edges.size() / 2 << " roads ("
              << edges.size() << " directed edges):\n";
    for (int i = 0; i < (int)edges.size(); i += 2) {
        const Edge& e = edges[i];
        std::cout << "  " << CITY_NAMES[e.from]
                  << " <-> " << CITY_NAMES[e.to]
                  << "  dist=" << e.distance << " km"
                  << "  time=" << e.time << " h"
                  << "  type=" << (e.type == RoadType::HIGHWAY ? "Highway" : "Normal")
                  << "\n";
    }
}
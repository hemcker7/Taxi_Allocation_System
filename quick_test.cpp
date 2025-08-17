#include <iostream>
#include "graph.h"
#include "router.h"
#include "user_manager.h"

int main() {
    Graph graph;
    Router router(graph);
    UserManager userManager;
    
    std::cout << "Loading data...\n";
    graph.loadFromCSV("kolkata_edges .csv");
    userManager.loadUsersFromFile("user_data.txt");
    
    std::cout << "\n=== TESTING VERTEX VALIDATION ===\n";
    
    // Test some vertices from user_data.txt
    std::vector<long long> testVertices = {
        1270249929, 10846984354, 664472044, 10846984367, 664472045,
        664472048, 10846984366, 664472731, 9189383169, 664472049
    };
    
    for (long long vertex : testVertices) {
        bool exists = graph.isValidVertex(vertex);
        std::cout << "Vertex " << vertex << ": " << (exists ? "✓ VALID" : "✗ INVALID") << "\n";
    }
    
    std::cout << "\n=== TESTING PATHFINDING ===\n";
    
    // Test a simple path
    long long start = 1270249929;
    long long end = 10846984354;
    
    if (graph.isValidVertex(start) && graph.isValidVertex(end)) {
        auto path = router.findShortestPath(start, end);
        if (!path.empty()) {
            std::cout << "✓ Path found from " << start << " to " << end << "\n";
            std::cout << "Distance: " << router.calculateDistance(path) << " meters\n";
        } else {
            std::cout << "✗ No path found between " << start << " and " << end << "\n";
        }
    }
    
    std::cout << "\n=== TESTING DRIVER LOCATIONS ===\n";
    auto drivers = userManager.getAllDrivers();
    int validCount = 0;
    for (auto driver : drivers) {
        int location = driver->getCurrentLocation();
        bool valid = graph.isValidVertex(location);
        std::cout << "Driver " << driver->getName() << " at " << location 
                  << ": " << (valid ? "✓ VALID" : "✗ INVALID") << "\n";
        if (valid) validCount++;
    }
    std::cout << "Valid driver locations: " << validCount << "/" << drivers.size() << "\n";
    
    std::cout << "\n=== TESTING PASSENGER COUNT ===\n";
    auto passengers = userManager.getAllPassengers();
    std::cout << "Total passengers loaded: " << passengers.size() << "\n";
    
    return 0;
} 
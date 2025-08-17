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
    
    // Test some driver locations
    std::vector<int> testVertices = {
        9561875025, 9561875026, 9561875027, 1174719286, 9561875028,
        9561875029, 9567451133, 1329351847, 1174720641, 10960992300
    };
    
    for (int vertex : testVertices) {
        bool exists = graph.isValidVertex(vertex);
        std::cout << "Vertex " << vertex << ": " << (exists ? "✓ VALID" : "✗ INVALID") << "\n";
    }
    
    std::cout << "\n=== TESTING PATHFINDING ===\n";
    
    // Test a simple path
    int start = 9561875025;
    int end = 9561875026;
    
    if (graph.isValidVertex(start) && graph.isValidVertex(end)) {
        auto path = router.findShortestPath(start, end);
        if (!path.empty()) {
            std::cout << "Path from " << start << " to " << end << " found!\n";
            std::cout << "Distance: " << router.calculateDistance(path) << " meters\n";
        } else {
            std::cout << "No path found between " << start << " and " << end << "\n";
        }
    }
    
    std::cout << "\n=== TESTING DRIVER LOCATIONS ===\n";
    auto drivers = userManager.getAllDrivers();
    for (auto driver : drivers) {
        int location = driver->getCurrentLocation();
        bool valid = graph.isValidVertex(location);
        std::cout << "Driver " << driver->getName() << " at " << location 
                  << ": " << (valid ? "✓ VALID" : "✗ INVALID") << "\n";
    }
    
    std::cout << "\n=== TESTING PASSENGER LOCATIONS ===\n";
    auto passengers = userManager.getAllPassengers();
    for (auto passenger : passengers) {
        int location = passenger->getCurrentLocation();
        bool valid = graph.isValidVertex(location);
        std::cout << "Passenger " << passenger->getName() << " at " << location 
                  << ": " << (valid ? "✓ VALID" : "✗ INVALID") << "\n";
    }
    
    return 0;
} 
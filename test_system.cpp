#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include "graph.h"
#include "router.h"
#include "user.h"
#include "driver.h"
#include "passenger.h"

void testGraph() {
    std::cout << "\n=== Testing Graph Component ===" << std::endl;
    
    Graph graph;
    
    // Add some test edges
    graph.addEdge(1, 2, 10);
    graph.addEdge(2, 3, 15);
    graph.addEdge(1, 3, 25);
    graph.addEdge(3, 4, 20);
    graph.addEdge(2, 4, 30);
    
    std::cout << "Graph created with test edges." << std::endl;
    graph.printGraphInfo();
    
    // Test neighbor lookup
    std::cout << "Neighbors of vertex 2:" << std::endl;
    graph.printNeighbors(2);
    
    // Test edge weight
    std::cout << "Weight of edge (1, 2): " << graph.getEdgeWeight(1, 2) << std::endl;
    std::cout << "Weight of edge (2, 4): " << graph.getEdgeWeight(2, 4) << std::endl;
}

void testRouter() {
    std::cout << "\n=== Testing Router Component ===" << std::endl;
    
    Graph graph;
    
    // Create a simple test graph
    graph.addEdge(1, 2, 10);
    graph.addEdge(2, 3, 15);
    graph.addEdge(1, 3, 25);
    graph.addEdge(3, 4, 20);
    graph.addEdge(2, 4, 30);
    
    Router router(graph);
    
    // Test shortest path
    std::cout << "Finding shortest path from 1 to 4:" << std::endl;
    auto path = router.findShortestPath(1, 4);
    router.printPath(path);
    
    // Test path validation
    std::cout << "Path is valid: " << (router.isPathValid(path) ? "Yes" : "No") << std::endl;
}

void testUsers() {
    std::cout << "\n=== Testing User Components ===" << std::endl;
    
    // Test Driver
    std::cout << "Creating a driver..." << std::endl;
    Driver driver(1, "John Driver", "1234567890", "CAR001", "LIC123");
    driver.setCurrentLocation(100);
    driver.setVehicleType("SUV");
    driver.displayInfo();
    
    // Test Passenger
    std::cout << "Creating a passenger..." << std::endl;
    Passenger passenger(2, "Jane Passenger", "0987654321", "jane@email.com");
    passenger.setPaymentMethod("Credit Card");
    passenger.setPreferredVehicleType("Standard");
    passenger.displayInfo();
    
    // Test ride request
    std::cout << "Testing ride request..." << std::endl;
    passenger.requestRide(100, 200, "Standard");
    
    // Test driver actions
    std::cout << "Testing driver actions..." << std::endl;
    driver.acceptRide();
    driver.startRide();
    driver.completeRide();
    driver.addEarnings(25.50);
    driver.displayInfo();
}

void testCSVLoading() {
    std::cout << "\n=== Testing CSV Loading ===" << std::endl;
    
    Graph graph;
    
    // Try to load the Kolkata edges CSV file
    std::cout << "Attempting to load Kolkata road network..." << std::endl;
    graph.loadFromCSV("kolkata_edges .csv");
    
    if (graph.getTotalVertices() > 0) {
        std::cout << "Successfully loaded Kolkata road network!" << std::endl;
        
        // Test a few random vertices
        auto vertices = graph.getVertices();
        if (!vertices.empty()) {
            auto it = vertices.begin();
            std::advance(it, std::min(static_cast<size_t>(5), vertices.size() - 1));
            int testVertex = *it;
            
            std::cout << "Testing vertex " << testVertex << ":" << std::endl;
            graph.printNeighbors(testVertex);
        }
    } else {
        std::cout << "Failed to load CSV file or file is empty." << std::endl;
    }
}

int main() {
    std::cout << "=== Cab App System Test ===" << std::endl;
    
    try {
        testGraph();
        testRouter();
        testUsers();
        testCSVLoading();
        
        std::cout << "\n=== All Tests Completed Successfully! ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error during testing: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
} 
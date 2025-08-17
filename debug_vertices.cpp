#include <iostream>
#include <vector>
#include <set>
#include "graph.h"

int main() {
    Graph graph;
    
    std::cout << "Loading Kolkata road network...\n";
    graph.loadFromCSV("kolkata_edges .csv");
    
    std::cout << "\n=== GRAPH STATISTICS ===\n";
    graph.printGraphInfo();
    
    auto vertices = graph.getVertices();
    std::cout << "\n=== SAMPLE VERTICES (first 20) ===\n";
    int count = 0;
    for (int vertex : vertices) {
        std::cout << vertex << " ";
        count++;
        if (count >= 20) break;
    }
    std::cout << "\n";
    
    std::cout << "\n=== SAMPLE VERTICES (last 20) ===\n";
    auto it = vertices.end();
    for (int i = 0; i < 20 && it != vertices.begin(); ++i) {
        --it;
        std::cout << *it << " ";
    }
    std::cout << "\n";
    
    // Test some specific vertices from user_data.txt
    std::vector<int> testVertices = {
        293685302, 293685303, 293685304, 293685305, 293685306,
        293685307, 293685308, 293685309, 293685310, 293685311,
        293685312, 293685313, 293685314, 293685315, 293685316,
        293685317, 293685318, 293685319, 293685320, 293685321
    };
    
    std::cout << "\n=== TESTING VERTICES FROM USER DATA ===\n";
    for (int vertex : testVertices) {
        bool exists = graph.isValidVertex(vertex);
        std::cout << "Vertex " << vertex << ": " << (exists ? "EXISTS" : "NOT FOUND") << "\n";
    }
    
    // Find some valid vertex pairs for testing
    std::cout << "\n=== FINDING VALID VERTEX PAIRS ===\n";
    count = 0;
    for (int vertex : vertices) {
        auto neighbors = graph.getNeighbors(vertex);
        if (!neighbors.empty()) {
            std::cout << "Valid pair: " << vertex << " -> " << neighbors[0].first << "\n";
            count++;
            if (count >= 5) break;
        }
    }
    
    return 0;
}
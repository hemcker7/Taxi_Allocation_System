#include <iostream>
#include "graph.h"
#include "router.h"

int main() {
    Graph graph;
    
    std::cout << "Loading Kolkata road network...\n";
    graph.loadFromCSV("kolkata_edges .csv");
    
    // Test some vertices I can see from the error messages
    std::vector<int> testVertices = {
        1270249929, 10846984354, 664472044, 10846984367, 664472045,
        664472048, 10846984366, 664472731, 9189383169, 664472049,
        664472704, 7371768928, 664472703, 664472698, 11125057875,
        1177160369, 664472748, 11942000232, 1190100287, 10683492285
    };
    
    std::cout << "\n=== TESTING VERTICES FROM ERROR MESSAGES ===\n";
    for (int vertex : testVertices) {
        bool exists = graph.isValidVertex(vertex);
        std::cout << "Vertex " << vertex << ": " << (exists ? "✓ VALID" : "✗ INVALID") << "\n";
    }
    
    // Test pathfinding between two valid vertices
    std::cout << "\n=== TESTING PATHFINDING ===\n";
    Router router(graph);
    
    // Try to find a path between two vertices
    for (int i = 0; i < testVertices.size() - 1; i++) {
        int start = testVertices[i];
        int end = testVertices[i + 1];
        
        if (graph.isValidVertex(start) && graph.isValidVertex(end)) {
            auto path = router.findShortestPath(start, end);
            if (!path.empty()) {
                std::cout << "✓ Path found: " << start << " -> " << end 
                          << " (Distance: " << router.calculateDistance(path) << "m)\n";
                break;
            }
        }
    }
    
    return 0;
} 
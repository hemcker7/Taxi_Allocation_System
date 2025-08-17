#include <iostream>
#include <vector>
#include <set>
#include "graph.h"

int main() {
    Graph graph;
    
    std::cout << "Loading Kolkata road network...\n";
    graph.loadFromCSV("kolkata_edges .csv");
    
    auto vertices = graph.getVertices();
    std::cout << "Total vertices in graph: " << vertices.size() << "\n";
    
    // Get first 20 valid vertices
    std::cout << "\n=== FIRST 20 VALID VERTICES ===\n";
    int count = 0;
    std::vector<int> validVertices;
    
    for (int vertex : vertices) {
        std::cout << vertex << " ";
        validVertices.push_back(vertex);
        count++;
        if (count >= 20) break;
    }
    std::cout << "\n";
    
    // Get last 20 valid vertices
    std::cout << "\n=== LAST 20 VALID VERTICES ===\n";
    auto it = vertices.end();
    count = 0;
    for (int i = 0; i < 20 && it != vertices.begin(); ++i) {
        --it;
        std::cout << *it << " ";
        validVertices.push_back(*it);
        count++;
    }
    std::cout << "\n";
    
    // Test some random vertices from the middle
    std::cout << "\n=== MIDDLE 20 VALID VERTICES ===\n";
    auto midIt = vertices.begin();
    std::advance(midIt, vertices.size() / 2);
    count = 0;
    for (int i = 0; i < 20 && midIt != vertices.end(); ++i) {
        std::cout << *midIt << " ";
        validVertices.push_back(*midIt);
        ++midIt;
        count++;
    }
    std::cout << "\n";
    
    std::cout << "\n=== SUMMARY ===" << std::endl;
    std::cout << "Found " << validVertices.size() << " valid vertices for testing" << std::endl;
    std::cout << "You can use these vertex IDs in user_data.txt" << std::endl;
    
    return 0;
} 
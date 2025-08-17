#pragma once

#include "graph.h"
#include <vector>
#include <queue>
#include <unordered_map>
#include <limits>
#include <algorithm>

class Router {
private:
    Graph& graph;
    
    // Dijkstra's algorithm implementation
    std::vector<int> dijkstra(int start, int end) const;
    
    // Helper function to reconstruct path
    std::vector<int> reconstructPath(const std::unordered_map<int, int>& previous, int start, int end) const;

public:
    Router(Graph& graph);
    
    // Main routing functions
    std::vector<int> findShortestPath(int start, int end);
    int calculateDistance(const std::vector<int>& path) const;
    int calculateEstimatedTime(int distance) const;
    
    // Multiple route options
    std::vector<std::vector<int>> findAlternativeRoutes(int start, int end, int count);
    
    // Route analysis
    bool isPathValid(const std::vector<int>& path) const;
    void printPath(const std::vector<int>& path) const;
    
    // Utility functions
    int getPathLength(const std::vector<int>& path) const;
    double getPathCost(const std::vector<int>& path) const;
    
    // Performance optimization
    void precomputeDistances(int start, int maxDistance);
    bool isValidVertex(int vertex) const;
}; 
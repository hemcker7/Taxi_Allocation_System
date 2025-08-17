#pragma once

#include <unordered_map>
#include <vector>
#include <set>
#include <tuple>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Graph {
private:
    // Adjacency list representation: vertex -> vector of (neighbor, weight)
    std::unordered_map<int, std::vector<std::pair<int, int>>> adjList;
    
    // Set of all vertices for quick lookup
    std::set<int> vertices;
    
    // Vector of all edges for reference
    std::vector<std::tuple<int, int, int>> edges;
    
    // Statistics
    int totalVertices;
    int totalEdges;

public:
    Graph();
    
    // Core graph operations
    void addEdge(int u, int v, int weight);
    void loadFromCSV(const std::string& filename);
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    std::vector<std::pair<int, int>> getNeighbors(int vertex) const;
    int getEdgeWeight(int u, int v) const;
    bool isValidVertex(int vertex) const;
    
    // Graph information
    std::set<int> getVertices() const;
    int getTotalVertices() const;
    int getTotalEdges() const;
    
    // Utility functions
    void printGraphInfo() const;
    void printNeighbors(int vertex) const;
    bool hasEdge(int u, int v) const;
    
    // Graph analysis
    double getAverageDegree() const;
    int getMaxDegree() const;
    int getMinDegree() const;
}; 
#include "graph.h"
#include <algorithm>
#include <limits>

Graph::Graph() : totalVertices(0), totalEdges(0) {}

void Graph::addEdge(int u, int v, int weight) {
    adjList[u].push_back({v, weight});
    adjList[v].push_back({u, weight});
    vertices.insert(u);
    vertices.insert(v);
    edges.push_back({u, v, weight});
    totalVertices = vertices.size();
    totalEdges++;
}

void Graph::loadFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }
    
    std::string line;
    bool firstLine = true;
    
    while (std::getline(file, line)) {
        if (firstLine) {
            firstLine = false;
            continue; // Skip header
        }
        
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 3) {
            try {
                int u = std::stoi(tokens[0]);
                int v = std::stoi(tokens[1]);
                int weight = std::stoi(tokens[2]);
                addEdge(u, v, weight);
            } catch (const std::exception& e) {
                std::cerr << "Error parsing line: " << line << std::endl;
            }
        }
    }
    
    file.close();
    std::cout << "Loaded " << totalEdges << " edges and " << totalVertices << " vertices from CSV." << std::endl;
}

bool Graph::saveToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing" << std::endl;
        return false;
    }
    
    // Write total counts
    file.write(reinterpret_cast<const char*>(&totalVertices), sizeof(totalVertices));
    file.write(reinterpret_cast<const char*>(&totalEdges), sizeof(totalEdges));
    
    // Write vertices
    for (int vertex : vertices) {
        file.write(reinterpret_cast<const char*>(&vertex), sizeof(vertex));
    }
    
    // Write edges
    for (const auto& edge : edges) {
        int u = std::get<0>(edge);
        int v = std::get<1>(edge);
        int weight = std::get<2>(edge);
        file.write(reinterpret_cast<const char*>(&u), sizeof(u));
        file.write(reinterpret_cast<const char*>(&v), sizeof(v));
        file.write(reinterpret_cast<const char*>(&weight), sizeof(weight));
    }
    
    file.close();
    std::cout << "Graph saved to file: " << filename << std::endl;
    return true;
}

bool Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }
    
    // Clear existing data
    adjList.clear();
    vertices.clear();
    edges.clear();
    totalVertices = 0;
    totalEdges = 0;
    
    // Read total counts
    file.read(reinterpret_cast<char*>(&totalVertices), sizeof(totalVertices));
    file.read(reinterpret_cast<char*>(&totalEdges), sizeof(totalEdges));
    
    // Read vertices
    for (int i = 0; i < totalVertices; ++i) {
        int vertex;
        file.read(reinterpret_cast<char*>(&vertex), sizeof(vertex));
        vertices.insert(vertex);
    }
    
    // Read edges and rebuild adjacency list
    for (int i = 0; i < totalEdges; ++i) {
        int u, v, weight;
        file.read(reinterpret_cast<char*>(&u), sizeof(u));
        file.read(reinterpret_cast<char*>(&v), sizeof(v));
        file.read(reinterpret_cast<char*>(&weight), sizeof(weight));
        
        adjList[u].push_back({v, weight});
        adjList[v].push_back({u, weight});
        edges.push_back({u, v, weight});
    }
    
    file.close();
    std::cout << "Graph loaded from file: " << filename << " (" << totalEdges << " edges, " << totalVertices << " vertices)" << std::endl;
    return true;
}

std::vector<std::pair<int, int>> Graph::getNeighbors(int vertex) const {
    auto it = adjList.find(vertex);
    if (it != adjList.end()) {
        return it->second;
    }
    return {};
}

int Graph::getEdgeWeight(int u, int v) const {
    auto neighbors = getNeighbors(u);
    for (const auto& neighbor : neighbors) {
        if (neighbor.first == v) {
            return neighbor.second;
        }
    }
    return -1; // Edge not found
}

bool Graph::isValidVertex(int vertex) const {
    return vertices.find(vertex) != vertices.end();
}

std::set<int> Graph::getVertices() const {
    return vertices;
}

int Graph::getTotalVertices() const {
    return totalVertices;
}

int Graph::getTotalEdges() const {
    return totalEdges;
}

void Graph::printGraphInfo() const {
    std::cout << "Graph Information:" << std::endl;
    std::cout << "Total Vertices: " << totalVertices << std::endl;
    std::cout << "Total Edges: " << totalEdges << std::endl;
    std::cout << "Average Degree: " << getAverageDegree() << std::endl;
    std::cout << "Max Degree: " << getMaxDegree() << std::endl;
    std::cout << "Min Degree: " << getMinDegree() << std::endl;
}

void Graph::printNeighbors(int vertex) const {
    if (!isValidVertex(vertex)) {
        std::cout << "Vertex " << vertex << " does not exist." << std::endl;
        return;
    }
    
    auto neighbors = getNeighbors(vertex);
    std::cout << "Neighbors of vertex " << vertex << ":" << std::endl;
    for (const auto& neighbor : neighbors) {
        std::cout << "  -> " << neighbor.first << " (weight: " << neighbor.second << ")" << std::endl;
    }
}

bool Graph::hasEdge(int u, int v) const {
    return getEdgeWeight(u, v) != -1;
}

double Graph::getAverageDegree() const {
    if (totalVertices == 0) return 0.0;
    return (2.0 * totalEdges) / totalVertices;
}

int Graph::getMaxDegree() const {
    int maxDegree = 0;
    for (const auto& vertex : vertices) {
        auto neighbors = getNeighbors(vertex);
        maxDegree = std::max(maxDegree, static_cast<int>(neighbors.size()));
    }
    return maxDegree;
}

int Graph::getMinDegree() const {
    if (totalVertices == 0) return 0;
    int minDegree = std::numeric_limits<int>::max();
    for (const auto& vertex : vertices) {
        auto neighbors = getNeighbors(vertex);
        minDegree = std::min(minDegree, static_cast<int>(neighbors.size()));
    }
    return minDegree;
} 
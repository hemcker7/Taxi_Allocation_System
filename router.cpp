#include "router.h"
#include <iostream>
#include <set>

Router::Router(Graph& graph) : graph(graph) {}

std::vector<int> Router::findShortestPath(int start, int end) {
    // Validate input vertices
    if (!graph.isValidVertex(start) || !graph.isValidVertex(end)) {
        std::cerr << "Error: Invalid vertices for path finding" << std::endl;
        return {};
    }
    
    if (start == end) {
        return {start};
    }
    
    return dijkstra(start, end);
}

std::vector<int> Router::dijkstra(int start, int end) const {
    // Priority queue for Dijkstra's algorithm
    // pair<distance, vertex>
    std::priority_queue<std::pair<int, int>, 
                       std::vector<std::pair<int, int>>, 
                       std::greater<std::pair<int, int>>> pq;
    
    // Distance map
    std::unordered_map<int, int> distances;
    
    // Previous vertex map for path reconstruction
    std::unordered_map<int, int> previous;
    
    // Initialize distances
    auto vertices = graph.getVertices();
    for (int vertex : vertices) {
        distances[vertex] = std::numeric_limits<int>::max();
    }
    distances[start] = 0;
    
    // Add start vertex to priority queue
    pq.push({0, start});
    
    while (!pq.empty()) {
        int currentDistance = pq.top().first;
        int currentVertex = pq.top().second;
        pq.pop();
        
        // If we've already found a shorter path, skip
        if (currentDistance > distances[currentVertex]) {
            continue;
        }
        
        // If we've reached the destination, we're done
        if (currentVertex == end) {
            break;
        }
        
        // Explore neighbors
        auto neighbors = graph.getNeighbors(currentVertex);
        for (const auto& neighbor : neighbors) {
            int neighborVertex = neighbor.first;
            int edgeWeight = neighbor.second;
            
            int newDistance = currentDistance + edgeWeight;
            
            if (newDistance < distances[neighborVertex]) {
                distances[neighborVertex] = newDistance;
                previous[neighborVertex] = currentVertex;
                pq.push({newDistance, neighborVertex});
            }
        }
    }
    
    // Check if path exists
    if (distances[end] == std::numeric_limits<int>::max()) {
        std::cerr << "No path exists between " << start << " and " << end << std::endl;
        return {};
    }
    
    // Reconstruct path
    return reconstructPath(previous, start, end);
}

std::vector<int> Router::reconstructPath(const std::unordered_map<int, int>& previous, 
                                        int start, int end) const {
    std::vector<int> path;
    int current = end;
    
    while (current != start) {
        path.push_back(current);
        auto it = previous.find(current);
        if (it == previous.end()) {
            // Path reconstruction failed
            return {};
        }
        current = it->second;
    }
    
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    
    return path;
}

int Router::calculateDistance(const std::vector<int>& path) const {
    if (path.size() < 2) {
        return 0;
    }
    
    int totalDistance = 0;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        int weight = graph.getEdgeWeight(path[i], path[i + 1]);
        if (weight == -1) {
            std::cerr << "Error: Invalid path - edge not found" << std::endl;
            return -1;
        }
        totalDistance += weight;
    }
    
    return totalDistance;
}

int Router::calculateEstimatedTime(int distance) const {
    // Assume average speed of 30 km/h = 8.33 m/s
    // Convert distance from meters to seconds
    return distance / 8.33;
}

std::vector<std::vector<int>> Router::findAlternativeRoutes(int start, int end, int count) {
    std::vector<std::vector<int>> routes;
    
    // Find the shortest path first
    auto shortestPath = findShortestPath(start, end);
    if (shortestPath.empty()) {
        return routes;
    }
    
    routes.push_back(shortestPath);
    
    // For now, return only the shortest path
    // In a more sophisticated implementation, we could use:
    // - Yen's algorithm for k-shortest paths
    // - A* with different heuristics
    // - Path deviation algorithms
    
    return routes;
}

bool Router::isPathValid(const std::vector<int>& path) const {
    if (path.empty()) {
        return false;
    }
    
    // Check if all vertices exist in the graph
    for (int vertex : path) {
        if (!graph.isValidVertex(vertex)) {
            return false;
        }
    }
    
    // Check if consecutive vertices are connected
    for (size_t i = 0; i < path.size() - 1; ++i) {
        if (!graph.hasEdge(path[i], path[i + 1])) {
            return false;
        }
    }
    
    return true;
}

void Router::printPath(const std::vector<int>& path) const {
    if (path.empty()) {
        std::cout << "Empty path" << std::endl;
        return;
    }
    
    std::cout << "Path: ";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
    
    int distance = calculateDistance(path);
    if (distance != -1) {
        std::cout << "Total Distance: " << distance << " meters" << std::endl;
        std::cout << "Estimated Time: " << calculateEstimatedTime(distance) << " seconds" << std::endl;
    }
}

int Router::getPathLength(const std::vector<int>& path) const {
    return static_cast<int>(path.size());
}

double Router::getPathCost(const std::vector<int>& path) const {
    return static_cast<double>(calculateDistance(path));
}

void Router::precomputeDistances(int start, int maxDistance) {
    // Implementation for precomputing distances
    // This could be used for caching frequently requested routes
}

bool Router::isValidVertex(int vertex) const {
    return graph.isValidVertex(vertex);
} 
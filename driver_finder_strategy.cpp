#include "driver_finder_strategy.h"
#include <algorithm>
#include <chrono>
#include <iostream>

// DriverFinder Implementation
DriverFinder::DriverFinder(Router& router, Graph& graph) 
    : router(router), graph(graph) {
    // Initialize spatial grid based on graph bounds
    auto vertices = graph.getVertices();
    if (!vertices.empty()) {
        int maxVertex = *std::max_element(vertices.begin(), vertices.end());
        int gridSize = (maxVertex / GRID_SIZE) + 1;
        spatialGrid.resize(gridSize, std::vector<GridCell>(gridSize));
    }
}

std::pair<int, int> DriverFinder::locationToGrid(int location) {
    // Simple grid mapping - can be enhanced with actual coordinates
    return {location / GRID_SIZE, location % GRID_SIZE};
}

std::vector<std::pair<int, int>> DriverFinder::getAdjacentCells(int row, int col) {
    std::vector<std::pair<int, int>> adjacent;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            int newRow = row + dr;
            int newCol = col + dc;
            if (newRow >= 0 && newRow < spatialGrid.size() && 
                newCol >= 0 && newCol < spatialGrid[0].size()) {
                adjacent.push_back({newRow, newCol});
            }
        }
    }
    return adjacent;
}

int DriverFinder::calculateGridDistance(int location1, int location2) {
    auto [row1, col1] = locationToGrid(location1);
    auto [row2, col2] = locationToGrid(location2);
    return std::abs(row1 - row2) + std::abs(col1 - col2);
}

void DriverFinder::updateDriverInGrid(Driver* driver, int newLocation) {
    // Remove from old position
    auto it = driverGridPositions.find(driver);
    if (it != driverGridPositions.end()) {
        auto [oldRow, oldCol] = it->second;
        auto& oldCell = spatialGrid[oldRow][oldCol];
        oldCell.drivers.erase(
            std::remove(oldCell.drivers.begin(), oldCell.drivers.end(), driver),
            oldCell.drivers.end()
        );
    }
    
    // Add to new position
    auto [newRow, newCol] = locationToGrid(newLocation);
    spatialGrid[newRow][newCol].drivers.push_back(driver);
    driverGridPositions[driver] = {newRow, newCol};
}

void DriverFinder::clearExpiredCache() {
    if (distanceCache.size() > CACHE_SIZE) {
        // Simple LRU: remove oldest entries
        auto it = distanceCache.begin();
        std::advance(it, CACHE_SIZE / 2);
        distanceCache.erase(distanceCache.begin(), it);
    }
}

Driver* DriverFinder::findNearestDriver(int pickupLocation, const std::vector<Driver*>& allDrivers) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    // Step 1: Spatial indexing - find drivers in nearby cells
    auto [pickupRow, pickupCol] = locationToGrid(pickupLocation);
    std::vector<Driver*> candidates;
    
    // Search in expanding radius
    for (int radius = 0; radius <= 3 && candidates.size() < MAX_CANDIDATES; ++radius) {
        for (int dr = -radius; dr <= radius; ++dr) {
            for (int dc = -radius; dc <= radius; ++dc) {
                int row = pickupRow + dr;
                int col = pickupCol + dc;
                
                if (row >= 0 && row < spatialGrid.size() && 
                    col >= 0 && col < spatialGrid[0].size()) {
                    
                    for (auto driver : spatialGrid[row][col].drivers) {
                        if (driver->isAvailable()) {
                            candidates.push_back(driver);
                            if (candidates.size() >= MAX_CANDIDATES) break;
                        }
                    }
                }
            }
        }
    }
    
    // Step 2: Calculate exact distances for candidates
    Driver* nearestDriver = nullptr;
    int minDistance = INT_MAX;
    
    for (auto driver : candidates) {
        int distance;
        
        // Check cache first
        auto cacheKey = std::make_pair(driver->getCurrentLocation(), pickupLocation);
        auto cacheIt = distanceCache.find(cacheKey);
        
        if (cacheIt != distanceCache.end()) {
            distance = cacheIt->second;
        } else {
            // Calculate actual shortest path distance
            auto path = router.findShortestPath(driver->getCurrentLocation(), pickupLocation);
            distance = router.calculateDistance(path);
            
            // Cache the result
            distanceCache[cacheKey] = distance;
            clearExpiredCache();
        }
        
        if (distance < minDistance) {
            minDistance = distance;
            nearestDriver = driver;
        }
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    
    return nearestDriver;
}

std::vector<Driver*> DriverFinder::findNearestDrivers(int pickupLocation, int count, 
                                                     const std::vector<Driver*>& allDrivers) {
    std::vector<Driver*> nearestDrivers;
    std::priority_queue<std::pair<int, Driver*>> maxHeap;
    
    // Find candidates using spatial indexing
    auto [pickupRow, pickupCol] = locationToGrid(pickupLocation);
    std::vector<Driver*> candidates;
    
    for (int radius = 0; radius <= 5 && candidates.size() < count * 3; ++radius) {
        for (int dr = -radius; dr <= radius; ++dr) {
            for (int dc = -radius; dc <= radius; ++dc) {
                int row = pickupRow + dr;
                int col = pickupCol + dc;
                
                if (row >= 0 && row < spatialGrid.size() && 
                    col >= 0 && col < spatialGrid[0].size()) {
                    
                    for (auto driver : spatialGrid[row][col].drivers) {
                        if (driver->isAvailable()) {
                            candidates.push_back(driver);
                        }
                    }
                }
            }
        }
    }
    
    // Calculate distances and maintain top-k
    for (auto driver : candidates) {
        auto cacheKey = std::make_pair(driver->getCurrentLocation(), pickupLocation);
        auto cacheIt = distanceCache.find(cacheKey);
        
        int distance;
        if (cacheIt != distanceCache.end()) {
            distance = cacheIt->second;
        } else {
            auto path = router.findShortestPath(driver->getCurrentLocation(), pickupLocation);
            distance = router.calculateDistance(path);
            distanceCache[cacheKey] = distance;
        }
        
        maxHeap.push({distance, driver});
        if (maxHeap.size() > count) {
            maxHeap.pop();
        }
    }
    
    // Extract top-k drivers
    while (!maxHeap.empty()) {
        nearestDrivers.insert(nearestDrivers.begin(), maxHeap.top().second);
        maxHeap.pop();
    }
    
    return nearestDrivers;
}

void DriverFinder::addDriver(Driver* driver) {
    auto [row, col] = locationToGrid(driver->getCurrentLocation());
    spatialGrid[row][col].drivers.push_back(driver);
    driverGridPositions[driver] = {row, col};
}

void DriverFinder::removeDriver(Driver* driver) {
    auto it = driverGridPositions.find(driver);
    if (it != driverGridPositions.end()) {
        auto [row, col] = it->second;
        auto& cell = spatialGrid[row][col];
        cell.drivers.erase(
            std::remove(cell.drivers.begin(), cell.drivers.end(), driver),
            cell.drivers.end()
        );
        driverGridPositions.erase(it);
    }
}

void DriverFinder::updateDriverLocation(Driver* driver, int newLocation) {
    updateDriverInGrid(driver, newLocation);
}

void DriverFinder::precomputeDistances(int location) {
    // Precompute distances to frequently accessed locations
    auto vertices = graph.getVertices();
    int count = 0;
    for (auto vertex : vertices) {
        if (count++ > 100) break; // Limit precomputation
        
        auto path = router.findShortestPath(location, vertex);
        int distance = router.calculateDistance(path);
        distanceCache[{location, vertex}] = distance;
    }
}

void DriverFinder::clearCache() {
    distanceCache.clear();
}

void DriverFinder::optimizeGrid() {
    // Rebalance grid if needed
    // This could involve redistributing drivers across cells
    // or adjusting grid size based on driver density
}

// DriverFinderStrategy Implementation
DriverFinderStrategy::DriverFinderStrategy(Strategy strategy, Router& router, Graph& graph)
    : currentStrategy(strategy), router(router), graph(graph) {
    if (strategy == Strategy::MULTI_LEVEL) {
        finder = std::make_unique<DriverFinder>(router, graph);
    }
}

void DriverFinderStrategy::setStrategy(Strategy strategy) {
    currentStrategy = strategy;
    if (strategy == Strategy::MULTI_LEVEL) {
        finder = std::make_unique<DriverFinder>(router, graph);
    }
}

Driver* DriverFinderStrategy::findNearestDriver(int pickupLocation, const std::vector<Driver*>& drivers) {
    switch (currentStrategy) {
        case Strategy::BRUTE_FORCE:
            return bruteForceFind(pickupLocation, drivers);
        case Strategy::SPATIAL_INDEX:
            return spatialIndexFind(pickupLocation, drivers);
        case Strategy::CACHED_PRIORITY:
            return cachedPriorityFind(pickupLocation, drivers);
        case Strategy::MULTI_LEVEL:
            return multiLevelFind(pickupLocation, drivers);
        default:
            return nullptr;
    }
}

Driver* DriverFinderStrategy::bruteForceFind(int pickupLocation, const std::vector<Driver*>& drivers) {
    Driver* nearest = nullptr;
    int minDistance = INT_MAX;
    
    for (auto driver : drivers) {
        if (!driver->isAvailable()) continue;
        
        auto path = router.findShortestPath(driver->getCurrentLocation(), pickupLocation);
        int distance = router.calculateDistance(path);
        
        if (distance < minDistance) {
            minDistance = distance;
            nearest = driver;
        }
    }
    
    return nearest;
}

Driver* DriverFinderStrategy::spatialIndexFind(int pickupLocation, const std::vector<Driver*>& drivers) {
    // Simplified spatial indexing
    std::vector<Driver*> candidates;
    
    for (auto driver : drivers) {
        if (!driver->isAvailable()) continue;
        
        // Simple distance-based filtering
        int gridDistance = std::abs(driver->getCurrentLocation() - pickupLocation);
        if (gridDistance < 10000) { // 10km radius
            candidates.push_back(driver);
        }
    }
    
    return bruteForceFind(pickupLocation, candidates);
}

Driver* DriverFinderStrategy::cachedPriorityFind(int pickupLocation, const std::vector<Driver*>& drivers) {
    static std::unordered_map<std::pair<int, int>, int> cache;
    
    Driver* nearest = nullptr;
    int minDistance = INT_MAX;
    
    for (auto driver : drivers) {
        if (!driver->isAvailable()) continue;
        
        auto cacheKey = std::make_pair(driver->getCurrentLocation(), pickupLocation);
        auto it = cache.find(cacheKey);
        
        int distance;
        if (it != cache.end()) {
            distance = it->second;
        } else {
            auto path = router.findShortestPath(driver->getCurrentLocation(), pickupLocation);
            distance = router.calculateDistance(path);
            cache[cacheKey] = distance;
        }
        
        if (distance < minDistance) {
            minDistance = distance;
            nearest = driver;
        }
    }
    
    return nearest;
}

Driver* DriverFinderStrategy::multiLevelFind(int pickupLocation, const std::vector<Driver*>& drivers) {
    return finder->findNearestDriver(pickupLocation, drivers);
}

DriverFinderStrategy::PerformanceMetrics DriverFinderStrategy::getMetrics() const {
    // Implementation would track actual metrics
    return {0.0, 0, 0, 0};
} 
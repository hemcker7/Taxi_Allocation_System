#pragma once

#include <vector>
#include <unordered_map>
#include <queue>
#include <set>
#include <memory>
#include <chrono>
#include "graph.h"
#include "driver.h"
#include "router.h"

class DriverFinder {
private:
    // Spatial indexing using grid system
    struct GridCell {
        std::vector<Driver*> drivers;
        std::set<int> vertices;  // Road network vertices in this cell
    };
    
    // Configuration
    static constexpr int GRID_SIZE = 1000;  // meters
    static constexpr int MAX_SEARCH_RADIUS = 5000;  // meters
    static constexpr int MAX_CANDIDATES = 10;
    static constexpr int CACHE_SIZE = 1000;
    
    // Components
    std::vector<std::vector<GridCell>> spatialGrid;
    std::unordered_map<Driver*, std::pair<int, int>> driverGridPositions;
    std::unordered_map<std::pair<int, int>, int> distanceCache;
    std::priority_queue<std::pair<int, Driver*>, 
                       std::vector<std::pair<int, Driver*>>, 
                       std::greater<std::pair<int, Driver*>>> candidateQueue;
    
    Router& router;
    Graph& graph;
    
    // Helper methods
    std::pair<int, int> locationToGrid(int location);
    std::vector<std::pair<int, int>> getAdjacentCells(int row, int col);
    int calculateGridDistance(int location1, int location2);
    void updateDriverInGrid(Driver* driver, int newLocation);
    void clearExpiredCache();

public:
    DriverFinder(Router& router, Graph& graph);
    
    // Main interface
    Driver* findNearestDriver(int pickupLocation, const std::vector<Driver*>& allDrivers);
    std::vector<Driver*> findNearestDrivers(int pickupLocation, int count, const std::vector<Driver*>& allDrivers);
    
    // Driver management
    void addDriver(Driver* driver);
    void removeDriver(Driver* driver);
    void updateDriverLocation(Driver* driver, int newLocation);
    
    // Performance optimization
    void precomputeDistances(int location);
    void clearCache();
    void optimizeGrid();
};

// Implementation of the strategy
class DriverFinderStrategy {
public:
    enum class Strategy {
        BRUTE_FORCE,
        SPATIAL_INDEX,
        CACHED_PRIORITY,
        MULTI_LEVEL
    };
    
private:
    Strategy currentStrategy;
    std::unique_ptr<DriverFinder> finder;
    Router& router;
    Graph& graph;
    
    // Strategy-specific implementations
    Driver* bruteForceFind(int pickupLocation, const std::vector<Driver*>& drivers);
    Driver* spatialIndexFind(int pickupLocation, const std::vector<Driver*>& drivers);
    Driver* cachedPriorityFind(int pickupLocation, const std::vector<Driver*>& drivers);
    Driver* multiLevelFind(int pickupLocation, const std::vector<Driver*>& drivers);

public:
    DriverFinderStrategy(Strategy strategy, Router& router, Graph& graph);
    
    void setStrategy(Strategy strategy);
    Driver* findNearestDriver(int pickupLocation, const std::vector<Driver*>& drivers);
    
    // Performance monitoring
    struct PerformanceMetrics {
        double averageResponseTime;
        int cacheHitRate;
        int totalQueries;
        int successfulMatches;
    };
    
    PerformanceMetrics getMetrics() const;
}; 
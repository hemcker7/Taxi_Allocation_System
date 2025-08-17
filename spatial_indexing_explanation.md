# Spatial Indexing Strategy - Detailed Explanation

## Overview
Spatial indexing divides the geographical area into a grid of cells, allowing fast location-based queries by only searching relevant cells instead of the entire driver pool.

## 1. Grid Structure

### Basic Grid Layout
```
┌─────────┬─────────┬─────────┬─────────┐
│ Cell 0,0│ Cell 0,1│ Cell 0,2│ Cell 0,3│
├─────────┼─────────┼─────────┼─────────┤
│ Cell 1,0│ Cell 1,1│ Cell 1,2│ Cell 1,3│
├─────────┼─────────┼─────────┼─────────┤
│ Cell 2,0│ Cell 2,1│ Cell 2,2│ Cell 2,3│
└─────────┴─────────┴─────────┴─────────┘
```

### Grid Cell Structure
```cpp
struct GridCell {
    std::vector<Driver*> drivers;     // Drivers in this cell
    std::set<int> vertices;           // Road network vertices in this cell
};
```

## 2. Location to Grid Mapping

### Simple Mapping Algorithm
```cpp
std::pair<int, int> locationToGrid(int location) {
    // Convert vertex ID to grid coordinates
    int row = location / GRID_SIZE;    // GRID_SIZE = 1000 meters
    int col = location % GRID_SIZE;
    return {row, col};
}
```

### Example Mapping
```
Location ID: 12259640486
Grid Size: 1000

Row = 12259640486 / 1000 = 12259640
Col = 12259640486 % 1000 = 486

Grid Position: (12259640, 486)
```

## 3. Driver Distribution in Grid

### Adding Drivers to Grid
```cpp
void addDriver(Driver* driver) {
    auto [row, col] = locationToGrid(driver->getCurrentLocation());
    spatialGrid[row][col].drivers.push_back(driver);
    driverGridPositions[driver] = {row, col};
}
```

### Visual Representation
```
Grid with Drivers:
┌─────────┬─────────┬─────────┬─────────┐
│ Driver1 │ Driver2 │         │ Driver3 │
│ Driver4 │         │ Driver5 │         │
├─────────┼─────────┼─────────┼─────────┤
│         │ Driver6 │ Driver7 │ Driver8 │
│ Driver9 │         │         │ Driver10│
├─────────┼─────────┼─────────┼─────────┤
│ Driver11│         │ Driver12│ Driver13│
│         │ Driver14│ Driver15│         │
└─────────┴─────────┴─────────┴─────────┘
```

## 4. Search Algorithm

### Expanding Radius Search
```cpp
// Search in expanding radius around pickup location
for (int radius = 0; radius <= 3 && candidates.size() < MAX_CANDIDATES; ++radius) {
    for (int dr = -radius; dr <= radius; ++dr) {
        for (int dc = -radius; dc <= radius; ++dc) {
            int row = pickupRow + dr;
            int col = pickupCol + dc;
            
            if (isValidCell(row, col)) {
                for (auto driver : spatialGrid[row][col].drivers) {
                    if (driver->isAvailable()) {
                        candidates.push_back(driver);
                    }
                }
            }
        }
    }
}
```

### Search Pattern Visualization
```
Radius 0: Search only pickup cell
┌─────────┬─────────┬─────────┬─────────┐
│         │         │         │         │
│         │   [X]   │         │         │  ← Pickup location
│         │         │         │         │
└─────────┴─────────┴─────────┴─────────┘

Radius 1: Search pickup + adjacent cells
┌─────────┬─────────┬─────────┬─────────┐
│         │   [X]   │         │         │
│   [X]   │   [X]   │   [X]   │         │
│         │   [X]   │         │         │
└─────────┴─────────┴─────────┴─────────┘

Radius 2: Search larger area
┌─────────┬─────────┬─────────┬─────────┐
│   [X]   │   [X]   │   [X]   │         │
│   [X]   │   [X]   │   [X]   │   [X]   │
│   [X]   │   [X]   │   [X]   │         │
└─────────┴─────────┴─────────┴─────────┘
```

## 5. Performance Analysis

### Time Complexity
- **Grid Lookup**: O(1) - Direct array access
- **Cell Search**: O(k) where k = drivers in cell
- **Total**: O(k × log n) where k << n

### Space Complexity
- **Grid Storage**: O(g²) where g = grid size
- **Driver Positions**: O(n) where n = number of drivers
- **Total**: O(n + g²)

### Memory Usage Example
```
Grid Size: 1000 × 1000 cells
Driver Count: 10,000 drivers
Average drivers per cell: 10,000 / 1,000,000 = 0.01

Memory per cell: ~16 bytes (vector overhead)
Total grid memory: 1,000,000 × 16 = 16MB
```

## 6. Advantages

### 1. Fast Initial Filtering
```cpp
// Instead of checking all 10,000 drivers
for (auto driver : allDrivers) {  // O(n)
    // Check each driver
}

// Only check drivers in nearby cells
for (auto driver : nearbyCells) {  // O(k) where k << n
    // Check only relevant drivers
}
```

### 2. Scalable Performance
```
Drivers: 100    → Search: ~10 drivers
Drivers: 1,000  → Search: ~10 drivers  
Drivers: 10,000 → Search: ~10 drivers
```

### 3. Real-time Updates
```cpp
void updateDriverLocation(Driver* driver, int newLocation) {
    // Remove from old cell: O(1)
    removeFromOldCell(driver);
    
    // Add to new cell: O(1)
    addToNewCell(driver, newLocation);
}
```

## 7. Implementation Details

### Grid Initialization
```cpp
DriverFinder::DriverFinder(Router& router, Graph& graph) 
    : router(router), graph(graph) {
    // Calculate grid size based on graph bounds
    auto vertices = graph.getVertices();
    if (!vertices.empty()) {
        int maxVertex = *std::max_element(vertices.begin(), vertices.end());
        int gridSize = (maxVertex / GRID_SIZE) + 1;
        spatialGrid.resize(gridSize, std::vector<GridCell>(gridSize));
    }
}
```

### Driver Management
```cpp
void updateDriverInGrid(Driver* driver, int newLocation) {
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
```

## 8. Optimization Techniques

### 1. Adaptive Grid Size
```cpp
// Adjust grid size based on driver density
void optimizeGrid() {
    int totalDrivers = countTotalDrivers();
    int optimalGridSize = calculateOptimalGridSize(totalDrivers);
    resizeGrid(optimalGridSize);
}
```

### 2. Cell Preprocessing
```cpp
// Precompute frequently accessed cells
void precomputeHotCells() {
    for (auto& cell : hotCells) {
        cell.precomputeDistances();
    }
}
```

### 3. Hierarchical Grid
```cpp
// Multi-level grid for different scales
struct HierarchicalGrid {
    std::vector<std::vector<GridCell>> fineGrid;    // 100m cells
    std::vector<std::vector<GridCell>> coarseGrid;  // 1000m cells
};
```

## 9. Edge Cases and Solutions

### 1. Grid Boundary Issues
```cpp
// Handle edge cases at grid boundaries
bool isValidCell(int row, int col) {
    return row >= 0 && row < spatialGrid.size() && 
           col >= 0 && col < spatialGrid[0].size();
}
```

### 2. Empty Cells
```cpp
// Skip empty cells for better performance
if (!spatialGrid[row][col].drivers.empty()) {
    // Process drivers in this cell
}
```

### 3. Driver Density Variations
```cpp
// Handle areas with high driver density
if (spatialGrid[row][col].drivers.size() > MAX_DRIVERS_PER_CELL) {
    // Use sub-grid or alternative strategy
}
```

## 10. Comparison with Other Strategies

| Aspect | Spatial Indexing | Brute Force | Geohashing |
|--------|------------------|-------------|------------|
| **Initial Filtering** | O(1) | O(n) | O(log n) |
| **Memory Usage** | Medium | Low | High |
| **Accuracy** | 95-99% | 100% | 98-99% |
| **Update Cost** | O(1) | O(1) | O(log n) |
| **Implementation** | Medium | Easy | Hard |

## 11. Real-World Example

### Kolkata Road Network Application
```
Kolkata Area: ~200 km²
Grid Size: 1km × 1km
Total Cells: 200 cells
Average Drivers: 1000
Drivers per Cell: 5

Search Time: O(5) instead of O(1000)
Performance Improvement: 200x faster
```

## 12. Conclusion

Spatial indexing provides an excellent balance of:
- **Performance**: Fast O(k) lookups instead of O(n)
- **Scalability**: Performance doesn't degrade with more drivers
- **Simplicity**: Relatively easy to implement and maintain
- **Flexibility**: Can be tuned for different use cases

This makes it ideal for cab app systems where real-time driver matching is critical for user experience. 
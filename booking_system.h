#pragma once

#include <vector>
#include <queue>
#include <memory>
#include "user_manager.h"
#include "router.h"
#include "driver.h"
#include "passenger.h"

struct RideRequest {
    int id;
    int passengerId;
    int pickupLocation;
    int dropoffLocation;
    std::string vehicleType;
    std::string status; // "PENDING", "ASSIGNED", "IN_PROGRESS", "COMPLETED", "CANCELLED"
    int assignedDriverId;
    double estimatedFare;
    int estimatedDistance;
    
    RideRequest(int id, int passengerId, int pickup, int dropoff, const std::string& vehicleType)
        : id(id), passengerId(passengerId), pickupLocation(pickup), dropoffLocation(dropoff),
          vehicleType(vehicleType), status("PENDING"), assignedDriverId(-1), 
          estimatedFare(0.0), estimatedDistance(0) {}
};

class BookingSystem {
private:
    UserManager& userManager;
    Router& router;
    std::vector<std::unique_ptr<RideRequest>> rideRequests;
    std::queue<RideRequest*> pendingRequests;
    int nextRequestId;
    
    // Pricing constants
    static constexpr double BASE_FARE = 50.0;
    static constexpr double PER_KM_RATE = 15.0;
    static constexpr double WAITING_CHARGE = 2.0; // per minute
    
    // Helper functions
    Driver* findNearestDriver(int pickupLocation, const std::string& vehicleType);
    double calculateFare(int distance);
    void updateDriverLocation(Driver* driver, int newLocation);

public:
    BookingSystem(UserManager& userManager, Router& router);
    
    // Ride management
    int requestRide(int passengerId, int pickupLocation, int dropoffLocation, const std::string& vehicleType);
    bool assignDriver(int requestId, int driverId);
    bool startRide(int requestId);
    bool completeRide(int requestId);
    bool cancelRide(int requestId);
    
    // Ride queries
    RideRequest* getRideRequest(int requestId);
    std::vector<RideRequest*> getPendingRequests() const;
    std::vector<RideRequest*> getActiveRides() const;
    
    // Display functions
    void displayAllRides() const;
    void displayPendingRequests() const;
    void displayActiveRides() const;
    
    // Statistics
    int getTotalRides() const;
    int getPendingRides() const;
    int getActiveRidesCount() const;
    double getTotalRevenue() const;
    
    // Persistence functions
    bool saveBookingsToFile(const std::string& filename);
    bool loadBookingsFromFile(const std::string& filename);
    
    // Simulation functions
    void simulateRideCompletion(int requestId);
    void autoAssignDrivers();
}; 
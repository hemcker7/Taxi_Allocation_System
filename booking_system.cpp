#include "booking_system.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <fstream>

BookingSystem::BookingSystem(UserManager& userManager, Router& router)
    : userManager(userManager), router(router), nextRequestId(1) {}

Driver* BookingSystem::findNearestDriver(int pickupLocation, const std::string& vehicleType) {
    auto availableDrivers = userManager.getAvailableDrivers();
    Driver* nearestDriver = nullptr;
    int minDistance = std::numeric_limits<int>::max();
    
    for (auto driver : availableDrivers) {
        // Check if driver's vehicle type matches (if specified)
        if (!vehicleType.empty() && driver->getVehicleType() != vehicleType) {
            continue;
        }
        
        // Calculate distance from driver to pickup location
        auto path = router.findShortestPath(driver->getCurrentLocation(), pickupLocation);
        if (!path.empty()) {
            int distance = router.calculateDistance(path);
            if (distance < minDistance) {
                minDistance = distance;
                nearestDriver = driver;
            }
        }
    }
    
    return nearestDriver;
}

double BookingSystem::calculateFare(int distance) {
    // Convert distance from meters to kilometers
    double distanceKm = distance / 1000.0;
    return BASE_FARE + (distanceKm * PER_KM_RATE);
}

void BookingSystem::updateDriverLocation(Driver* driver, int newLocation) {
    if (driver) {
        driver->setCurrentLocation(newLocation);
    }
}

int BookingSystem::requestRide(int passengerId, int pickupLocation, int dropoffLocation, const std::string& vehicleType) {
    // Validate passenger
    Passenger* passenger = userManager.getPassenger(passengerId);
    if (!passenger) {
        std::cerr << "Error: Invalid passenger ID" << std::endl;
        return -1;
    }
    
    // Validate pickup and dropoff locations
    if (!router.isValidVertex(pickupLocation)) {
        std::cerr << "Error: Invalid pickup location " << pickupLocation << std::endl;
        std::cerr << "Please use a valid vertex ID from the road network." << std::endl;
        return -1;
    }
    
    if (!router.isValidVertex(dropoffLocation)) {
        std::cerr << "Error: Invalid dropoff location " << dropoffLocation << std::endl;
        std::cerr << "Please use a valid vertex ID from the road network." << std::endl;
        return -1;
    }
    
    if (pickupLocation == dropoffLocation) {
        std::cerr << "Error: Pickup and dropoff locations cannot be the same" << std::endl;
        return -1;
    }
    
    // Create ride request
    auto rideRequest = std::make_unique<RideRequest>(nextRequestId, passengerId, pickupLocation, dropoffLocation, vehicleType);
    
    // Calculate route and fare
    auto path = router.findShortestPath(pickupLocation, dropoffLocation);
    if (!path.empty()) {
        rideRequest->estimatedDistance = router.calculateDistance(path);
        rideRequest->estimatedFare = calculateFare(rideRequest->estimatedDistance);
    } else {
        std::cerr << "Error: No route found between pickup and dropoff locations" << std::endl;
        return -1;
    }
    
    // Add to pending requests
    pendingRequests.push(rideRequest.get());
    rideRequests.push_back(std::move(rideRequest));
    
    std::cout << "Ride requested! Request ID: " << nextRequestId << std::endl;
    std::cout << "Estimated Distance: " << rideRequest->estimatedDistance << " meters" << std::endl;
    std::cout << "Estimated Fare: $" << rideRequest->estimatedFare << std::endl;
    
    return nextRequestId++;
}

bool BookingSystem::assignDriver(int requestId, int driverId) {
    RideRequest* request = getRideRequest(requestId);
    if (!request) {
        std::cerr << "Error: Invalid request ID" << std::endl;
        return false;
    }
    
    if (request->status != "PENDING") {
        std::cerr << "Error: Request is not pending" << std::endl;
        return false;
    }
    
    Driver* driver = userManager.getDriver(driverId);
    if (!driver) {
        std::cerr << "Error: Invalid driver ID" << std::endl;
        return false;
    }
    
    if (!driver->isAvailable()) {
        std::cerr << "Error: Driver is not available" << std::endl;
        return false;
    }
    
    // Assign driver
    request->assignedDriverId = driverId;
    request->status = "ASSIGNED";
    driver->setAvailability(false);
    
    std::cout << "Driver " << driver->getName() << " assigned to ride request " << requestId << std::endl;
    return true;
}

bool BookingSystem::startRide(int requestId) {
    RideRequest* request = getRideRequest(requestId);
    if (!request) {
        std::cerr << "Error: Invalid request ID" << std::endl;
        return false;
    }
    
    if (request->status != "ASSIGNED") {
        std::cerr << "Error: Request is not assigned to a driver" << std::endl;
        return false;
    }
    
    Driver* driver = userManager.getDriver(request->assignedDriverId);
    if (driver) {
        driver->startRide();
    }
    
    request->status = "IN_PROGRESS";
    std::cout << "Ride " << requestId << " started!" << std::endl;
    return true;
}

bool BookingSystem::completeRide(int requestId) {
    RideRequest* request = getRideRequest(requestId);
    if (!request) {
        std::cerr << "Error: Invalid request ID" << std::endl;
        return false;
    }
    
    if (request->status != "IN_PROGRESS") {
        std::cerr << "Error: Ride is not in progress" << std::endl;
        return false;
    }
    
    // Update driver
    Driver* driver = userManager.getDriver(request->assignedDriverId);
    if (driver) {
        driver->completeRide();
        driver->addEarnings(request->estimatedFare);
        updateDriverLocation(driver, request->dropoffLocation);
    }
    
    // Update passenger
    Passenger* passenger = userManager.getPassenger(request->passengerId);
    if (passenger) {
        passenger->incrementRides();
    }
    
    request->status = "COMPLETED";
    std::cout << "Ride " << requestId << " completed! Fare: $" << request->estimatedFare << std::endl;
    return true;
}

bool BookingSystem::cancelRide(int requestId) {
    RideRequest* request = getRideRequest(requestId);
    if (!request) {
        std::cerr << "Error: Invalid request ID" << std::endl;
        return false;
    }
    
    if (request->status == "COMPLETED") {
        std::cerr << "Error: Cannot cancel completed ride" << std::endl;
        return false;
    }
    
    // Free up driver if assigned
    if (request->assignedDriverId != -1) {
        Driver* driver = userManager.getDriver(request->assignedDriverId);
        if (driver) {
            driver->setAvailability(true);
        }
    }
    
    request->status = "CANCELLED";
    std::cout << "Ride " << requestId << " cancelled." << std::endl;
    return true;
}

RideRequest* BookingSystem::getRideRequest(int requestId) {
    for (const auto& request : rideRequests) {
        if (request->id == requestId) {
            return request.get();
        }
    }
    return nullptr;
}

std::vector<RideRequest*> BookingSystem::getPendingRequests() const {
    std::vector<RideRequest*> result;
    for (const auto& request : rideRequests) {
        if (request->status == "PENDING") {
            result.push_back(request.get());
        }
    }
    return result;
}

std::vector<RideRequest*> BookingSystem::getActiveRides() const {
    std::vector<RideRequest*> result;
    for (const auto& request : rideRequests) {
        if (request->status == "IN_PROGRESS") {
            result.push_back(request.get());
        }
    }
    return result;
}

void BookingSystem::displayAllRides() const {
    std::cout << "\n=== All Ride Requests ===" << std::endl;
    for (const auto& request : rideRequests) {
        std::cout << "ID: " << request->id << " | "
                  << "Passenger: " << request->passengerId << " | "
                  << "Status: " << request->status << " | "
                  << "Fare: $" << request->estimatedFare << " | "
                  << "Distance: " << request->estimatedDistance << "m" << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

void BookingSystem::displayPendingRequests() const {
    std::cout << "\n=== Pending Ride Requests ===" << std::endl;
    int count = 0;
    for (const auto& request : rideRequests) {
        if (request->status == "PENDING") {
            std::cout << "ID: " << request->id << " | "
                      << "Passenger: " << request->passengerId << " | "
                      << "Pickup: " << request->pickupLocation << " | "
                      << "Dropoff: " << request->dropoffLocation << " | "
                      << "Vehicle: " << request->vehicleType << " | "
                      << "Fare: $" << request->estimatedFare << std::endl;
            count++;
        }
    }
    if (count == 0) {
        std::cout << "No pending ride requests." << std::endl;
    }
    std::cout << "============================\n" << std::endl;
}

void BookingSystem::displayActiveRides() const {
    std::cout << "\n=== Active Rides ===" << std::endl;
    int count = 0;
    for (const auto& request : rideRequests) {
        if (request->status == "IN_PROGRESS") {
            std::cout << "ID: " << request->id << " | "
                      << "Passenger: " << request->passengerId << " | "
                      << "Driver: " << request->assignedDriverId << " | "
                      << "Pickup: " << request->pickupLocation << " | "
                      << "Dropoff: " << request->dropoffLocation << std::endl;
            count++;
        }
    }
    if (count == 0) {
        std::cout << "No active rides." << std::endl;
    }
    std::cout << "===================\n" << std::endl;
}

int BookingSystem::getTotalRides() const {
    return rideRequests.size();
}

int BookingSystem::getPendingRides() const {
    int count = 0;
    for (const auto& request : rideRequests) {
        if (request->status == "PENDING") {
            count++;
        }
    }
    return count;
}

int BookingSystem::getActiveRidesCount() const {
    int count = 0;
    for (const auto& request : rideRequests) {
        if (request->status == "IN_PROGRESS") {
            count++;
        }
    }
    return count;
}

double BookingSystem::getTotalRevenue() const {
    double total = 0.0;
    for (const auto& request : rideRequests) {
        if (request->status == "COMPLETED") {
            total += request->estimatedFare;
        }
    }
    return total;
}

bool BookingSystem::saveBookingsToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing" << std::endl;
        return false;
    }
    
    // Write header
    file << "# Booking Data File for Cab App System\n";
    file << "# Format: ID|PASSENGER_ID|PICKUP|DROPOFF|VEHICLE_TYPE|STATUS|DRIVER_ID|FARE|DISTANCE\n\n";
    
    // Write ride requests
    for (const auto& request : rideRequests) {
        file << request->id << "|" << request->passengerId << "|"
             << request->pickupLocation << "|" << request->dropoffLocation << "|"
             << request->vehicleType << "|" << request->status << "|"
             << request->assignedDriverId << "|" << request->estimatedFare << "|"
             << request->estimatedDistance << "\n";
    }
    
    file.close();
    std::cout << "Bookings saved to file: " << filename << std::endl;
    return true;
}

bool BookingSystem::loadBookingsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }
    
    // Clear existing data
    rideRequests.clear();
    while (!pendingRequests.empty()) {
        pendingRequests.pop();
    }
    nextRequestId = 1;
    
    std::string line;
    int lineCount = 0;
    
    std::cout << "Loading bookings from file: " << filename << std::endl;
    
    while (std::getline(file, line)) {
        lineCount++;
        
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 9) {
            try {
                int id = std::stoi(tokens[0]);
                int passengerId = std::stoi(tokens[1]);
                int pickup = std::stoi(tokens[2]);
                int dropoff = std::stoi(tokens[3]);
                std::string vehicleType = tokens[4];
                std::string status = tokens[5];
                int driverId = std::stoi(tokens[6]);
                double fare = std::stod(tokens[7]);
                int distance = std::stoi(tokens[8]);
                
                auto rideRequest = std::make_unique<RideRequest>(id, passengerId, pickup, dropoff, vehicleType);
                rideRequest->status = status;
                rideRequest->assignedDriverId = driverId;
                rideRequest->estimatedFare = fare;
                rideRequest->estimatedDistance = distance;
                
                rideRequests.push_back(std::move(rideRequest));
                nextRequestId = std::max(nextRequestId, id + 1);
                
            } catch (const std::exception& e) {
                std::cerr << "Error parsing booking line: " << line << std::endl;
            }
        }
    }
    
    file.close();
    std::cout << "Loaded " << rideRequests.size() << " bookings from file." << std::endl;
    return true;
}

void BookingSystem::simulateRideCompletion(int requestId) {
    RideRequest* request = getRideRequest(requestId);
    if (request && request->status == "IN_PROGRESS") {
        completeRide(requestId);
    }
}

void BookingSystem::autoAssignDrivers() {
    auto pending = getPendingRequests();
    for (auto request : pending) {
        Driver* nearestDriver = findNearestDriver(request->pickupLocation, request->vehicleType);
        if (nearestDriver) {
            assignDriver(request->id, nearestDriver->getId());
            std::cout << "Auto-assigned driver " << nearestDriver->getName() 
                      << " to ride request " << request->id << std::endl;
        } else {
            std::cout << "No available drivers for ride request " << request->id << std::endl;
        }
    }
} 
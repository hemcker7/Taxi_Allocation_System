#include "driver.h"
#include <iostream>

Driver::Driver(int id, const std::string& name, const std::string& phone, 
               const std::string& vehicleId, const std::string& licenseNumber)
    : User(id, name, phone, ""), // Empty email for driver
      vehicleId(vehicleId),
      vehicleType("Standard"),
      licenseNumber(licenseNumber),
      available(true),
      currentLocation(0),
      earnings(0.0) {}

std::string Driver::getVehicleId() const {
    return vehicleId;
}

std::string Driver::getVehicleType() const {
    return vehicleType;
}

std::string Driver::getLicenseNumber() const {
    return licenseNumber;
}

bool Driver::isAvailable() const {
    return available;
}

int Driver::getCurrentLocation() const {
    return currentLocation;
}

double Driver::getEarnings() const {
    return earnings;
}

void Driver::setVehicleType(const std::string& vehicleType) {
    this->vehicleType = vehicleType;
}

void Driver::setAvailability(bool available) {
    this->available = available;
}

void Driver::setCurrentLocation(int location) {
    currentLocation = location;
}

void Driver::addEarnings(double amount) {
    if (amount > 0) {
        earnings += amount;
    }
}

bool Driver::acceptRide() {
    if (available) {
        available = false;
        std::cout << "Driver " << getName() << " accepted the ride." << std::endl;
        return true;
    }
    std::cout << "Driver " << getName() << " is not available." << std::endl;
    return false;
}

void Driver::completeRide() {
    incrementRides();
    available = true;
    std::cout << "Driver " << getName() << " completed the ride." << std::endl;
}

void Driver::startRide() {
    if (!available) {
        std::cout << "Driver " << getName() << " started the ride." << std::endl;
    }
}

void Driver::endRide() {
    available = true;
    std::cout << "Driver " << getName() << " ended the ride." << std::endl;
}

void Driver::displayInfo() const {
    std::cout << "\n=== Driver Information ===" << std::endl;
    User::displayInfo();
    std::cout << "Vehicle ID: " << vehicleId << std::endl;
    std::cout << "Vehicle Type: " << vehicleType << std::endl;
    std::cout << "License Number: " << licenseNumber << std::endl;
    std::cout << "Available: " << (available ? "Yes" : "No") << std::endl;
    std::cout << "Current Location: " << currentLocation << std::endl;
    std::cout << "Total Earnings: $" << earnings << std::endl;
    std::cout << "========================\n" << std::endl;
}

bool Driver::isValidDriver() const {
    return isValidUser() && !vehicleId.empty() && !licenseNumber.empty();
}

void Driver::updateLocation(int newLocation) {
    currentLocation = newLocation;
}

double Driver::getEarningsPerHour() const {
    // Simple calculation - in real system, this would be more sophisticated
    if (totalRides > 0) {
        return earnings / totalRides; // Average per ride
    }
    return 0.0;
} 
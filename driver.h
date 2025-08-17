#pragma once

#include "user.h"
#include <string>

class Driver : public User {
private:
    std::string vehicleId;
    std::string vehicleType;
    std::string licenseNumber;
    bool available;  // Renamed from isAvailable to avoid conflict
    int currentLocation;
    double earnings;

public:
    Driver(int id, const std::string& name, const std::string& phone, 
           const std::string& vehicleId, const std::string& licenseNumber);
    
    // Driver-specific getters
    std::string getVehicleId() const;
    std::string getVehicleType() const;
    std::string getLicenseNumber() const;
    bool isAvailable() const;
    int getCurrentLocation() const;
    double getEarnings() const;
    
    // Driver-specific setters
    void setVehicleType(const std::string& vehicleType);
    void setAvailability(bool available);
    void setCurrentLocation(int location);
    void addEarnings(double amount);
    
    // Driver actions
    bool acceptRide();
    void completeRide();
    void startRide();
    void endRide();
    
    // Override display function
    void displayInfo() const override;
    
    // Utility functions
    bool isValidDriver() const;
    void updateLocation(int newLocation);
    double getEarningsPerHour() const;
}; 
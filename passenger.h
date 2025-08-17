#pragma once

#include "user.h"
#include <string>

class Passenger : public User {
private:
    std::string paymentMethod;
    std::string preferredVehicleType;

public:
    Passenger(int id, const std::string& name, const std::string& phone, const std::string& email);
    
    // Passenger-specific getters
    std::string getPaymentMethod() const;
    std::string getPreferredVehicleType() const;
    
    // Passenger-specific setters
    void setPaymentMethod(const std::string& method);
    void setPreferredVehicleType(const std::string& type);
    
    // Passenger actions
    void requestRide(int pickupLocation, int dropoffLocation, const std::string& vehicleType);
    void cancelRide();
    void rateDriver(int driverId, double rating);
    
    // Override display function
    void displayInfo() const override;
    
    // Utility functions
    bool isValidPassenger() const;
    void updatePreferences(const std::string& vehicleType, const std::string& paymentMethod);
}; 
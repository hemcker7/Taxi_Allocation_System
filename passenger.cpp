#include "passenger.h"
#include <iostream>

Passenger::Passenger(int id, const std::string& name, const std::string& phone, const std::string& email)
    : User(id, name, phone, email),
      paymentMethod("Cash"),
      preferredVehicleType("Standard") {}

std::string Passenger::getPaymentMethod() const {
    return paymentMethod;
}

std::string Passenger::getPreferredVehicleType() const {
    return preferredVehicleType;
}

void Passenger::setPaymentMethod(const std::string& method) {
    paymentMethod = method;
}

void Passenger::setPreferredVehicleType(const std::string& type) {
    preferredVehicleType = type;
}

void Passenger::requestRide(int pickupLocation, int dropoffLocation, const std::string& vehicleType) {
    std::cout << "Passenger " << getName() << " requested a ride:" << std::endl;
    std::cout << "  Pickup: " << pickupLocation << std::endl;
    std::cout << "  Dropoff: " << dropoffLocation << std::endl;
    std::cout << "  Vehicle Type: " << vehicleType << std::endl;
    std::cout << "  Payment Method: " << paymentMethod << std::endl;
}

void Passenger::cancelRide() {
    std::cout << "Passenger " << getName() << " cancelled the ride." << std::endl;
}

void Passenger::rateDriver(int driverId, double rating) {
    if (rating >= 0.0 && rating <= 5.0) {
        std::cout << "Passenger " << getName() << " rated driver " << driverId 
                  << " with " << rating << " stars." << std::endl;
    } else {
        std::cout << "Invalid rating. Rating must be between 0.0 and 5.0." << std::endl;
    }
}

void Passenger::displayInfo() const {
    std::cout << "\n=== Passenger Information ===" << std::endl;
    User::displayInfo();
    std::cout << "Payment Method: " << paymentMethod << std::endl;
    std::cout << "Preferred Vehicle Type: " << preferredVehicleType << std::endl;
    std::cout << "============================\n" << std::endl;
}

bool Passenger::isValidPassenger() const {
    return isValidUser() && !paymentMethod.empty();
}

void Passenger::updatePreferences(const std::string& vehicleType, const std::string& paymentMethod) {
    this->preferredVehicleType = vehicleType;
    this->paymentMethod = paymentMethod;
    std::cout << "Passenger " << getName() << " updated preferences." << std::endl;
} 
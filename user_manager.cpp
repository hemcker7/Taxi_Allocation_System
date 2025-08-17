#include "user_manager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

UserManager::UserManager() {}

std::vector<std::string> UserManager::splitString(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    
    return tokens;
}

void UserManager::parseDriverLine(const std::string& line) {
    auto tokens = splitString(line, '|');
    if (tokens.size() >= 9) {
        try {
            int id = std::stoi(tokens[1]);
            std::string name = tokens[2];
            std::string phone = tokens[3];
            std::string vehicleId = tokens[4];
            std::string license = tokens[5];
            int location = std::stoi(tokens[6]);
            double rating = std::stod(tokens[7]);
            int rides = std::stoi(tokens[8]);
            double earnings = std::stod(tokens[9]);
            
            auto driver = std::make_unique<Driver>(id, name, phone, vehicleId, license);
            driver->setCurrentLocation(location);
            driver->updateRating(rating);
            for (int i = 0; i < rides; ++i) {
                driver->incrementRides();
            }
            driver->addEarnings(earnings);
            
            addDriver(std::move(driver));
            
        } catch (const std::exception& e) {
            std::cerr << "Error parsing driver line: " << line << std::endl;
        }
    }
}

void UserManager::parsePassengerLine(const std::string& line) {
    auto tokens = splitString(line, '|');
    if (tokens.size() >= 9) {
        try {
            int id = std::stoi(tokens[1]);
            std::string name = tokens[2];
            std::string phone = tokens[3];
            std::string email = tokens[4];
            double rating = std::stod(tokens[6]);
            int rides = std::stoi(tokens[7]);
            std::string paymentMethod = tokens[8];
            std::string preferredVehicle = tokens[9];
            
            auto passenger = std::make_unique<Passenger>(id, name, phone, email);
            passenger->setPaymentMethod(paymentMethod);
            passenger->setPreferredVehicleType(preferredVehicle);
            passenger->updateRating(rating);
            for (int i = 0; i < rides; ++i) {
                passenger->incrementRides();
            }
            
            addPassenger(std::move(passenger));
            
        } catch (const std::exception& e) {
            std::cerr << "Error parsing passenger line: " << line << std::endl;
        }
    }
}

bool UserManager::loadUsersFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }
    
    std::string line;
    int lineCount = 0;
    
    std::cout << "Loading users from file: " << filename << std::endl;
    
    while (std::getline(file, line)) {
        lineCount++;
        
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        auto tokens = splitString(line, '|');
        if (tokens.size() < 2) {
            std::cerr << "Invalid line " << lineCount << ": " << line << std::endl;
            continue;
        }
        
        std::string type = tokens[0];
        if (type == "DRIVER") {
            parseDriverLine(line);
        } else if (type == "PASSENGER") {
            parsePassengerLine(line);
        } else {
            std::cerr << "Unknown user type: " << type << std::endl;
        }
    }
    
    file.close();
    std::cout << "Loaded " << drivers.size() << " drivers and " << passengers.size() << " passengers." << std::endl;
    return true;
}

bool UserManager::saveUsersToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing" << std::endl;
        return false;
    }
    
    // Write header
    file << "# User Data File for Cab App System\n";
    file << "# Format: TYPE|ID|NAME|PHONE|EMAIL|VEHICLE_ID|LICENSE|LOCATION|RATING|RIDES|EARNINGS\n\n";
    
    // Write drivers
    for (const auto& driver : drivers) {
        file << "DRIVER|" << driver->getId() << "|" << driver->getName() << "|"
             << driver->getPhone() << "|" << driver->getVehicleId() << "|"
             << driver->getLicenseNumber() << "|" << driver->getCurrentLocation() << "|"
             << driver->getRating() << "|" << driver->getTotalRides() << "|"
             << driver->getEarnings() << "\n";
    }
    
    // Write passengers
    for (const auto& passenger : passengers) {
        file << "PASSENGER|" << passenger->getId() << "|" << passenger->getName() << "|"
             << passenger->getPhone() << "|" << passenger->getEmail() << "|"
             << "0|" << passenger->getRating() << "|" << passenger->getTotalRides() << "|"
             << passenger->getPaymentMethod() << "|" << passenger->getPreferredVehicleType() << "\n";
    }
    
    file.close();
    std::cout << "Users saved to file: " << filename << std::endl;
    return true;
}

bool UserManager::addDriver(std::unique_ptr<Driver> driver) {
    if (driver) {
        int id = driver->getId();
        if (driverMap.find(id) == driverMap.end()) {
            driverMap[id] = driver.get();
            drivers.push_back(std::move(driver));
            return true;
        }
    }
    return false;
}

bool UserManager::addPassenger(std::unique_ptr<Passenger> passenger) {
    if (passenger) {
        int id = passenger->getId();
        if (passengerMap.find(id) == passengerMap.end()) {
            passengerMap[id] = passenger.get();
            passengers.push_back(std::move(passenger));
            return true;
        }
    }
    return false;
}

Driver* UserManager::getDriver(int id) {
    auto it = driverMap.find(id);
    return (it != driverMap.end()) ? it->second : nullptr;
}

Passenger* UserManager::getPassenger(int id) {
    auto it = passengerMap.find(id);
    return (it != passengerMap.end()) ? it->second : nullptr;
}

std::vector<Driver*> UserManager::getAllDrivers() const {
    std::vector<Driver*> result;
    for (const auto& driver : drivers) {
        result.push_back(driver.get());
    }
    return result;
}

std::vector<Driver*> UserManager::getAvailableDrivers() const {
    std::vector<Driver*> result;
    for (const auto& driver : drivers) {
        if (driver->isAvailable()) {
            result.push_back(driver.get());
        }
    }
    return result;
}

std::vector<Passenger*> UserManager::getAllPassengers() const {
    std::vector<Passenger*> result;
    for (const auto& passenger : passengers) {
        result.push_back(passenger.get());
    }
    return result;
}

void UserManager::displayAllDrivers() const {
    std::cout << "\n=== All Drivers ===" << std::endl;
    for (const auto& driver : drivers) {
        std::cout << "ID: " << driver->getId() << " | " 
                  << driver->getName() << " | "
                  << "Location: " << driver->getCurrentLocation() << " | "
                  << "Available: " << (driver->isAvailable() ? "Yes" : "No") << " | "
                  << "Rating: " << driver->getRating() << std::endl;
    }
    std::cout << "==================\n" << std::endl;
}

void UserManager::displayAllPassengers() const {
    std::cout << "\n=== All Passengers ===" << std::endl;
    for (const auto& passenger : passengers) {
        std::cout << "ID: " << passenger->getId() << " | " 
                  << passenger->getName() << " | "
                  << "Payment: " << passenger->getPaymentMethod() << " | "
                  << "Preferred: " << passenger->getPreferredVehicleType() << " | "
                  << "Rating: " << passenger->getRating() << std::endl;
    }
    std::cout << "=====================\n" << std::endl;
}

void UserManager::displayAvailableDrivers() const {
    std::cout << "\n=== Available Drivers ===" << std::endl;
    int count = 0;
    for (const auto& driver : drivers) {
        if (driver->isAvailable()) {
            std::cout << "ID: " << driver->getId() << " | " 
                      << driver->getName() << " | "
                      << "Vehicle: " << driver->getVehicleType() << " | "
                      << "Location: " << driver->getCurrentLocation() << " | "
                      << "Rating: " << driver->getRating() << std::endl;
            count++;
        }
    }
    if (count == 0) {
        std::cout << "No drivers available at the moment." << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

int UserManager::getDriverCount() const {
    return drivers.size();
}

int UserManager::getPassengerCount() const {
    return passengers.size();
}

int UserManager::getAvailableDriverCount() const {
    int count = 0;
    for (const auto& driver : drivers) {
        if (driver->isAvailable()) {
            count++;
        }
    }
    return count;
}

Driver* UserManager::authenticateDriver(int id) {
    return getDriver(id);
}

Passenger* UserManager::authenticatePassenger(int id) {
    return getPassenger(id);
} 
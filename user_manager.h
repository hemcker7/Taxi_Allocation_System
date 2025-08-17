#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include <string>
#include "driver.h"
#include "passenger.h"

class UserManager {
private:
    std::vector<std::unique_ptr<Driver>> drivers;
    std::vector<std::unique_ptr<Passenger>> passengers;
    std::unordered_map<int, Driver*> driverMap;
    std::unordered_map<int, Passenger*> passengerMap;
    
    // Helper functions
    void parseDriverLine(const std::string& line);
    void parsePassengerLine(const std::string& line);
    std::vector<std::string> splitString(const std::string& str, char delimiter);

public:
    UserManager();
    
    // File operations
    bool loadUsersFromFile(const std::string& filename);
    bool saveUsersToFile(const std::string& filename);
    
    // User management
    bool addDriver(std::unique_ptr<Driver> driver);
    bool addPassenger(std::unique_ptr<Passenger> passenger);
    Driver* getDriver(int id);
    Passenger* getPassenger(int id);
    
    // User queries
    std::vector<Driver*> getAllDrivers() const;
    std::vector<Driver*> getAvailableDrivers() const;
    std::vector<Passenger*> getAllPassengers() const;
    
    // Display functions
    void displayAllDrivers() const;
    void displayAllPassengers() const;
    void displayAvailableDrivers() const;
    
    // Statistics
    int getDriverCount() const;
    int getPassengerCount() const;
    int getAvailableDriverCount() const;
    
    // User authentication
    Driver* authenticateDriver(int id);
    Passenger* authenticatePassenger(int id);
}; 
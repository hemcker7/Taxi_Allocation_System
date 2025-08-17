#pragma once

#include <string>
#include <vector>

class User {
protected:
    int id;
    std::string name;
    std::string phone;
    std::string email;
    double rating;
    int totalRides;

public:
    User(int id, const std::string& name, const std::string& phone, const std::string& email);
    virtual ~User() = default;
    
    // Getters
    int getId() const;
    std::string getName() const;
    std::string getPhone() const;
    std::string getEmail() const;
    double getRating() const;
    int getTotalRides() const;
    
    // Setters
    void setName(const std::string& name);
    void setPhone(const std::string& phone);
    void setEmail(const std::string& email);
    void updateRating(double newRating);
    void incrementRides();
    
    // Utility functions
    virtual void displayInfo() const;
    bool isValidUser() const;
    
    // Rating management
    void addRating(double newRating);
    double calculateAverageRating() const;
}; 
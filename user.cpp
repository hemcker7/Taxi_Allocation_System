#include "user.h"
#include <iostream>
#include <algorithm>

User::User(int id, const std::string& name, const std::string& phone, const std::string& email)
    : id(id), name(name), phone(phone), email(email), rating(0.0), totalRides(0) {}

int User::getId() const {
    return id;
}

std::string User::getName() const {
    return name;
}

std::string User::getPhone() const {
    return phone;
}

std::string User::getEmail() const {
    return email;
}

double User::getRating() const {
    return rating;
}

int User::getTotalRides() const {
    return totalRides;
}

void User::setName(const std::string& name) {
    this->name = name;
}

void User::setPhone(const std::string& phone) {
    this->phone = phone;
}

void User::setEmail(const std::string& email) {
    this->email = email;
}

void User::updateRating(double newRating) {
    if (newRating >= 0.0 && newRating <= 5.0) {
        rating = newRating;
    }
}

void User::incrementRides() {
    totalRides++;
}

void User::displayInfo() const {
    std::cout << "User ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Phone: " << phone << std::endl;
    std::cout << "Email: " << email << std::endl;
    std::cout << "Rating: " << rating << "/5.0" << std::endl;
    std::cout << "Total Rides: " << totalRides << std::endl;
}

bool User::isValidUser() const {
    return !name.empty() && !phone.empty() && !email.empty() && id > 0;
}

void User::addRating(double newRating) {
    if (newRating >= 0.0 && newRating <= 5.0) {
        // Simple average rating calculation
        rating = (rating * totalRides + newRating) / (totalRides + 1);
    }
}

double User::calculateAverageRating() const {
    return rating;
} 
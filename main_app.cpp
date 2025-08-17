#include <iostream>
#include <string>
#include <limits>
#include "graph.h"
#include "router.h"
#include "user_manager.h"
#include "booking_system.h"

class CabApp {
private:
    Graph graph;
    Router router;
    UserManager userManager;
    BookingSystem bookingSystem;
    Driver* currentDriver;
    Passenger* currentPassenger;
    
    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    void displayWelcome() {
        std::cout << "==========================================\n";
        std::cout << "           KOLKATA CAB APP              \n";
        std::cout << "==========================================\n";
        std::cout << "Welcome to the Cab Booking System!\n\n";
    }
    
    void displayMainMenu() {
        std::cout << "=== MAIN MENU ===\n";
        std::cout << "1. Login as Driver\n";
        std::cout << "2. Login as Passenger\n";
        std::cout << "3. View System Statistics\n";
        std::cout << "4. View All Users\n";
        std::cout << "5. Auto-assign Drivers to Pending Rides\n";
        std::cout << "6. Save All Data\n";
        std::cout << "7. Exit\n";
        std::cout << "Enter your choice: ";
    }
    
    void displayDriverMenu() {
        std::cout << "\n=== DRIVER MENU ===\n";
        std::cout << "1. View My Profile\n";
        std::cout << "2. View Available Ride Requests\n";
        std::cout << "3. Accept a Ride Request\n";
        std::cout << "4. Start My Current Ride\n";
        std::cout << "5. Complete My Current Ride\n";
        std::cout << "6. Update My Location\n";
        std::cout << "7. Logout\n";
        std::cout << "Enter your choice: ";
    }
    
    void displayPassengerMenu() {
        std::cout << "\n=== PASSENGER MENU ===\n";
        std::cout << "1. View My Profile\n";
        std::cout << "2. Book a Ride\n";
        std::cout << "3. View My Ride History\n";
        std::cout << "4. Cancel a Ride\n";
        std::cout << "5. Rate a Driver\n";
        std::cout << "6. Logout\n";
        std::cout << "Enter your choice: ";
    }
    
    void handleDriverLogin() {
        std::cout << "\n=== DRIVER LOGIN ===\n";
        userManager.displayAllDrivers();
        
        int driverId;
        std::cout << "Enter Driver ID to login: ";
        std::cin >> driverId;
        
        currentDriver = userManager.authenticateDriver(driverId);
        if (currentDriver) {
            std::cout << "Welcome, " << currentDriver->getName() << "!\n";
            handleDriverSession();
        } else {
            std::cout << "Invalid Driver ID!\n";
        }
    }
    
    void handlePassengerLogin() {
        std::cout << "\n=== PASSENGER LOGIN ===\n";
        userManager.displayAllPassengers();
        
        int passengerId;
        std::cout << "Enter Passenger ID to login: ";
        std::cin >> passengerId;
        
        currentPassenger = userManager.authenticatePassenger(passengerId);
        if (currentPassenger) {
            std::cout << "Welcome, " << currentPassenger->getName() << "!\n";
            handlePassengerSession();
        } else {
            std::cout << "Invalid Passenger ID!\n";
        }
    }
    
    void handleDriverSession() {
        while (true) {
            displayDriverMenu();
            int choice;
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    currentDriver->displayInfo();
                    break;
                case 2:
                    bookingSystem.displayPendingRequests();
                    break;
                case 3:
                    handleDriverAcceptRide();
                    break;
                case 4:
                    handleDriverStartRide();
                    break;
                case 5:
                    handleDriverCompleteRide();
                    break;
                case 6:
                    handleDriverUpdateLocation();
                    break;
                case 7:
                    currentDriver = nullptr;
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
            
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    }
    
    void handlePassengerSession() {
        while (true) {
            displayPassengerMenu();
            int choice;
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    currentPassenger->displayInfo();
                    break;
                case 2:
                    handlePassengerBookRide();
                    break;
                case 3:
                    bookingSystem.displayAllRides();
                    break;
                case 4:
                    handlePassengerCancelRide();
                    break;
                case 5:
                    handlePassengerRateDriver();
                    break;
                case 6:
                    currentPassenger = nullptr;
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
            
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    }
    
    void handleDriverAcceptRide() {
        bookingSystem.displayPendingRequests();
        if (bookingSystem.getPendingRides() == 0) {
            std::cout << "No pending ride requests.\n";
            return;
        }
        
        int requestId;
        std::cout << "Enter Request ID to accept: ";
        std::cin >> requestId;
        
        if (bookingSystem.assignDriver(requestId, currentDriver->getId())) {
            std::cout << "Ride accepted successfully!\n";
        }
    }
    
    void handleDriverStartRide() {
        bookingSystem.displayActiveRides();
        // Find rides assigned to current driver
        std::cout << "Your assigned rides:\n";
        // Implementation would show driver's assigned rides
    }
    
    void handleDriverCompleteRide() {
        // Implementation for completing rides
        std::cout << "Ride completion functionality.\n";
    }
    
    void handleDriverUpdateLocation() {
        int newLocation;
        std::cout << "Enter new location (vertex ID): ";
        std::cin >> newLocation;
        currentDriver->setCurrentLocation(newLocation);
        std::cout << "Location updated!\n";
    }
    
    void handlePassengerBookRide() {
        int pickup, dropoff;
        std::string vehicleType;
        
        // Show some valid vertex IDs to help user
        std::cout << "\n=== SAMPLE VALID VERTEX IDs ===" << std::endl;
        std::cout << "Some valid pickup/dropoff locations:" << std::endl;
        std::cout << "1270249929, 10846984354, 664472044, 10846984367, 664472045" << std::endl;
        std::cout << "664472048, 10846984366, 664472731, 9189383169, 664472049" << std::endl;
        std::cout << "664472704, 7371768928, 664472703, 664472698, 11125057875" << std::endl;
        std::cout << "1177160369, 664472748, 11942000232, 1190100287, 10683492285" << std::endl;
        std::cout << "================================\n" << std::endl;
        
        std::cout << "Enter pickup location (vertex ID): ";
        std::cin >> pickup;
        
        std::cout << "Enter dropoff location (vertex ID): ";
        std::cin >> dropoff;
        
        std::cout << "Enter vehicle type (Standard/Premium/SUV): ";
        std::cin.ignore();
        std::getline(std::cin, vehicleType);
        
        if (vehicleType.empty()) {
            vehicleType = currentPassenger->getPreferredVehicleType();
        }
        
        int requestId = bookingSystem.requestRide(currentPassenger->getId(), pickup, dropoff, vehicleType);
        if (requestId != -1) {
            std::cout << "Ride booked successfully! Request ID: " << requestId << "\n";
        }
    }
    
    void handlePassengerCancelRide() {
        bookingSystem.displayAllRides();
        int requestId;
        std::cout << "Enter Request ID to cancel: ";
        std::cin >> requestId;
        
        if (bookingSystem.cancelRide(requestId)) {
            std::cout << "Ride cancelled successfully!\n";
        }
    }
    
    void handlePassengerRateDriver() {
        int driverId;
        double rating;
        
        std::cout << "Enter Driver ID to rate: ";
        std::cin >> driverId;
        
        std::cout << "Enter rating (0.0 - 5.0): ";
        std::cin >> rating;
        
        currentPassenger->rateDriver(driverId, rating);
    }
    
    void displaySystemStatistics() {
        std::cout << "\n=== SYSTEM STATISTICS ===\n";
        std::cout << "Total Drivers: " << userManager.getDriverCount() << "\n";
        std::cout << "Available Drivers: " << userManager.getAvailableDriverCount() << "\n";
        std::cout << "Total Passengers: " << userManager.getPassengerCount() << "\n";
        std::cout << "Total Rides: " << bookingSystem.getTotalRides() << "\n";
        std::cout << "Pending Rides: " << bookingSystem.getPendingRides() << "\n";
        std::cout << "Active Rides: " << bookingSystem.getActiveRidesCount() << "\n";
        std::cout << "Total Revenue: $" << bookingSystem.getTotalRevenue() << "\n";
        std::cout << "========================\n\n";
    }
    
    void displayAllUsers() {
        userManager.displayAllDrivers();
        userManager.displayAllPassengers();
    }
    
    void saveAllData() {
        std::cout << "Saving all data...\n";
        
        // Save graph data
        if (graph.saveToFile("kolkata_graph.dat")) {
            std::cout << "✓ Graph data saved\n";
        }
        
        // Save user data
        if (userManager.saveUsersToFile("user_data.txt")) {
            std::cout << "✓ User data saved\n";
        }
        
        // Save booking data
        if (bookingSystem.saveBookingsToFile("booking_data.txt")) {
            std::cout << "✓ Booking data saved\n";
        }
        
        std::cout << "All data saved successfully!\n";
    }

public:
    CabApp() : router(graph), bookingSystem(userManager, router), 
               currentDriver(nullptr), currentPassenger(nullptr) {
        // Try to load graph from binary file first
        std::cout << "Loading Kolkata road network...\n";
        if (!graph.loadFromFile("kolkata_graph.dat")) {
            std::cout << "Binary graph file not found, loading from CSV...\n";
            graph.loadFromCSV("kolkata_edges .csv");
            // Save the graph for future use
            graph.saveToFile("kolkata_graph.dat");
        }
        
        // Load user data
        std::cout << "Loading user data...\n";
        userManager.loadUsersFromFile("user_data.txt");
        
        // Load booking data
        std::cout << "Loading booking data...\n";
        bookingSystem.loadBookingsFromFile("booking_data.txt");
    }
    
    ~CabApp() {
        // Auto-save data when program exits
        saveAllData();
    }
    
    void run() {
        while (true) {
            clearScreen();
            displayWelcome();
            displayMainMenu();
            
            int choice;
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    handleDriverLogin();
                    break;
                case 2:
                    handlePassengerLogin();
                    break;
                case 3:
                    displaySystemStatistics();
                    break;
                case 4:
                    displayAllUsers();
                    break;
                case 5:
                    bookingSystem.autoAssignDrivers();
                    break;
                case 6:
                    saveAllData();
                    break;
                case 7:
                    std::cout << "Thank you for using Kolkata Cab App!\n";
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
            
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    }
};

int main() {
    try {
        CabApp app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
} 
// ==========================================
// Project: EzBazar & SmartCart Engine
// File: User.cpp
// Description: Implementation of User, Manager, and Customer classes.
// ==========================================

#include "User.h"

// --- User Base Class Implementation ---
User::User(std::string uname, std::string r) {
    username = uname;
    role = r;
}

std::string User::getUsername() const { return username; }
std::string User::getRole() const { return role; }

// --- Manager Implementation ---
// Inherits from User and automatically sets the role to "Manager"
Manager::Manager(std::string uname) : User(uname, "Manager") {}

void Manager::displayDashboard() const {
    std::cout << "\n--- MANAGER DASHBOARD (" << username << ") ---\n";
    std::cout << "1. View Current Inventory\n";
    std::cout << "2. Add a New Product\n";
    std::cout << "3. Remove a Product\n";
    std::cout << "4. Change Stock Quantity of a Product\n";
    std::cout << "5. Logout to Main Menu\n";
}

// --- Customer Implementation ---
// Inherits from User and automatically sets the role to "Customer"
Customer::Customer(std::string uname) : User(uname, "Customer") {}

void Customer::displayDashboard() const {
    std::cout << "\n--- EZBAZAR CUSTOMER AISLE (" << username << ") ---\n";
    std::cout << "1. Browse Categories\n";
    std::cout << "2. View My SmartCart\n";
    std::cout << "3. Checkout & Pay\n";
    std::cout << "4. Leave Store\n";
}

// This function is used to ask for the password from the manager
bool User::loginManager() {
    password = "Manager123"; // Hardcoded password for simplicity
    std::string guessedPassword;
    int attempts = 3;

    std::cin.ignore(10000, '\n'); // Clear input buffer before getline
    while (attempts != 0) {
        std::cout << "Enter Manager Password: "; 
        std::getline(std::cin, guessedPassword);

        if (guessedPassword == password) {
            std::cout << "Login successful!\n";
            return true;
        } else {
            attempts--;
            std::cout << "Wrong password! Attempts left: " << attempts << "\n";
        }
    }
    return false;
}

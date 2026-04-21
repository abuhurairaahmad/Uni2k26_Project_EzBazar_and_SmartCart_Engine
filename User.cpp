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
    std::cout << "4. Logout to Main Menu\n";
}

// --- Customer Implementation ---
// Inherits from User and automatically sets the role to "Customer"
Customer::Customer(std::string uname) : User(uname, "Customer") {}

void Customer::displayDashboard() const {
    std::cout << "\n--- EZBAZAR CUSTOMER AISLE (" << username << ") ---\n";
    std::cout << "1. Browse Departments\n";
    std::cout << "2. View My SmartCart\n";
    std::cout << "3. Checkout & Pay\n";
    std::cout << "4. Leave Store\n";
}
// ==========================================
// Project: EzBazar & SmartCart Engine
// File: main.cpp
// Description: Main entry point for the application.
// ==========================================

#include <iostream>
#include "Product.h"
#include "User.h"
#include "Utils.h"

int main() {
    // 1. Test the cross-platform screen clear
    clearScreen();

    std::cout << "=========================================" << std::endl;
    std::cout << "   EzBazar & SmartCart Engine is LIVE!   " << std::endl;
    std::cout << "=========================================\n" << std::endl;

    // Testing Inheritance & Polymorphism
    Manager storeOwner("AHA");
    Customer shopper("Rayyan");

    // Both call the same function name, but output different things
    storeOwner.displayDashboard();
    shopper.displayDashboard();

    return 0;
}
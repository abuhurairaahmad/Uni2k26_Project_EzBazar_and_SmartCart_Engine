// ==========================================
// Project: EzBazar & SmartCart Engine
// File: main.cpp
// Description: Main entry point for the application.
// ==========================================

#include <iostream>
#include "Product.h"
#include "Utils.h"

int main() {
    // 1. Test the cross-platform screen clear
    clearScreen();

    std::cout << "=========================================" << std::endl;
    std::cout << "   EzBazar & SmartCart Engine is LIVE!   " << std::endl;
    std::cout << "=========================================\n" << std::endl;

    // 2. Test the Product class (Parameterized Constructor)
    Product testItem("Electronics", 101, "Wireless Mouse", 25.50, 50);

    // 3. Test the encapsulation (Displaying data)
    std::cout << "Testing Product Display:" << std::endl;
    testItem.displayProduct();

    std::cout << "\nTesting Stock Update (Customer bought 2 items):" << std::endl;
    testItem.setStockQuantity(48); // Updating stock safely
    testItem.displayProduct();

    return 0;
}
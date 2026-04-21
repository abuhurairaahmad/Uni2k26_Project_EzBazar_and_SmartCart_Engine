// ==========================================
// Project: EzBazar & SmartCart Engine
// File: SmartCart.cpp
// Description: Implementation of cart operations and file output.
// ==========================================

#include "SmartCart.h"
#include <iostream>
#include <fstream>   // Required for File I/O
#include <iomanip>
#include <stdexcept> // Required for exceptions

SmartCart::SmartCart() {
    totalAmount = 0.0;
}

void SmartCart::addItem(const Product& p) {
    cartItems.push_back(p); // STL vector operation
    totalAmount += p.getPrice();
    std::cout << p.getName() << " added to cart.\n";
}

void SmartCart::viewCart() const {
    if (cartItems.empty()) {
        std::cout << "Your cart is currently empty.\n";
        return;
    }

    std::cout << "\n--- YOUR SMARTCART ---\n";
    for (size_t i = 0; i < cartItems.size(); ++i) {
        cartItems[i].displayProduct();
    }
    std::cout << "----------------------\n";
    std::cout << "Current Total: Rs. " << std::fixed << std::setprecision(2) << totalAmount << "\n";
}

void SmartCart::checkout(std::string customerName) {
    if (cartItems.empty()) {
        std::cout << "Cannot checkout an empty cart.\n";
        return;
    }

    // Creating the dynamic file name
    std::string fileName = "Receipt_" + customerName + ".txt";

    // Exception Handling Block
    try {
        std::ofstream receiptFile(fileName);
        
        // Throw an error if the file couldn't be created
        if (!receiptFile.is_open()) {
            throw std::runtime_error("Error: Could not generate receipt file.");
        }

        // Writing the receipt to the file
        receiptFile << "=========================================\n";
        receiptFile << "          EZBAZAR & SMARTCART            \n";
        receiptFile << "          Customer Receipt               \n";
        receiptFile << "=========================================\n";
        receiptFile << "Customer: " << customerName << "\n\n";
        receiptFile << "Items Purchased:\n";
        
        for (size_t i = 0; i < cartItems.size(); ++i) {
            receiptFile << "- " << cartItems[i].getName() 
                        << " (Rs. " << std::fixed << std::setprecision(2) 
                        << cartItems[i].getPrice() << ")\n";
        }
        
        receiptFile << "-----------------------------------------\n";
        receiptFile << "Total Amount: Rs. " << totalAmount << "\n";
        receiptFile << "=========================================\n";
        receiptFile << "Thank you for shopping with us!\n";

        receiptFile.close();
        std::cout << "\nCheckout successful! Receipt saved as " << fileName << "\n";
        
        // Clear the cart after checkout
        cartItems.clear(); 
        totalAmount = 0.0;

    } catch (const std::exception& e) {
        // Catch the error and display it safely without crashing the app
        std::cerr << e.what() << '\n';
    }
}
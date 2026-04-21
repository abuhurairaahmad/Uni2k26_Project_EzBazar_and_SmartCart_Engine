// ==========================================
// Project: EzBazar & SmartCart Engine
// File: Product.cpp
// Description: Implementation of the Product class.
// ==========================================

#include "Product.h"
#include <iomanip> // Required for formatting the price output nicely

// Default Constructor: Sets safe default values if a product is created empty
Product::Product() {
    category = "Unknown";
    productID = 0;
    name = "Unnamed";
    price = 0.0;
    stockQuantity = 0;
}

// Parameterized Constructor: Assigns the actual values passed by the manager/file
Product::Product(std::string cat, int id, std::string n, double p, int stock) {
    category = cat;
    productID = id;
    name = n;
    price = p;
    stockQuantity = stock;
}

// --- Getters ---
std::string Product::getCategory() const { return category; }
int Product::getProductID() const { return productID; }
std::string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStockQuantity() const { return stockQuantity; }

// --- Setters ---
// This is critical for when a customer buys an item and stock drops
void Product::setStockQuantity(int newStock) {
    if (newStock >= 0) {
        stockQuantity = newStock;
    } else {
        stockQuantity = 0; // Prevents negative stock levels
    }
}

// --- Utility Methods ---
// Prints the product details in a clean, tabular format for the console
void Product::displayProduct() const {
    std::cout << "[" << productID << "] " 
              << name << " | Price: Rs. " << std::fixed << std::setprecision(2) << price 
              << " | Stock: " << stockQuantity << std::endl;
              // std::fixed << std::setprecision(2) it basically, formats floating-point
              // output to display exactly two digits after the decimal point
}
// ==========================================
// Project: EzBazar & SmartCart Engine
// File: Inventory.cpp
// Description: Logic for loading, saving, and categorizing stock.
// ==========================================

#include "Inventory.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

// Adds a product directly into the correct category map
void Inventory::addProduct(const Product& p) {
    stock[p.getCategory()].push_back(p);
}

// Displays all products neatly, sorted by their department
void Inventory::displayInventory() const {
    if (stock.empty()) {
        std::cout << "The store is currently completely empty!\n";
        return;
    }

    // Iterating through a map using a standard ranged for-loop
    for (const auto& pair : stock) {
        std::cout << "\n--- Department: " << pair.first << " ---\n";
        
        // Iterating through the vector of products in this specific category
        for (const auto& prod : pair.second) {
            prod.displayProduct();
        }
    }
}

// Loads the master list from a text file
void Inventory::loadFromFile(std::string filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Notice: No existing inventory file found. Starting fresh.");
        }

        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string cat, idStr, name, priceStr, stockStr;

            // Splitting the line by the '|' delimiter
            std::getline(ss, cat, '|');
            std::getline(ss, idStr, '|');
            std::getline(ss, name, '|');
            std::getline(ss, priceStr, '|');
            std::getline(ss, stockStr, '|');

            // Converting strings back to numbers
            int id = std::stoi(idStr);
            double price = std::stod(priceStr);
            int qty = std::stoi(stockStr);

            // Create the product and add it to our map
            Product p(cat, id, name, price, qty);
            addProduct(p);
        }
        file.close();
        std::cout << "Inventory loaded successfully from " << filename << "\n";

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}

// Saves the master list back to the text file
void Inventory::saveToFile(std::string filename) const {
    try {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Error: Could not save inventory to file.");
        }

        for (const auto& pair : stock) {
            for (const auto& prod : pair.second) {
                file << prod.getCategory() << "|" 
                     << prod.getProductID() << "|" 
                     << prod.getName() << "|" 
                     << prod.getPrice() << "|" 
                     << prod.getStockQuantity() << "\n";
            }
        }
        file.close();
        std::cout << "Inventory saved successfully to " << filename << "\n";

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}

// Searches for a product by ID and returns true if found
bool Inventory::getProduct(int id, Product& outProduct) const {
    for (const auto& pair : stock) {
        for (const auto& prod : pair.second) {
            if (prod.getProductID() == id) {
                outProduct = prod;
                return true;
            }
        }
    }
    return false;
}
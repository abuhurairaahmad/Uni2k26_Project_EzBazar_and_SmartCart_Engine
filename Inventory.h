// ==========================================
// Project: EzBazar & SmartCart Engine
// File: Inventory.h
// Description: Master inventory manager using the Singleton Design Pattern
//              and std::map for categories.
// ==========================================

#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Product.h"

class Inventory {
private:
    // STL Map: The "String" is the category name, the "Vector" holds its products
    std::map<std::string, std::vector<Product>> stock;

    // --- SINGLETON PATTERN IMPLEMENTATION ---
    // 1. Make the constructor private so no one can create a "new Inventory()" outside this class.
    Inventory() {} 

public:
    // 2. Delete the copy constructor so the inventory cannot be duplicated.
    Inventory(const Inventory&) = delete;
    void operator=(const Inventory&) = delete;

    // 3. Provide a single, global access point to the one true inventory instance.
    static Inventory& getInstance() {
        static Inventory instance;
        return instance;
    }
    // --- END SINGLETON PATTERN ---

    // Core Functions
    bool getProduct(int id, Product& outProduct) const;
    void addProduct(const Product& p);
    void displayInventory() const;
    void loadFromFile(std::string filename);
    void saveToFile(std::string filename) const;
    bool removeProduct(int id);
    bool reduceStock(int id, int amount);
    bool productExists(int id) const;
    bool changeStock(int id, int newStock);
    
};

#endif // INVENTORY_H
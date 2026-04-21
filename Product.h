// ==========================================
// Project: EzBazar & SmartCart Engine
// File: Product.h
// Description: Blueprint for store items.
// ==========================================

#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

class Product {
private:
    // Encapsulated data fields
    std::string category;
    int productID;
    std::string name;
    double price;
    int stockQuantity;

public:
    // Constructors
    Product(); // Default constructor
    Product(std::string cat, int id, std::string n, double p, int stock); // Parameterized constructor

    // Getters (to safely read the data)
    std::string getCategory() const;
    int getProductID() const;
    std::string getName() const;
    double getPrice() const;
    int getStockQuantity() const;

    // Setters (to safely update the data)
    void setStockQuantity(int newStock);

    // Utility Method
    void displayProduct() const;
};

#endif // PRODUCT_H
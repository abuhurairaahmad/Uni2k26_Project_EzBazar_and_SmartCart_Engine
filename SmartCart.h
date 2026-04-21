// ==========================================
// Project: EzBazar & SmartCart Engine
// File: SmartCart.h
// Description: Manages customer cart using STL vectors.
// ==========================================

#ifndef SMARTCART_H
#define SMARTCART_H

#include <vector>
#include <string>
#include "Product.h"

class SmartCart {
private:
    std::vector<Product> cartItems; // STL Container for products
    double totalAmount;

public:
    SmartCart(); // Constructor

    void addItem(const Product& p);
    void viewCart() const;
    void checkout(std::string customerName);
};

#endif // SMARTCART_H
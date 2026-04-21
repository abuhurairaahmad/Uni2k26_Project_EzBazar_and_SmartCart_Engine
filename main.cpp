// ==========================================
// Project: EzBazar & SmartCart Engine
// File: main.cpp
// Description: Main entry point for the application.
// ==========================================

#include <iostream>
#include "Product.h"
#include "User.h"
#include "SmartCart.h"
#include "Utils.h"

int main() {
    clearScreen();

    std::cout << "=========================================" << std::endl;
    std::cout << "   EzBazar & SmartCart Engine is LIVE!   " << std::endl;
    std::cout << "=========================================\n" << std::endl;

    // 1. Create a Customer and some Products
    Customer shopper("Saad");
    Product item1("Electronics", 101, "Wireless Mouse", 25.50, 50);
    Product item2("Electronics", 102, "Mechanical Keyboard", 80.00, 30);

    // 2. Create the Cart
    SmartCart myCart;

    std::cout << "Shopping Session for " << shopper.getUsername() << ":\n";
    myCart.addItem(item1);
    myCart.addItem(item2);

    // 3. View the Cart
    myCart.viewCart();

    // 4. Checkout (This will generate the text file!)
    myCart.checkout(shopper.getUsername());

    return 0;
}
// ==========================================
// Project: EzBazar & SmartCart Engine
// File: main.cpp
// Description: Interactive Main Menu Loop
// ==========================================

#include <iostream>
#include <string>
#include "Product.h"
#include "User.h"
#include "SmartCart.h"
#include "Inventory.h"
#include "Utils.h"

using namespace std;

int main() {
    // 1. Initialize System & Load Data
    Inventory& storeInventory = Inventory::getInstance();
    storeInventory.loadFromFile("inventory.txt");

    int mainChoice = 0;

    // 2. The Master Application Loop
    while (mainChoice != 3) {
        clearScreen();
        cout << "=========================================\n";
        cout << "  Welcome to EzBazar & SmartCart Engine  \n";
        cout << "=========================================\n";
        cout << "1. Store Manager Login\n";
        cout << "2. Customer (Start Shopping)\n";
        cout << "3. Exit Application\n";
        cout << "Choose an option (1-3): ";
        

        try {
            if (!(cin >> mainChoice) || (mainChoice < 1 || mainChoice > 3)) { // Validate input range
                cin.clear(); cin.ignore(10000, '\n');
                throw "Invalid input! Please enter a number between 1 and 3.";
            }
        } catch (const char* msg) {
            cout << "Exception: " << msg << endl;
            cout << "Press Enter to continue...";
            cin.get();
            continue;
        }

        // --- MANAGER FLOW ---
        if (mainChoice == 1) {
            
            Manager admin("Abu Huraira Ahmad"); // Hardcoded manager identity
            
            clearScreen();
            if (!admin.loginManager()) {
                cout << "\nAccess Denied! Press Enter to return.";
                cin.get();
                continue;
            }
            
            cout << "Loading Manager Dashboard...\n";
            wait(1.5); // Simulate loading time

            int mgrChoice = 0;
            
            while (mgrChoice != 5) {
                clearScreen();
                admin.displayDashboard();
                cout << "Choose an action: ";

                try {
                    if (!(cin >> mgrChoice) || (mgrChoice < 1 || mgrChoice > 5)) { // Validate input range
                        cin.clear(); cin.ignore(10000, '\n');
                        throw "Invalid input! Please enter a number between 1 and 5.";

                    }
                } catch (const char* msg) {
                    cout << "Exception: " << msg << endl;
                    cout << "Press Enter to continue...";
                    cin.get();
                    continue;
                }

                if (mgrChoice == 1) {
                    clearScreen();
                    storeInventory.displayInventory();
                    cout << "\nPress Enter to return...";
                    cin.ignore(); cin.get();
                } 
                else if (mgrChoice == 2) {
                    clearScreen();
                    string cat, name; int id, stock; double price;
                    cout << "--- ADD NEW PRODUCT ---\n";
                    
                    // Ask for ID first to run the safety check
                    cout << "Product ID (Number): "; cin >> id;
                    
                    // SAFETY CHECK: Does it already exist?
                    if (storeInventory.productExists(id)) {
                        cout << "\nError: A product with ID " << id << " already exists in the system!\n";
                        cout << "Press Enter to return to the dashboard...";
                        cin.ignore(); cin.get();
                        continue; // Bails out of adding the product and restarts the loop
                    }

                    cout << "Category (e.g., Electronics, Food): "; cin >> cat;
                    cout << "Product Name (Use_Underscores_For_Spaces): "; cin >> name;
                    cout << "Price: Rs. "; cin >> price;
                    cout << "Stock Quantity: "; cin >> stock;
                    
                    storeInventory.addProduct(Product(cat, id, name, price, stock));
                    storeInventory.saveToFile("inventory.txt"); 
                    
                    cout << "\nProduct Added successfully! Press Enter to return...";
                    cin.ignore(); cin.get();
                }
                else if (mgrChoice == 3) {
                    clearScreen();
                    cout << "--- REMOVE A PRODUCT ---\n";
                    storeInventory.displayInventory();
                    cout << "\nEnter the ID of the product to remove: ";
                    int removeID; cin >> removeID;
                    
                    if (storeInventory.removeProduct(removeID)) {
                        storeInventory.saveToFile("inventory.txt"); // Save the deletion
                        cout << "\nProduct successfully removed from the store!";
                    } else {
                        cout << "\nError: Product ID not found.";
                    }
                    cout << "\nPress Enter to return...";
                    cin.ignore(); cin.get();
                }
                else if (mgrChoice == 4) {
                    clearScreen();
                    cout << "--- CHANGE STOCK QUANTITY ---\n";
                    storeInventory.displayInventory();
                    cout << "\nEnter the ID of the product to update: ";
                    int updateID; cin >> updateID;

                    if (!storeInventory.productExists(updateID)) {
                        cout << "\nError: Product ID not found.";
                        cout << "\nPress Enter to return...";
                        cin.ignore(); cin.get();
                        continue;
                    }

                    cout << "Enter the new stock quantity: ";
                    int newStock; cin >> newStock;

                    if (newStock < 0) {
                        cout << "\nError: Stock quantity cannot be negative.";
                        cout << "\nPress Enter to return...";
                        cin.ignore(); cin.get();
                        continue;
                    }

                    storeInventory.changeStock(updateID, newStock);
                    storeInventory.saveToFile("inventory.txt"); // Save the stock change
                    cout << "\nStock quantity updated successfully!";
                    cout << "\nPress Enter to return...";
                    cin.ignore(); cin.get();
                }
            }
        } 

        
        // --- CUSTOMER FLOW ---
        else if (mainChoice == 2) {
            clearScreen();
            string custName;
            cout << "Enter your name for the receipt: ";
            cin >> custName;
            
            Customer shopper(custName);
            SmartCart myCart;
            int custChoice = 0;

            while (custChoice != 4) {
                clearScreen();
                shopper.displayDashboard();
                cout << "Choose an action: ";
                
                try {
                    if (!(cin >> custChoice) || (custChoice < 1 || custChoice > 4)) { // Validate input range
                        cin.clear(); cin.ignore(10000, '\n');
                        throw "Invalid input! Please enter a number between 1 and 4.";
                    }
                } catch (const char* msg) {
                    cout << "Exception: " << msg << endl;
                    cout << "Press Enter to continue...";
                    cin.get();
                    continue;
                }

                if (custChoice == 1) { // Browse & Add to Cart
                    while (true) {
                        clearScreen();
                        storeInventory.displayInventory();
                        
                        cout << "\nEnter the ID of the product to add to cart (or 0 to cancel): ";
                        int pickID; cin >> pickID;
                        
                        if (pickID != 0) {
                            if (!storeInventory.productExists(pickID)) {
                                cout << "Invalid product ID. Please try again.\n";
                                cout << "Press Enter to continue...";
                                cin.ignore(); cin.get();
                                continue;
                            }

                            cout << "How many would you like to buy? ";
                            int qty; cin >> qty;

                            // Try to reduce the stock first. If successful, add to cart.
                            if (qty > 0 && storeInventory.reduceStock(pickID, qty)) {
                                Product foundProduct;
                                storeInventory.getProduct(pickID, foundProduct);
                                
                                // Loop to add the correct amount of items to the cart
                                for (int i = 0; i < qty; ++i) {
                                    myCart.addItem(foundProduct);
                                }
                                cout << "\nSuccessfully added " << qty << "X " << foundProduct.getName() << " to your SmartCart!\n";
                            }
                            // cout << "Press Enter to continue...";
                            // cin.ignore(); cin.get(); 
                            cout << "continue shopping? (y/n): ";
                            char decision; cin >> decision;
                            
                            if (decision == 'Y' || decision == 'y') {
                                continue; // Loop back to the inventory display
                            }
                            else if (decision == 'N' || decision == 'n') {
                                break; // Exit the shopping loop and return to the customer dashboard
                            }
                            else {
                                cout << "Invalid input. Returning to customer dashboard.\n";
                                cout << "Press Enter to continue...";
                                cin.ignore(); cin.get();
                                break;
                            }
                        }
                        else {
                            break; // User chose 0 to cancel
                        }
                    }
                }
                else if (custChoice == 2) { // View Cart
                    clearScreen();
                    myCart.viewCart();
                    cout << "\nPress Enter to return...";
                    cin.ignore(); cin.get();
                } 
                else if (custChoice == 3) { // Checkout
                    clearScreen();
                    myCart.checkout(shopper.getUsername());
                    storeInventory.saveToFile("inventory.txt");
                    cout << "\nPress Enter to leave the store...";
                    cin.ignore(); cin.get();
                    break; // Exits the customer loop after paying
                }
            }
        }
    }

    clearScreen();
    cout << "System shutting down. Saving final inventory state...\n";
    storeInventory.saveToFile("inventory.txt");
    cout << "Goodbye!\n";
    wait(1.5); // Simulate shutdown time
    return 0;
}
// ==========================================
// Project: EzBazar & SmartCart Engine
// File: User.h
// Description: Abstract base class for Users, 
//              with Manager and Customer derived classes.
// ==========================================

#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

// --- Abstract Base Class ---
class User {
protected:
    // Protected means derived classes (Manager/Customer) can access these, 
    // but the outside world cannot.
    std::string username;
    std::string role;
    std::string password; 
    // For simplicity, we will hardcode the manager password in the login function.

public:
    User(std::string uname, std::string r); // Constructor
    virtual ~User() {} // Virtual destructor is best practice when using inheritance

    std::string getUsername() const;
    std::string getRole() const;
    bool loginManager();

    // Pure Virtual Function (= 0)
    // This forces Manager and Customer to create their own specific dashboards
    // Demonstrates Abstraction and Polymorphism!
    virtual void displayDashboard() const = 0; 
};

// --- Derived Class: Manager ---
class Manager : public User {
public:
    Manager(std::string uname);
    
    // Overriding the pure virtual function
    void displayDashboard() const override;
};

// --- Derived Class: Customer ---
class Customer : public User {
public:
    Customer(std::string uname);
    
    // Overriding the pure virtual function
    void displayDashboard() const override;
};

#endif // USER_H
// ==========================================
// Project: EzBazar & SmartCart Engine
// Course: CT-260 Object Oriented Programming
// Authors: Abu Huraira Ahmad, Rayyan, Saad
// File: Utils.h
// Description: Cross-platform utility functions.
// ==========================================

#ifndef UTILS_H
#define UTILS_H

#include <cstdlib>

// Helper function to clear the terminal screen cleanly
inline void clearScreen() {
    #ifdef _WIN32
        std::system("cls");   // Windows command
    #else
        std::system("clear"); // Mac/Linux command
    #endif
}

#endif // UTILS_H
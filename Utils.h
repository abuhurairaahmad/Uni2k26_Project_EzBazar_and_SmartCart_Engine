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
#ifdef _WIN32
    #include <windows.h> // For Sleep() on Windows
#else
    #include <unistd.h>  // For sleep() on Linux/macOS
#endif

void wait(float seconds) {
#ifdef _WIN32
    Sleep(seconds * 1000); // Windows Sleep takes milliseconds
#else
    sleep(seconds);        // Linux sleep takes seconds
#endif
}

// Helper function to clear the terminal screen cleanly
inline void clearScreen() {
    #ifdef _WIN32
        std::system("cls");   // Windows command
    #else
        std::system("clear"); // Mac/Linux command
    #endif
}

#endif // UTILS_H
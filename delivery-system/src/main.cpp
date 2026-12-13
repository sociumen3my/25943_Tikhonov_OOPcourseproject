#include "menu.h"
#include <filesystem>
#include <iostream>

int main() {
    std::cout << "=== Delivery Order Management System ===\n";
    DeliveryService service;
    std::error_code error;
    if (std::filesystem::exists("data.txt", error) || error) {
        if (!service.loadFromFile("data.txt")) {
            std::cerr << "Cannot read data.txt. Original file kept.\n";
            return 1;
        }
        std::cout << "Loaded data from data.txt\n";
    } else {
        std::cout << "No saved data, starting with an empty system\n";
    }
    Menu menu(service);
    while (menu.handle()) {}
    if (!service.saveToFile("data.txt")) {
        std::cerr << "Cannot save data.txt\n";
        return 1;
    }
    std::cout << "Data saved to data.txt\nBye!\n";
}

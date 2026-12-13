#include <iostream>
#include "delivery_service.h"
#include "first_free_distributor.h"
#include "heavy_first_distributor.h"
#include "menu.h"

int main()
{
    std::cout << "=== Delivery Order Management System ===" << std::endl;

    DeliveryService service;                              // our delivery service
    if (service.loadFromFile("data.txt"))
    {
        std::cout << "Loaded data from data.txt" << std::endl;
    }
    else
    {
        std::cout << "No saved data, starting with an empty system" << std::endl;
    }

    FirstFreeDistributor firstFree;                       // strategy: first free courier
    HeavyFirstDistributor heavyFirst;                     // strategy: heaviest orders first
    service.setDistributor(&firstFree);                   // default strategy

    printMenu();
    while (handleMenu(service, firstFree, heavyFirst))
    {
        // every choice is handled inside handleMenu
    }

    if (service.saveToFile("data.txt"))
    {
        std::cout << "Data saved to data.txt" << std::endl;
    }

    std::cout << "Bye!" << std::endl;
    return 0;
}

#include <iostream>
#include "delivery_service.h"
#include "first_free_distributor.h"
#include "heavy_first_distributor.h"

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
        std::cout << "No saved data, creating sample data" << std::endl;
        service.addOrder("Lenina 15", 2.5);
        service.addOrder("Kirova 3", 1.0);
        service.addCourier("Ivan");
        service.addCourier("Petr");
    }

    FirstFreeDistributor firstFree;                       // strategy: first free courier
    HeavyFirstDistributor heavyFirst;                     // strategy: heaviest orders first

    std::cout << "-- Strategy: first free courier --" << std::endl;
    service.setDistributor(&firstFree);
    service.distributeOrders();
    service.printOrders();

    std::cout << "-- Deliver order #1 --" << std::endl;
    service.startDelivery(1);                             // courier leaves with the order
    service.markDelivered(1);
    service.printCouriers();

    std::cout << "-- Add order and use other strategy --" << std::endl;
    service.addOrder("Marshaka 20", 5.0);
    service.setDistributor(&heavyFirst);
    service.distributeOrders();
    service.printOrders();
    service.printCouriers();

    if (service.saveToFile("data.txt"))
    {
        std::cout << "Data saved to data.txt" << std::endl;
    }

    return 0;
}

#include <iostream>
#include "order.h"
#include "courier.h"
#include "delivery_service.h"
#include "first_free_distributor.h"
#include "heavy_first_distributor.h"

int main()
{
    std::cout << "=== Delivery Order Management System ===" << std::endl;

    DeliveryService service;                              // служба доставки
    service.addOrder("Lenina 15", 2.5);
    service.addOrder("Kirova 3", 1.0);
    service.addCourier("Ivan");
    service.addCourier("Petr");

    FirstFreeDistributor firstFree;                       // стратегия: первый свободный
    HeavyFirstDistributor heavyFirst;                     // стратегия: сначала тяжёлые

    std::cout << "-- Strategy: first free courier --" << std::endl;
    service.setDistributor(&firstFree);
    service.distributeOrders();
    service.printOrders();

    std::cout << "-- Deliver order #1 --" << std::endl;
    service.markDelivered(1);
    service.printCouriers();

    std::cout << "-- Add order and use other strategy --" << std::endl;
    service.addOrder("Marshaka 20", 5.0);
    service.setDistributor(&heavyFirst);
    service.distributeOrders();
    service.printOrders();
    service.printCouriers();

    return 0;
}

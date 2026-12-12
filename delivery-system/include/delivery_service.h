#ifndef DELIVERY_SERVICE_H
#define DELIVERY_SERVICE_H

#include <vector>
#include <string>
#include "order.h"
#include "courier.h"
#include "order_distributor.h"

class DeliveryService                                     // controls orders and couriers
{
private:
    std::vector<Order> orders;                            // all orders
    std::vector<Courier> couriers;                        // all couriers
    int nextOrderId;                                      // number for the next order
    int nextCourierId;                                    // number for the next courier
    OrderDistributor* distributor;                        // current distribution strategy

public:
    DeliveryService();

    int addOrder(const std::string& address, double weightKg); // add an order, return its number

    int addCourier(const std::string& name);              // add a courier, return his number

    size_t orderCount() const;
    size_t courierCount() const;

    const Order& getOrder(size_t index) const;
    const Courier& getCourier(size_t index) const;

    int distributeOrders();                               // give orders to couriers by the strategy

    void setDistributor(OrderDistributor* newDistributor); // change the distribution strategy

    bool startDelivery(int orderId);                      // courier leaves with the order

    bool markDelivered(int orderId);                      // say that the order is delivered

    void printOrders() const;
    void printCouriers() const;
};

#endif

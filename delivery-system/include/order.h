#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <iostream>

enum class OrderStatus                                    // possible states of an order
{
    Created,                                              // order was just created
    Assigned,                                             // a courier was assigned to it
    InTransit,                                            // courier is on the way
    Delivered                                             // order is delivered
};

std::string statusToString(OrderStatus status);           // turn a status into text

class Order                                               // one delivery order
{
private:
    int id;                                               // order number
    std::string address;                                  // delivery address
    double weightKg;                                      // weight in kilograms
    OrderStatus status;                                   // current status

public:
    Order(int id, const std::string& address, double weightKg);

    int getId() const;
    const std::string& getAddress() const;
    double getWeightKg() const;
    OrderStatus getStatus() const;

    void setStatus(OrderStatus status);

    bool isReadyForCourier() const;                       // can we give this order to a courier

    void print() const;
};

#endif

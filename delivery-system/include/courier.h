#ifndef COURIER_H
#define COURIER_H

#include <string>
#include <iostream>

class Courier                                             // one delivery courier
{
private:
    int id;                                               // courier number
    std::string name;                                     // courier name
    bool busy;                                            // is the courier busy now
    int currentOrderId;                                   // order he carries (-1 if none)

public:
    Courier(int id, const std::string& name);

    int getId() const;
    const std::string& getName() const;
    bool isBusy() const;
    int getCurrentOrderId() const;

    void takeOrder(int orderId);                          // courier starts carrying an order

    void finishOrder();                                   // courier becomes free again

    void print() const;
};

#endif

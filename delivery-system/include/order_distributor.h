#ifndef ORDER_DISTRIBUTOR_H
#define ORDER_DISTRIBUTOR_H

#include <vector>
#include "order.h"
#include "courier.h"

// Strategy pattern (GoF book): the way we give orders to couriers
// lives in its own class, so we can change it at any time
class OrderDistributor
{
public:
    virtual ~OrderDistributor() = default;

    // give ready orders to couriers, return how many we gave
    virtual int distribute(std::vector<Order>& orders,
                           std::vector<Courier>& couriers) = 0;
};

// return the index of the first free courier (-1 if there is none)
inline int findFreeCourier(std::vector<Courier>& couriers)
{
    for (size_t i = 0; i < couriers.size(); i++)
    {
        if (!couriers[i].isBusy())
        {
            return (int)i;
        }
    }
    return -1;
}

#endif

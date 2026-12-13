#ifndef ORDER_DISTRIBUTOR_H
#define ORDER_DISTRIBUTOR_H

#include <vector>
#include "order.h"
#include "courier.h"

/// The Strategy pattern lets the app switch rules while it runs.
class OrderDistributor
{
public:
    /// Allow the service to delete a rule through the base class.
    virtual ~OrderDistributor() = default;

    /// Give each free courier up to one waiting order. Return the number of new matches.
    /// Each match sets the order to Assigned and stores its ID in the courier.
    virtual int distribute(std::vector<Order>& orders,
                           std::vector<Courier>& couriers) = 0;
};

/// Return the first free courier's position, starting at 0. Return -1 if all couriers are
/// busy.
inline int findFreeCourier(const std::vector<Courier>& couriers)
{
    for (std::size_t i = 0; i < couriers.size(); i++)
    {
        if (!couriers[i].isBusy())
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

#endif

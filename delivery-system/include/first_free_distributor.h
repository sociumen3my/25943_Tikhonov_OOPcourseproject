#ifndef FIRST_FREE_DISTRIBUTOR_H
#define FIRST_FREE_DISTRIBUTOR_H

#include "order_distributor.h"

/// Start with the first waiting order. Skip orders that already have a courier.
class FirstFreeDistributor final : public OrderDistributor
{
public:
    /// Assign orders in list order and return the number of new matches.
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

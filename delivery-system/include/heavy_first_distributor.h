#ifndef HEAVY_FIRST_DISTRIBUTOR_H
#define HEAVY_FIRST_DISTRIBUTOR_H

#include "order_distributor.h"

// Strategy: the heaviest orders are given out first
class HeavyFirstDistributor : public OrderDistributor
{
public:
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

#ifndef FIRST_FREE_DISTRIBUTOR_H
#define FIRST_FREE_DISTRIBUTOR_H

#include "order_distributor.h"

// Strategy: every order goes to the first free courier
class FirstFreeDistributor : public OrderDistributor
{
public:
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

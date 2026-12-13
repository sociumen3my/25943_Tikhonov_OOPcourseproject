#ifndef HEAVY_FIRST_DISTRIBUTOR_H
#define HEAVY_FIRST_DISTRIBUTOR_H

#include "order_distributor.h"

/// Give heavier orders priority. Keep list order for equal weights.
class HeavyFirstDistributor final : public OrderDistributor
{
public:
    /// Assign orders to free couriers and return the number of new matches.
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

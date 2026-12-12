#ifndef HEAVY_FIRST_DISTRIBUTOR_H
#define HEAVY_FIRST_DISTRIBUTOR_H

#include "order_distributor.h"

// Конкретная стратегия: сначала раздаются самые тяжёлые заказы
class HeavyFirstDistributor : public OrderDistributor
{
public:
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

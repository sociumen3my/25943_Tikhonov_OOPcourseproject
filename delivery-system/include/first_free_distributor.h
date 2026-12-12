#ifndef FIRST_FREE_DISTRIBUTOR_H
#define FIRST_FREE_DISTRIBUTOR_H

#include "order_distributor.h"

// Конкретная стратегия: каждый заказ получает первый свободный курьер
class FirstFreeDistributor : public OrderDistributor
{
public:
    int distribute(std::vector<Order>& orders,
                   std::vector<Courier>& couriers) override;
};

#endif

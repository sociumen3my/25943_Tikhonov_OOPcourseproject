#ifndef ORDER_DISTRIBUTOR_H
#define ORDER_DISTRIBUTOR_H

#include <vector>
#include "order.h"
#include "courier.h"

// Паттерн Strategy (банды четырёх): алгоритм раздачи заказов
// вынесен в отдельный класс и его можно менять во время работы
class OrderDistributor
{
public:
    virtual ~OrderDistributor() = default;

    // раздать готовые заказы курьерам, вернуть число розданных
    virtual int distribute(std::vector<Order>& orders,
                           std::vector<Courier>& couriers) = 0;
};

// вернуть индекс первого свободного курьера (-1 если таких нет)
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

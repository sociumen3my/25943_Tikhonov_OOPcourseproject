#include "heavy_first_distributor.h"
#include <iostream>
#include <algorithm>

int HeavyFirstDistributor::distribute(std::vector<Order>& orders,
                                      std::vector<Courier>& couriers)
{
    // indexes of orders ready to be given out, heaviest first
    std::vector<size_t> ready;
    for (size_t i = 0; i < orders.size(); i++)
    {
        if (orders[i].isReadyForCourier())
        {
            ready.push_back(i);
        }
    }
    std::sort(ready.begin(), ready.end(),
              [&](size_t a, size_t b)
              {
                  return orders[a].getWeightKg() > orders[b].getWeightKg();
              });

    int distributed = 0;
    for (size_t i : ready)
    {
        int index = findFreeCourier(couriers);
        if (index == -1)
        {
            break;                                        // no free couriers left
        }
        couriers[index].takeOrder(orders[i].getId());
        orders[i].setStatus(OrderStatus::Assigned);       // courier is picked, not started yet
        distributed++;
        std::cout << "Courier " << couriers[index].getName()
                  << " took order #" << orders[i].getId() << std::endl;
    }
    return distributed;
}

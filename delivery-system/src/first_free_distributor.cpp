#include "first_free_distributor.h"
#include <iostream>

int FirstFreeDistributor::distribute(std::vector<Order>& orders,
                                     std::vector<Courier>& couriers)
{
    int distributed = 0;
    for (Order& order : orders)
    {
        if (!order.isReadyForCourier())
        {
            continue;
        }
        int index = findFreeCourier(couriers);            // look for a free courier
        if (index != -1)
        {
            couriers[index].takeOrder(order.getId());
            order.setStatus(OrderStatus::Assigned);       // courier is picked, not started yet
            distributed++;
            std::cout << "Courier " << couriers[index].getName()
                      << " took order #" << order.getId() << std::endl;
        }
    }
    return distributed;
}

#include "first_free_distributor.h"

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
        int index = findFreeCourier(couriers);            // Find the first free courier.
        if (index != -1)
        {
            couriers[index].takeOrder(order.getId());
            order.setStatus(OrderStatus::Assigned);       // The courier has the order and is ready to leave.
            distributed++;
        }
    }
    return distributed;
}

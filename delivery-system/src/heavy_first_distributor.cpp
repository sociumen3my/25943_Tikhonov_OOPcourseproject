#include "heavy_first_distributor.h"
#include <algorithm>

int HeavyFirstDistributor::distribute(std::vector<Order>& orders,
                                      std::vector<Courier>& couriers)
{
    // Sort positions. Keep the order list in place.
    std::vector<std::size_t> ready;
    for (std::size_t i = 0; i < orders.size(); i++)
    {
        if (orders[i].isReadyForCourier())
        {
            ready.push_back(i);
        }
    }
    std::sort(ready.begin(), ready.end(),
              [&](std::size_t a, std::size_t b)
              {
                  const double left = orders[a].getWeightKg();
                  const double right = orders[b].getWeightKg();
                  return left == right ? a < b : left > right;
              });

    int distributed = 0;
    for (std::size_t i : ready)
    {
        int index = findFreeCourier(couriers);
        if (index == -1)
        {
            break;                                        // All couriers are busy.
        }
        couriers[index].takeOrder(orders[i].getId());
        orders[i].setStatus(OrderStatus::Assigned);       // The courier has the order and is ready to leave.
        distributed++;
    }
    return distributed;
}

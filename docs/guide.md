# Delivery Order Management System

Create an order, give it to a courier and follow it until it arrives.
Both the console and the Qt window use DeliveryService.


## Two orders, one courier

Ivan is free. Order 1 weighs 1 kg. Order 2 weighs 10 kg.
The app normally gives Ivan the first order in the list.
In this example, HeavyFirstCreator makes a rule that puts the heavier order first.

```cpp
#include "delivery_service.h"
#include <iostream>

int main() {
    DeliveryService service;
    service.setDistributor(HeavyFirstCreator{});
    service.addOrder("A", 1.0);
    const int id = service.addOrder("B", 10.0);
    service.addCourier("Ivan");

    if (service.distributeOrders() != 1) return 1;
    service.printCouriers();
    if (!service.startDelivery(id)) return 1;
    if (!service.markDelivered(id)) return 1;
    std::cout << "Waiting: " << service.orderCount(OrderStatus::Created) << '\n';
}
```

The first line shows Ivan's order before he leaves. The second line shows how
many orders are still waiting after he finishes the delivery.

```text
Person #1 | name: Ivan | status: busy | order #2
Waiting: 1
```

## List positions and IDs

A list starts at position 0. An ID starts at 1.
In a new list, `service.getOrder(0)` gives you the first order.
Call `service.startDelivery(1)` to start order 1 after it has a courier.
A saved file can have gaps in its IDs. Always use Order::getId() to get the ID.

## Follow an order

| Step | Method | New status | Courier |
|------|--------|------------|---------|
| Add a parcel | DeliveryService::addOrder() | Created | No courier yet |
| Give it to a courier | DeliveryService::distributeOrders() | Assigned | Busy |
| Leave for the address | DeliveryService::startDelivery() | InTransit | Busy |
| Give it to the customer | DeliveryService::markDelivered() | Delivered | Free |

## How the two rules work

- FirstFreeDistributor takes waiting orders in list order.
- HeavyFirstDistributor takes the heaviest order first. For equal weights, it uses list order.
- Both rules look for the first free courier. A courier can take only one order at a time.

DistributorCreator::create() makes a rule. OrderDistributor::distribute() uses it.
A new rule only affects orders that are still waiting.

## Save and open a file

DeliveryService::saveToFile() writes a temporary file first.
DeliveryService::loadFromFile() checks every order and courier before it changes the lists.
If a check fails, the old lists stay in place. The file does not store the rule.

## Where to look next

- Order stores the address, weight and status.
- Courier gets a name and ID from Person. It uses Assignable to take and finish orders.
- Menu reads console commands. MainWindow shows the same data in two tables.

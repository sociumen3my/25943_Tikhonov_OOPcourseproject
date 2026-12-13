#include "delivery_service.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

namespace {
template<class T, class... Args>
int append(std::vector<T>& values, int& nextId, Args&&... args) {
    if (nextId == std::numeric_limits<int>::max())
        throw DeliveryError("Identifier range exhausted");
    values.emplace_back(nextId, std::forward<Args>(args)...);
    return nextId++;
}

Order* findOrder(std::vector<Order>& orders, int id) {
    auto it = std::find_if(orders.begin(), orders.end(),
                           [id](const Order& order) { return order.getId() == id; });
    return it == orders.end() ? nullptr : &*it;
}
}

int DeliveryService::addOrder(const std::string& address, double weightKg) {
    return append(orders, nextOrderId, address, weightKg);
}

int DeliveryService::addCourier(const std::string& name) {
    return append(couriers, nextCourierId, name);
}

std::size_t DeliveryService::orderCount(OrderStatus status) const {
    return std::count_if(orders.begin(), orders.end(),
                         [status](const Order& o) { return o.getStatus() == status; });
}

void DeliveryService::setDistributor(const DistributorCreator& creator) {
    auto next = creator.create();
    if (!next) throw DeliveryError("Creator returned no strategy");
    distributor = std::move(next);
}

int DeliveryService::distributeOrders() {
    if (!distributor) return 0;
    return distributor->distribute(orders, couriers);
}

bool DeliveryService::startDelivery(int orderId) {
    Order* order = findOrder(orders, orderId);
    if (!order || order->getStatus() != OrderStatus::Assigned) return false;
    order->setStatus(OrderStatus::InTransit);
    return true;
}

bool DeliveryService::markDelivered(int orderId) {
    Order* order = findOrder(orders, orderId);
    if (!order || order->getStatus() != OrderStatus::InTransit) return false;
    auto owner = std::find_if(couriers.begin(), couriers.end(),
        [orderId](const Courier& c) { return c.getCurrentOrderId() == orderId; });
    if (owner == couriers.end()) return false;
    order->setStatus(OrderStatus::Delivered);
    owner->finishOrder();
    return true;
}

void DeliveryService::printOrders() const {
    if (orders.empty()) std::cout << "No orders.\n";
    for (const auto& order : orders) order.print();
}

void DeliveryService::printCouriers() const {
    if (couriers.empty()) std::cout << "No couriers.\n";
    for (const auto& courier : couriers) courier.print();
}

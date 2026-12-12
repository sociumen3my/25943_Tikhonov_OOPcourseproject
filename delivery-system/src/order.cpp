#include "order.h"

std::string statusToString(OrderStatus status)
{
    switch (status)
    {
        case OrderStatus::Created:   return "Created";
        case OrderStatus::Assigned:  return "Assigned";
        case OrderStatus::InTransit: return "InTransit";
        case OrderStatus::Delivered: return "Delivered";
    }
    return "Unknown";
}

Order::Order(int id, const std::string& address, double weightKg)
    : id(id), address(address), weightKg(weightKg), status(OrderStatus::Created)
{
}

int Order::getId() const
{
    return id;
}

const std::string& Order::getAddress() const
{
    return address;
}

double Order::getWeightKg() const
{
    return weightKg;
}

OrderStatus Order::getStatus() const
{
    return status;
}

void Order::setStatus(OrderStatus status)
{
    this->status = status;
}

bool Order::isReadyForCourier() const
{
    return status == OrderStatus::Created;                // only a new order can be given away
}

void Order::print() const
{
    std::cout << "Order #" << id
              << " | address: " << address
              << " | weight: " << weightKg << " kg"
              << " | status: " << statusToString(status)
              << std::endl;
}

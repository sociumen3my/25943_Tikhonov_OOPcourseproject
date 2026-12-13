#include "order.h"
#include "validation.h"
#include <cmath>
#include <iostream>
#include <utility>

std::string statusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Created:   return "Created";
        case OrderStatus::Assigned:  return "Assigned";
        case OrderStatus::InTransit: return "InTransit";
        case OrderStatus::Delivered: return "Delivered";
    }
    return "Unknown";
}

std::ostream& operator<<(std::ostream& out, OrderStatus status) {
    return out << static_cast<int>(status);
}

std::istream& operator>>(std::istream& in, OrderStatus& status) {
    int code;
    if (in >> code) {
        if (code < 0 || code > 3) in.setstate(std::ios::failbit);
        else status = static_cast<OrderStatus>(code);
    }
    return in;
}

Order::Order(int id, std::string address, double weightKg, OrderStatus status)
    : id(id), address(std::move(address)), weightKg(weightKg), status(status) {
    if (id <= 0 || !validText(this->address) || !std::isfinite(weightKg)
        || weightKg < 0 || weightKg > maxWeight
        || status < OrderStatus::Created || status > OrderStatus::Delivered)
        throw DeliveryError("Invalid id, address, weight (0-1000 kg) or status");
}

void Order::setStatus(OrderStatus next) {
    if (status == OrderStatus::Delivered || static_cast<int>(next) != static_cast<int>(status) + 1)
        throw DeliveryError("Invalid order transition");
    status = next;
}

void Order::print() const {
    std::cout << "Order #" << id << " | address: " << address << " | weight: "
              << weightKg << " kg | status: " << statusToString(status) << '\n';
}

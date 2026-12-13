#include "delivery_service.h"
#include <iostream>
#include <fstream>
#include <sstream>

DeliveryService::DeliveryService()
    : nextOrderId(1), nextCourierId(1), distributor(nullptr)
{
}

int DeliveryService::addOrder(const std::string& address, double weightKg)
{
    int id = nextOrderId;                                 // number for the new order
    orders.emplace_back(id, address, weightKg);
    nextOrderId++;
    return id;
}

int DeliveryService::addCourier(const std::string& name)
{
    int id = nextCourierId;                               // number for the new courier
    couriers.emplace_back(id, name);
    nextCourierId++;
    return id;
}

void DeliveryService::addOrderWithStatus(int id, const std::string& address,
                                         double weightKg, OrderStatus status)
{
    orders.emplace_back(id, address, weightKg);
    orders.back().setStatus(status);                      // restore the saved state
    if (id >= nextOrderId)
    {
        nextOrderId = id + 1;                             // next new order gets a free number
    }
}

void DeliveryService::addCourierWithOrder(int id, const std::string& name, int orderId)
{
    couriers.emplace_back(id, name);
    if (orderId != -1)
    {
        couriers.back().takeOrder(orderId);               // courier was busy, he is busy again
    }
    if (id >= nextCourierId)
    {
        nextCourierId = id + 1;                           // next new courier gets a free number
    }
}

size_t DeliveryService::orderCount() const
{
    return orders.size();
}

size_t DeliveryService::courierCount() const
{
    return couriers.size();
}

const Order& DeliveryService::getOrder(size_t index) const
{
    return orders[index];
}

const Courier& DeliveryService::getCourier(size_t index) const
{
    return couriers[index];
}

void DeliveryService::setDistributor(OrderDistributor* newDistributor)
{
    distributor = newDistributor;                         // use another way to give out orders
}

int DeliveryService::distributeOrders()
{
    if (distributor == nullptr)
    {
        std::cout << "No distribution strategy set." << std::endl;
        return 0;
    }
    return distributor->distribute(orders, couriers);     // the strategy does the work
}

bool DeliveryService::startDelivery(int orderId)
{
    for (Order& order : orders)
    {
        if (order.getId() == orderId)
        {
            if (order.getStatus() != OrderStatus::Assigned)
            {
                return false;                             // no courier took this order yet
            }
            order.setStatus(OrderStatus::InTransit);      // courier leaves with the order
            return true;
        }
    }
    return false;                                         // no order with this number
}

bool DeliveryService::markDelivered(int orderId)
{
    for (Order& order : orders)
    {
        if (order.getId() == orderId)
        {
            if (order.getStatus() != OrderStatus::InTransit)
            {
                return false;                             // order is not on the way
            }
            order.setStatus(OrderStatus::Delivered);
            for (Courier& courier : couriers)
            {
                if (courier.getCurrentOrderId() == orderId)
                {
                    courier.finishOrder();                // free the courier who delivered it
                }
            }
            return true;
        }
    }
    return false;                                         // no order with this number
}

bool DeliveryService::saveToFile(const std::string& fileName) const
{
    // one item per line: O|id|weight|status|address or C|id|orderId|name
    std::ofstream file(fileName);
    if (!file.is_open())
    {
        return false;
    }

    for (const Order& order : orders)
    {
        file << "O|" << order.getId() << "|" << order.getWeightKg()
             << "|" << (int)order.getStatus() << "|" << order.getAddress() << "\n";
    }
    for (const Courier& courier : couriers)
    {
        file << "C|" << courier.getId() << "|" << courier.getCurrentOrderId()
             << "|" << courier.getName() << "\n";
    }
    return true;
}

bool DeliveryService::loadFromFile(const std::string& fileName)
{
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        return false;                                     // no file yet, start empty
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream parts(line);
        std::string type;
        std::getline(parts, type, '|');

        std::string a, b, c, rest;
        if (type == "O" && std::getline(parts, a, '|')
                       && std::getline(parts, b, '|')
                       && std::getline(parts, c, '|')
                       && std::getline(parts, rest))
        {
            addOrderWithStatus(std::stoi(a), rest, std::stod(b),
                               (OrderStatus)std::stoi(c));
        }
        else if (type == "C" && std::getline(parts, a, '|')
                             && std::getline(parts, b, '|')
                             && std::getline(parts, rest))
        {
            addCourierWithOrder(std::stoi(a), rest, std::stoi(b));
        }
    }
    return true;
}

void DeliveryService::printOrders() const
{
    if (orders.empty())
    {
        std::cout << "No orders." << std::endl;
        return;
    }
    for (const Order& order : orders)
    {
        order.print();
    }
}

void DeliveryService::printCouriers() const
{
    if (couriers.empty())
    {
        std::cout << "No couriers." << std::endl;
        return;
    }
    for (const Courier& courier : couriers)
    {
        courier.print();
    }
}

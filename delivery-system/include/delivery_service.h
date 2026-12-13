#pragma once
#include "distributor_creator.h"
#include "validation.h"
#include <vector>

/// Manage orders and couriers. Choose a rule before you distribute orders.
class DeliveryService {
    std::vector<Order> orders;
    std::vector<Courier> couriers;
    int nextOrderId = 1;
    int nextCourierId = 1;
    std::unique_ptr<OrderDistributor> distributor;
public:
    /// Start with two empty lists and no rule.
    DeliveryService() = default;

    /// Each service owns its rule. You cannot copy a service.
    DeliveryService(const DeliveryService&) = delete;

    /// Do not copy the lists or the rule from another service.
    DeliveryService& operator=(const DeliveryService&) = delete;

    /// Move the lists and the rule into a new service.
    DeliveryService(DeliveryService&&) noexcept = default;

    /// Replace the current lists and rule with those from another service.
    DeliveryService& operator=(DeliveryService&&) noexcept = default;

    /// Add a waiting order and return its ID. Use a one-line address and a weight from 0
    /// to 1000 kg.
    /// Invalid data or a full ID range causes a DeliveryError.
    int addOrder(const std::string& address, double weightKg);

    /// Add a free courier and return the new ID. A blank name, a line break or a full ID
    /// range causes a DeliveryError.
    int addCourier(const std::string& name);

    /// Count all orders, including orders that have arrived.
    std::size_t orderCount() const { return orders.size(); }

    /// Count orders with this status. Use OrderStatus::Created for waiting orders.
    std::size_t orderCount(OrderStatus status) const;

    /// Count both free and busy couriers.
    std::size_t courierCount() const { return couriers.size(); }

    /// Read an order by position, starting at 0. An invalid position throws
    /// std::out_of_range.
    /// Get the reference again after adding or loading orders.
    const Order& getOrder(std::size_t index) const { return orders.at(index); }

    /// Read a courier by position, starting at 0. An invalid position throws
    /// std::out_of_range.
    /// Get the reference again after adding or loading couriers.
    const Courier& getCourier(std::size_t index) const { return couriers.at(index); }

    /// Change the rule for waiting orders. If the creator returns a null pointer, the
    /// service keeps the old rule and throws DeliveryError.
    void setDistributor(const DistributorCreator& creator);

    /// Return the number of new assignments. Without a rule or a free courier, this
    /// returns 0.
    int distributeOrders();

    /// Start an assigned order by ID. Return false if the ID or status is wrong.
    bool startDelivery(int orderId);

    /// Finish a delivery and free its courier. Return false if the order is missing, is
    /// not in transit or has no courier.
    bool markDelivered(int orderId);

    /// Save both lists. Return true after the new file replaces the old one.
    /// The app needs space for a temporary folder next to the file.
    bool saveToFile(const std::string& fileName) const;

    /// Load both lists and keep the current rule. An empty file clears both lists.
    /// If a check fails, return false and keep the old lists.
    bool loadFromFile(const std::string& fileName);

    /// Show each order and its status in the console.
    void printOrders() const;

    /// Show each courier and the ID of any order they carry.
    void printCouriers() const;
};

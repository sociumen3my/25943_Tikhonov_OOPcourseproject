#pragma once
#include "person.h"

/// A common set of actions for anyone who can take one order at a time.
class Assignable {
public:
    /// Allow safe cleanup through the base class.
    virtual ~Assignable() = default;

    /// Check if the person already has an order.
    virtual bool isBusy() const = 0;

    /// Give this order to the person.
    virtual void takeOrder(int orderId) = 0;

    /// Make the person free for a new order.
    virtual void finishOrder() = 0;
};

/// A courier has a name, an ID and space for one order.
class Courier final : public Person, public Assignable {

    /// A free courier has no current order.
    int currentOrderId = -1;

    /// Add the work status and any current order ID to the name and ID.
    void write(std::ostream& out) const override;
public:
    /// Use the name and ID from Person. A new courier is free.
    using Person::Person;

    /// Return true if the courier has an order.
    bool isBusy() const override { return currentOrderId != -1; }

    /// Get the current order ID, or -1 if the courier is free.
    int getCurrentOrderId() const { return currentOrderId; }

    /// Take an order. A busy courier or an ID below 1 causes a DeliveryError.
    void takeOrder(int orderId) override;

    /// Clear the order ID. The courier can take another order.
    void finishOrder() override { currentOrderId = -1; }
};

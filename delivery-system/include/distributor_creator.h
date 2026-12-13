#pragma once
#include "order_distributor.h"
#include <memory>

/// Base class for the Factory Method pattern. Each child class makes one rule.
class DistributorCreator {
public:
    /// Allow safe cleanup through the base class.
    virtual ~DistributorCreator() = default;

    /// Create a rule for DeliveryService::setDistributor(). The caller owns the rule.
    [[nodiscard]] virtual std::unique_ptr<OrderDistributor> create() const = 0;
};

/// Make a rule that follows the order list.
class FirstFreeCreator final : public DistributorCreator {
public:
    /// Return a new FirstFreeDistributor.
    std::unique_ptr<OrderDistributor> create() const override;
};

/// Make a rule that starts with the heaviest parcel.
class HeavyFirstCreator final : public DistributorCreator {
public:
    /// Return a new HeavyFirstDistributor.
    std::unique_ptr<OrderDistributor> create() const override;
};

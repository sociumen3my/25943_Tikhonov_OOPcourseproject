#pragma once
#include <iosfwd>
#include <string>

/// The app uses these numbers in data.txt. Keep them in this order.
enum class OrderStatus {
    Created = 0,   ///< The order is waiting for a courier.
    Assigned = 1,  ///< A courier has the order.
    InTransit = 2, ///< The courier is on the way.
    Delivered = 3  ///< The customer has the order.
};

/// Get the name of a status. An unknown value gives the text Unknown.
std::string statusToString(OrderStatus status);

/// Write the numeric status code to the stream.
std::ostream& operator<<(std::ostream& out, OrderStatus status);

/// Read a code from 0 to 3. A bad code sets the fail flag and keeps the old status.
std::istream& operator>>(std::istream& in, OrderStatus& status);

/// One parcel, its address and its progress.
class Order {
    int id;
    std::string address;
    double weightKg;
    OrderStatus status;
public:
    /// The largest weight the app accepts, in kg.
    static constexpr double maxWeight = 1000.0;

    /// Create an order with a positive ID, a one-line address and a weight from 0 to 1000
    /// kg.
    /// New orders start at Created. Invalid data causes a DeliveryError.
    Order(int id, std::string address, double weightKg,
          OrderStatus status = OrderStatus::Created);

    /// Get the ID that stays with the order.
    int getId() const { return id; }

    /// Read the delivery address.
    const std::string& getAddress() const { return address; }

    /// Get the weight in kg.
    double getWeightKg() const { return weightKg; }

    /// Get the current step of the delivery.
    OrderStatus getStatus() const { return status; }

    /// Return true only when the order is waiting for a courier.
    bool isReadyForCourier() const { return status == OrderStatus::Created; }

    /// Move to the next step. Skipping, repeating or reversing a step causes a
    /// DeliveryError.
    void setStatus(OrderStatus next);

    /// Show the ID, address, weight and status in the console.
    void print() const;
};

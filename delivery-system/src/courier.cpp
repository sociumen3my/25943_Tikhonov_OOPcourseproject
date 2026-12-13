#include "courier.h"
#include "validation.h"
#include <ostream>

void Courier::takeOrder(int orderId) {
    if (orderId <= 0 || isBusy())
        throw DeliveryError("Invalid order id or busy courier");
    currentOrderId = orderId;
}

void Courier::write(std::ostream& out) const {
    Person::write(out);
    out << " | status: " << (isBusy() ? "busy" : "free");
    if (isBusy()) out << " | order #" << currentOrderId;
}

#ifndef DELIVERY_SERVICE_H
#define DELIVERY_SERVICE_H

#include <vector>
#include <string>
#include "order.h"
#include "courier.h"
#include "order_distributor.h"

class DeliveryService                                     // класс "диспетчер доставки"
{
private:
    std::vector<Order> orders;                            // список всех заказов
    std::vector<Courier> couriers;                        // список всех курьеров
    int nextOrderId;                                      // номер для следующего заказа
    int nextCourierId;                                    // номер для следующего курьера
    OrderDistributor* distributor;                        // текущая стратегия раздачи

public:
    DeliveryService();

    int addOrder(const std::string& address, double weightKg); // добавить заказ, вернуть его номер

    int addCourier(const std::string& name);              // добавить курьера, вернуть его номер

    size_t orderCount() const;
    size_t courierCount() const;

    const Order& getOrder(size_t index) const;
    const Courier& getCourier(size_t index) const;

    int distributeOrders();                               // раздать заказы по текущей стратегии

    void setDistributor(OrderDistributor* newDistributor); // сменить стратегию раздачи

    bool markDelivered(int orderId);                      // отметить заказ доставленным

    void printOrders() const;
    void printCouriers() const;
};

#endif

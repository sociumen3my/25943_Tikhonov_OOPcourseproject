#include <gtest/gtest.h>
#include <cstdio>
#include <sstream>
#include <memory>
#include "order.h"
#include "courier.h"
#include "delivery_service.h"
#include "first_free_distributor.h"
#include "heavy_first_distributor.h"

// ---------------- Order ----------------

TEST(OrderTest, NewOrderIsReadyForCourier)
{
    Order order(1, "Lenina 15", 2.5);
    EXPECT_EQ(order.getId(), 1);
    EXPECT_EQ(order.getAddress(), "Lenina 15");
    EXPECT_DOUBLE_EQ(order.getWeightKg(), 2.5);
    EXPECT_EQ(order.getStatus(), OrderStatus::Created);
    EXPECT_TRUE(order.isReadyForCourier());
}

TEST(OrderTest, AssignedOrderIsNotReadyForCourier)
{
    Order order(1, "Lenina 15", 2.5);
    order.setStatus(OrderStatus::Assigned);
    EXPECT_FALSE(order.isReadyForCourier());
}

TEST(OrderTest, StatusToString)
{
    EXPECT_EQ(statusToString(OrderStatus::Created), "Created");
    EXPECT_EQ(statusToString(OrderStatus::Assigned), "Assigned");
    EXPECT_EQ(statusToString(OrderStatus::InTransit), "InTransit");
    EXPECT_EQ(statusToString(OrderStatus::Delivered), "Delivered");
}

// ---------------- Person and Courier (inheritance) ----------------

TEST(PersonTest, IdAndName)
{
    Person person(7, "Olga");
    EXPECT_EQ(person.getId(), 7);
    EXPECT_EQ(person.getName(), "Olga");
}

TEST(CourierTest, NewCourierIsFree)
{
    Courier courier(1, "Ivan");
    EXPECT_TRUE(courier.isBusy() == false);
    EXPECT_EQ(courier.getCurrentOrderId(), -1);
    EXPECT_EQ(courier.getName(), "Ivan");      // name comes from Person
}

TEST(CourierTest, TakeOrderAndFinish)
{
    Courier courier(1, "Ivan");
    courier.takeOrder(5);
    EXPECT_TRUE(courier.isBusy());
    EXPECT_EQ(courier.getCurrentOrderId(), 5);
    courier.finishOrder();
    EXPECT_FALSE(courier.isBusy());
    EXPECT_EQ(courier.getCurrentOrderId(), -1);
}

TEST(CourierTest, PolymorphicPrintThroughBasePointer)
{
    std::unique_ptr<Person> person = std::make_unique<Courier>(1, "Ivan");
    std::ostringstream stream;
    stream << *person;
    EXPECT_EQ(stream.str(), "Person #1 | name: Ivan | status: free");
}

TEST(CourierTest, PrintShowsBusyOrder)
{
    Courier courier(1, "Ivan");
    courier.takeOrder(3);
    std::ostringstream stream;
    stream << courier;
    EXPECT_EQ(stream.str(), "Person #1 | name: Ivan | status: busy | order #3");
}

// ---------------- Distribution strategies (Strategy pattern) ----------------

TEST(FirstFreeDistributorTest, GivesOrdersToFreeCouriers)
{
    DeliveryService service;
    FirstFreeCreator strategy;
    service.setDistributor(strategy);

    service.addOrder("A", 1.0);
    service.addOrder("B", 2.0);
    service.addCourier("Ivan");
    service.addCourier("Petr");

    EXPECT_EQ(service.distributeOrders(), 2);
    EXPECT_EQ(service.getOrder(0).getStatus(), OrderStatus::Assigned);
    EXPECT_EQ(service.getOrder(1).getStatus(), OrderStatus::Assigned);
    EXPECT_TRUE(service.getCourier(0).isBusy());
    EXPECT_TRUE(service.getCourier(1).isBusy());
}

TEST(FirstFreeDistributorTest, NoCouriersNothingDistributed)
{
    DeliveryService service;
    FirstFreeCreator strategy;
    service.setDistributor(strategy);
    service.addOrder("A", 1.0);
    EXPECT_EQ(service.distributeOrders(), 0);
}

TEST(HeavyFirstDistributorTest, HeaviestOrderIsGivenFirst)
{
    DeliveryService service;
    HeavyFirstCreator strategy;
    service.setDistributor(strategy);

    service.addOrder("light", 1.0);
    service.addOrder("heavy", 10.0);
    service.addCourier("Ivan");               // only one free courier

    EXPECT_EQ(service.distributeOrders(), 1);
    // Order 2 is heavier. Order 1 must wait.
    EXPECT_EQ(service.getCourier(0).getCurrentOrderId(), 2);
    EXPECT_EQ(service.getOrder(0).getStatus(), OrderStatus::Created);
}

TEST(DeliveryServiceTest, NoStrategyDistributesNothing)
{
    DeliveryService service;
    service.addOrder("A", 1.0);
    service.addCourier("Ivan");
    EXPECT_EQ(service.distributeOrders(), 0);
}

// ---------------- Delivery lifecycle ----------------

TEST(DeliveryServiceTest, CannotStartDeliveryBeforeAssignment)
{
    DeliveryService service;
    service.addOrder("A", 1.0);
    EXPECT_FALSE(service.startDelivery(1));
}

TEST(DeliveryServiceTest, FullLifecycle)
{
    DeliveryService service;
    FirstFreeCreator strategy;
    service.setDistributor(strategy);

    service.addOrder("A", 1.0);
    service.addCourier("Ivan");

    service.distributeOrders();
    EXPECT_TRUE(service.startDelivery(1));
    EXPECT_EQ(service.getOrder(0).getStatus(), OrderStatus::InTransit);
    EXPECT_TRUE(service.markDelivered(1));
    EXPECT_EQ(service.getOrder(0).getStatus(), OrderStatus::Delivered);
    EXPECT_FALSE(service.getCourier(0).isBusy());   // courier is free again
}

TEST(DeliveryServiceTest, UnknownOrderIdFails)
{
    DeliveryService service;
    EXPECT_FALSE(service.startDelivery(99));
    EXPECT_FALSE(service.markDelivered(99));
}

TEST(DeliveryServiceTest, PrintFunctionsRunWithoutErrors)
{
    DeliveryService service;
    service.printOrders();                       // Both lists are empty.
    service.printCouriers();

    service.addOrder("A", 1.0);
    service.addCourier("Ivan");
    service.printOrders();                       // Both lists have data.
    service.printCouriers();
}

// ---------------- Storage (data between runs) ----------------

class StorageTest : public ::testing::Test
{
protected:
    std::string fileName;

    void SetUp() override
    {
        fileName = std::string(::testing::UnitTest::GetInstance()->current_test_info()->name()) + ".test.txt";
        std::remove(fileName.c_str());
    }

    void TearDown() override
    {
        std::remove(fileName.c_str());
    }
};

TEST_F(StorageTest, MissingFileReturnsFalse)
{
    DeliveryService service;
    EXPECT_FALSE(service.loadFromFile(fileName));
}

TEST_F(StorageTest, SaveAndLoadKeepsOrdersAndCouriers)
{
    FirstFreeCreator strategy;

    DeliveryService first;
    first.setDistributor(strategy);
    first.addOrder("Lenina 15", 2.5);
    first.addOrder("Kirova 3", 1.0);
    first.addCourier("Ivan");
    first.addCourier("Petr");
    first.distributeOrders();
    first.startDelivery(1);

    ASSERT_TRUE(first.saveToFile(fileName));

    DeliveryService second;
    ASSERT_TRUE(second.loadFromFile(fileName));

    ASSERT_EQ(second.orderCount(), 2u);
    ASSERT_EQ(second.courierCount(), 2u);
    EXPECT_EQ(second.getOrder(0).getAddress(), "Lenina 15");
    EXPECT_DOUBLE_EQ(second.getOrder(0).getWeightKg(), 2.5);
    EXPECT_EQ(second.getOrder(0).getStatus(), OrderStatus::InTransit);
    EXPECT_EQ(second.getOrder(1).getStatus(), OrderStatus::Assigned);
    EXPECT_EQ(second.getCourier(0).getName(), "Ivan");
    EXPECT_TRUE(second.getCourier(0).isBusy());
    EXPECT_EQ(second.getCourier(0).getCurrentOrderId(), 1);
}

TEST_F(StorageTest, AfterLoadNewNumbersDoNotRepeatOld)
{
    DeliveryService first;
    first.addOrder("A", 1.0);
    first.addCourier("Ivan");
    ASSERT_TRUE(first.saveToFile(fileName));

    DeliveryService second;
    ASSERT_TRUE(second.loadFromFile(fileName));
    int newId = second.addOrder("B", 2.0);
    EXPECT_EQ(newId, 2);                       // next free number after loading
}

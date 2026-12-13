#include <iostream>
#include "menu.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>
#include <type_traits>
#include <utility>

namespace fs = std::filesystem;
static_assert(std::is_abstract_v<DistributorCreator>);
static_assert(std::is_abstract_v<OrderDistributor>);
static_assert(std::has_virtual_destructor_v<Person>);
static_assert(!std::is_copy_constructible_v<DeliveryService>);
static_assert(std::is_nothrow_move_constructible_v<DeliveryService>);

TEST(FactoryTest, VirtualCreationAndSwitchKeepAssignments) {
    FirstFreeCreator queue;
    const DistributorCreator& creator = queue;
    DeliveryService s;
    s.setDistributor(creator);
    s.addCourier("Ivan");
    s.addOrder("A", 1);
    s.addOrder("B", 2);
    s.addOrder("C", 10);
    ASSERT_EQ(s.distributeOrders(), 1);
    s.setDistributor(HeavyFirstCreator{});
    EXPECT_EQ(s.distributeOrders(), 0);
    EXPECT_EQ(s.getCourier(0).getCurrentOrderId(), 1);
    ASSERT_TRUE(s.startDelivery(1));
    ASSERT_TRUE(s.markDelivered(1));
    ASSERT_EQ(s.distributeOrders(), 1);
    EXPECT_EQ(s.getCourier(0).getCurrentOrderId(), 3);
    EXPECT_EQ(s.orderCount(OrderStatus::Created), 1u);
}

TEST(FactoryTest, FailedCreationKeepsOldStrategy) {
    struct EmptyCreator final : DistributorCreator {
        std::unique_ptr<OrderDistributor> create() const override { return nullptr; }
    };
    DeliveryService s;
    s.setDistributor(FirstFreeCreator{});
    EXPECT_THROW(s.setDistributor(EmptyCreator{}), DeliveryError);
    s.addCourier("A");
    s.addOrder("B", 1);
    EXPECT_EQ(s.distributeOrders(), 1);
}

TEST(FactoryTest, EqualWeightsKeepQueueOrderAndNoDuplicateAssignment) {
    DeliveryService s;
    s.setDistributor(HeavyFirstCreator{});
    for (int i = 0; i < 30; ++i) s.addOrder("Same", 3);
    s.addCourier("One");
    s.addCourier("Two");
    EXPECT_EQ(s.distributeOrders(), 2);
    EXPECT_EQ(s.getCourier(0).getCurrentOrderId(), 1);
    EXPECT_EQ(s.getCourier(1).getCurrentOrderId(), 2);
    EXPECT_EQ(s.distributeOrders(), 0);
}

TEST(DomainTest, InvalidInputDoesNotConsumeIds) {
    DeliveryService s;
    for (double weight : {-0.1, 1000.1, std::numeric_limits<double>::infinity(),
                          std::numeric_limits<double>::quiet_NaN()})
        EXPECT_THROW(s.addOrder("A", weight), DeliveryError);
    EXPECT_THROW(s.addOrder("  ", 1), DeliveryError);
    EXPECT_THROW(s.addOrder("A\nB", 3), DeliveryError);
    EXPECT_THROW(s.addCourier(""), DeliveryError);
    EXPECT_EQ(s.addCourier("Иван"), 1);
    EXPECT_EQ(s.addOrder("A", 0), 1);
    EXPECT_EQ(s.addOrder("B", 1000), 2);
    EXPECT_THROW(s.getOrder(2), std::out_of_range);
    EXPECT_THROW(s.getCourier(1), std::out_of_range);
}

TEST(DomainTest, RejectsSkippedReversedAndRepeatedTransitions) {
    Order o(1, "A", 1);
    EXPECT_THROW(o.setStatus(OrderStatus::Delivered), DeliveryError);
    o.setStatus(OrderStatus::Assigned);
    EXPECT_THROW(o.setStatus(OrderStatus::Created), DeliveryError);
    o.setStatus(OrderStatus::InTransit);
    o.setStatus(OrderStatus::Delivered);
    EXPECT_THROW(o.setStatus(OrderStatus::Delivered), DeliveryError);
    EXPECT_EQ(statusToString(static_cast<OrderStatus>(44)), "Unknown");
}

TEST(DomainTest, AssignmentThroughSecondBase) {
    Courier c(1, "Ivan");
    Assignable& a = c;
    EXPECT_THROW(a.takeOrder(-1), DeliveryError);
    a.takeOrder(7);
    EXPECT_THROW(a.takeOrder(8), DeliveryError);
    EXPECT_EQ(c.getCurrentOrderId(), 7);
    a.finishOrder();
    EXPECT_FALSE(a.isBusy());
}

TEST(DomainTest, CopyAndMovePreserveIndependentOrders) {
    Order original(7, "A", 0.125);
    Order copy = original;
    copy.setStatus(OrderStatus::Assigned);
    EXPECT_TRUE(original.isReadyForCourier());
    Order moved(std::move(copy));
    original = moved;
    EXPECT_EQ(original.getStatus(), OrderStatus::Assigned);
    original = Order(8, "B", 2);
    EXPECT_EQ(original.getId(), 8);
    DeliveryService source;
    source.setDistributor(FirstFreeCreator{});
    source.addOrder("X", 1);
    source.addCourier("Y");
    DeliveryService destination(std::move(source));
    EXPECT_EQ(destination.distributeOrders(), 1);
}

TEST(DomainTest, StatusOperatorsRejectBadInput) {
    std::stringstream io;
    io << OrderStatus::InTransit << " 99";
    OrderStatus state = OrderStatus::Created;
    ASSERT_TRUE(io >> state);
    EXPECT_EQ(state, OrderStatus::InTransit);
    EXPECT_FALSE(io >> state);
    EXPECT_EQ(state, OrderStatus::InTransit);
}

class SnapshotTest : public ::testing::Test {
protected:
    std::string path;
    void SetUp() override {
        path = std::string(::testing::UnitTest::GetInstance()->current_test_info()->name()) + ".test.txt";
    }
    void TearDown() override { fs::remove(path); }
};

TEST_F(SnapshotTest, MalformedSnapshotsDoNotChangeLiveData) {
    DeliveryService service;
    service.addOrder("keep", 4);
    service.addCourier("Ivan");
    for (auto line : {"O|1|1|0|valid\nX|1|bad", "O|x|1|0|A", "O|1|1|8|A",
             "O|1|1|garbage|A", "O|1|2x|0|A", "O|1|-1|0|A", "O|1|2|0|",
             "O|1|2|0|A\nO|1|1|0|B", "C|1|-1|A\nC|1|-1|B",
             "C|2|1|A", "O|1|2|1|A", "O|1|2|3|A\nC|1|1|B",
             "O|1|1|1|A\nC|1|1|B\nC|2|1|C", "C|1|0|A", "O|2147483647|2|0|A"}) {
        SCOPED_TRACE(line);
        std::ofstream(path) << line;
        EXPECT_FALSE(service.loadFromFile(path));
        ASSERT_EQ(service.orderCount(), 1u);
        EXPECT_EQ(service.getOrder(0).getAddress(), "keep");
        EXPECT_EQ(service.getCourier(0).getName(), "Ivan");
    }
    EXPECT_EQ(service.addOrder("next", 2), 2);
}

TEST_F(SnapshotTest, RepeatedLoadReplacesRecordsAndKeepsStrategy) {
    std::ofstream(path, std::ios::binary) << "C|7|-1|Женя\r\n\r\nO|42|0.1|0|A|B\r\nO|4|9|0|C";
    DeliveryService s;
    s.setDistributor(HeavyFirstCreator{});
    ASSERT_TRUE(s.loadFromFile(path));
    ASSERT_TRUE(s.loadFromFile(path));
    ASSERT_EQ(s.orderCount(), 2u);
    EXPECT_EQ(s.getOrder(0).getAddress(), "A|B");
    EXPECT_EQ(s.distributeOrders(), 1);
    EXPECT_EQ(s.getCourier(0).getCurrentOrderId(), 4);
    EXPECT_EQ(s.addCourier("Ivan"), 8);
    EXPECT_EQ(s.addOrder("D", 1.234567890123), 43);
    ASSERT_TRUE(s.saveToFile(path));
    ASSERT_TRUE(s.loadFromFile(path));
    EXPECT_EQ(s.getOrder(2).getWeightKg(), 1.234567890123);
}

TEST_F(SnapshotTest, FailedSavePreservesFile) {
    DeliveryService service;
    EXPECT_FALSE(service.saveToFile(""));
    std::ofstream(path) << "original";
    ASSERT_TRUE(fs::create_directory(path + ".saving"));
    EXPECT_FALSE(service.saveToFile(path));
    fs::remove(path + ".saving");
    std::string line;
    std::ifstream(path) >> line;
    EXPECT_EQ(line, "original");
    EXPECT_FALSE(service.saveToFile(path + "/missing"));
}

TEST_F(SnapshotTest, EmptySnapshotCanReplaceExistingData) {
    DeliveryService service;
    ASSERT_TRUE(service.saveToFile(path));
    service.addOrder("X", 8);
    ASSERT_TRUE(service.loadFromFile(path));
    EXPECT_EQ(service.orderCount(), 0u);
}

namespace {
struct ConsoleSession {
    std::istringstream input;
    std::ostringstream output;
    std::streambuf *oldIn, *oldOut;
    explicit ConsoleSession(const std::string& text) : input(text),
        oldIn(std::cin.rdbuf(input.rdbuf())), oldOut(std::cout.rdbuf(output.rdbuf())) {}
    ~ConsoleSession() {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
    }
};
}

TEST(MenuTest, FullSessionIncludingRejections) {
    ConsoleSession io("bad\n1\nA\n1\n1\nB\n10\n2\nIvan\n4\n2\n8\n3\n5\n2\n4\n2\n6\n7\n5\n2\n8\n3\n0\n");
    DeliveryService s;
    Menu menu(s);
    while (menu.handle()) {}
    EXPECT_EQ(s.getOrder(1).getStatus(), OrderStatus::Delivered);
    EXPECT_EQ(s.getCourier(0).getCurrentOrderId(), 1);
    EXPECT_NE(io.output.str().find("Cannot start delivery"), std::string::npos);
    EXPECT_NE(io.output.str().find("Cannot deliver"), std::string::npos);
}

TEST(MenuTest, RejectsInvalidNumbersAndExitsAtEndOfInput) {
    ConsoleSession io("1\nA\n1kg\n1\nB\n-2\n2\n\n1\nC\n1001\n");
    DeliveryService s;
    Menu menu(s);
    while (menu.handle()) {}
    EXPECT_EQ(s.orderCount(), 0u);
    EXPECT_EQ(s.courierCount(), 0u);
    EXPECT_NE(io.output.str().find("Invalid name"), std::string::npos);
}

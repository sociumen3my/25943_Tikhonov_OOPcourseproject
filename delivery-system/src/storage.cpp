#include "delivery_service.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <set>
#include <sstream>
#include <utility>

namespace {
namespace fs = std::filesystem;

// Keep new items here until the whole file passes the checks.
template<class T>
struct Records {
    std::vector<T> items;
    std::set<int> ids;
    int nextId = 1;

    void add(T value) {
        const int id = value.getId();
        if (id == std::numeric_limits<int>::max() || !ids.insert(id).second)
            throw DeliveryError("Duplicate or exhausted identifier");
        items.push_back(std::move(value));
        nextId = std::max(nextId, id + 1);
    }
};

template<class T>
T field(std::istream& line) {
    T value{};
    if (!(line >> value) || line.get() != '|')
        throw DeliveryError("Malformed field");
    return value;
}

std::string remainingText(std::istream& line) {
    std::string text;
    std::getline(line, text);
    return text;
}

// Only one writer can use this folder at a time.
struct StagingFile {
    fs::path directory;
    fs::path file;
    ~StagingFile() {
        std::error_code ec;
        fs::remove(file, ec);
        fs::remove(directory, ec);
    }
};
}

bool DeliveryService::saveToFile(const std::string& fileName) const {
    if (fileName.empty()) return false;
    const fs::path target(fileName);
    const fs::path dir = target.string() + ".saving";
    std::error_code ec;
    if (!fs::create_directory(dir, ec)) return false;
    StagingFile tmp{dir, dir / "snapshot"};
    std::ofstream out(tmp.file);
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const auto& order : orders)
        out << "O|" << order.getId() << "|" << order.getWeightKg() << "|"
            << order.getStatus() << "|" << order.getAddress() << '\n';
    for (const auto& courier : couriers)
        out << "C|" << courier.getId() << "|" << courier.getCurrentOrderId()
            << "|" << courier.getName() << '\n';
    out.close();
    if (!out) return false;
    fs::rename(tmp.file, target, ec);
    return !ec;
}

bool DeliveryService::loadFromFile(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file) return false;
    Records<Order> pendingOrders;
    Records<Courier> pendingCouriers;
    std::set<int> active, assigned;
    std::string text;
    try {
        while (std::getline(file, text)) {
            if (!text.empty() && text.back() == '\r') text.pop_back();
            if (text.empty()) continue;
            std::istringstream line(text);
            line.imbue(std::locale::classic());
            const auto type = field<char>(line);
            const auto id = field<int>(line);
            if (type == 'O') {
                const auto weight = field<double>(line);
                const auto status = field<OrderStatus>(line);
                pendingOrders.add(Order(id, remainingText(line), weight, status));
                if (status == OrderStatus::Assigned || status == OrderStatus::InTransit)
                    active.insert(id);
            } else if (type == 'C') {
                const auto ownerOrder = field<int>(line);
                Courier c(id, remainingText(line));
                if (ownerOrder != -1) {
                    if (!assigned.insert(ownerOrder).second) return false;
                    c.takeOrder(ownerOrder);
                }
                pendingCouriers.add(std::move(c));
            } else return false;
        }
    } catch (const DeliveryError&) {
        return false;
    }
    if (file.bad() || !file.eof() || assigned != active) return false;
    orders = std::move(pendingOrders.items);
    couriers = std::move(pendingCouriers.items);
    nextOrderId = pendingOrders.nextId;
    nextCourierId = pendingCouriers.nextId;
    return true;
}

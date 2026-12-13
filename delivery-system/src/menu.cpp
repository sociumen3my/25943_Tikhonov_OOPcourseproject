#include "menu.h"
#include <iostream>
#include <sstream>
#include <string>

static void printMenu()
{
    std::cout << std::endl;
    std::cout << "1. New order" << std::endl;
    std::cout << "2. New courier" << std::endl;
    std::cout << "3. Distribute orders to couriers" << std::endl;
    std::cout << "4. Start delivery" << std::endl;
    std::cout << "5. Mark order delivered" << std::endl;
    std::cout << "6. Show orders" << std::endl;
    std::cout << "7. Show couriers" << std::endl;
    std::cout << "8. Switch strategy" << std::endl;
    std::cout << "0. Save and exit" << std::endl;
    std::cout << "> ";
}

template<class T>
static T readNumber() {
    std::string line;
    if (!std::getline(std::cin, line)) return T(-1);
    std::istringstream input(line);
    T value;
    char extra;
    if (!(input >> value) || (input >> extra)) return T(-1);
    return value;
}

Menu::Menu(DeliveryService& service) : service(service) {
    service.setDistributor(FirstFreeCreator{});
    printMenu();
}

bool Menu::handle() {
    int choice = readNumber<int>();
    if (!std::cin) return false;
    try {
        switch (choice)
        {
            case 1:
            {
                std::string address;
                std::cout << "Address: ";
                std::getline(std::cin, address);
                std::cout << "Weight (kg): ";
                double weight = readNumber<double>();
                if (address.empty() || weight < 0)
                {
                    std::cout << "Invalid input." << std::endl;
                    break;
                }
                int id = service.addOrder(address, weight);
                std::cout << "Order #" << id << " created." << std::endl;
                break;
            }
            case 2:
            {
                std::string name;
                std::cout << "Courier name: ";
                std::getline(std::cin, name);
                if (name.empty())
                {
                    std::cout << "Invalid name." << std::endl;
                    break;
                }
                int id = service.addCourier(name);
                std::cout << "Courier #" << id << " hired." << std::endl;
                break;
            }
            case 3:
            {
                int count = service.distributeOrders();
                service.printCouriers();
                std::cout << "Distributed: " << count << " order(s)." << std::endl;
                break;
            }
            case 4:
            {
                std::cout << "Order id: ";
                int id = readNumber<int>();
                if (service.startDelivery(id))
                {
                    std::cout << "Courier left with order #" << id << std::endl;
                }
                else
                {
                    std::cout << "Cannot start delivery of order #" << id << std::endl;
                }
                break;
            }
            case 5:
            {
                std::cout << "Order id: ";
                int id = readNumber<int>();
                if (service.markDelivered(id))
                {
                    std::cout << "Order #" << id << " delivered." << std::endl;
                }
                else
                {
                    std::cout << "Cannot deliver order #" << id << std::endl;
                }
                break;
            }
            case 6:
            {
                service.printOrders();
                break;
            }
            case 7:
            {
                service.printCouriers();
                break;
            }
            case 8:
            {
                useFirstFree = !useFirstFree;
                if (useFirstFree) service.setDistributor(FirstFreeCreator{});
                else service.setDistributor(HeavyFirstCreator{});
                std::cout << "Strategy: "
                          << (useFirstFree ? "first free courier" : "heaviest first")
                          << std::endl;
                break;
            }
            case 0:
                return false;
            default:
                std::cout << "Unknown option." << std::endl;
                break;
        }
    } catch (const DeliveryError& ex) {
        std::cout << ex.what() << std::endl;
    }
    printMenu();
    return true;
}

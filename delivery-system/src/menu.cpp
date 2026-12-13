#include "menu.h"
#include <iostream>
#include <limits>
#include <string>

void printMenu()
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

static int readInt()
{
    int value = 0;
    if (!(std::cin >> value))
    {
        // wrong input, clean the stream and treat it as an unknown choice
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return value;
}

static double readDouble()
{
    double value = 0.0;
    if (!(std::cin >> value))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return value;
}

static void readLine(std::string& out)
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, out);
}

bool handleMenu(DeliveryService& service,
                OrderDistributor& firstFree,
                OrderDistributor& heavyFirst)
{
    int choice = readInt();
    switch (choice)
    {
        case 1:
        {
            std::string address;
            std::cout << "Address: ";
            readLine(address);
            std::cout << "Weight (kg): ";
            double weight = readDouble();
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
            readLine(name);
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
            std::cout << "Distributed: " << count << " order(s)." << std::endl;
            break;
        }
        case 4:
        {
            std::cout << "Order id: ";
            int id = readInt();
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
            int id = readInt();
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
            // Strategy in action: we just point the service to another object
            static bool useFirstFree = true;
            useFirstFree = !useFirstFree;
            service.setDistributor(useFirstFree ? &firstFree : &heavyFirst);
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
    printMenu();
    return true;
}

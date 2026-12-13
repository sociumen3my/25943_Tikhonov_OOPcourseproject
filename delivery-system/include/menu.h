#ifndef MENU_H
#define MENU_H

#include "delivery_service.h"
#include "order_distributor.h"

// show the menu text on the screen
void printMenu();

// show the menu, read one choice and run it
// returns false when the user chooses to exit
bool handleMenu(DeliveryService& service,
                OrderDistributor& firstFree,
                OrderDistributor& heavyFirst);

#endif

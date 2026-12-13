#pragma once
#include "delivery_service.h"

/// Run one console session. The service must stay alive while the menu uses it.
class Menu {
    DeliveryService& service;
    bool useFirstFree = true;
public:
    /// Set the rule to list order and show the menu.
    explicit Menu(DeliveryService& service);

    /// Run one command. Return false when the user enters 0 or the input ends.
    bool handle();
};

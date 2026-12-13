#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include "delivery_service.h"

class QTableWidget;
class QCloseEvent;

/// The main Qt window. Use the buttons to add orders, choose a rule and track deliveries.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// Load data.txt if it exists. Disable the controls if the file is invalid.
    explicit MainWindow(QWidget* parent = nullptr);

private:
    DeliveryService service;
    bool canSave = true;
    QTableWidget* ordersTable;
    QTableWidget* couriersTable;
    bool useFirstFree;

    /// Build the two tables and connect the buttons.
    void buildLayout();

    /// Update the tables and the rule in the window title.
    void refresh();

    /// Get the selected order ID, or -1 if no row is selected.
    int selectedOrderId();

protected:
    /// Save before closing. If the save fails, ask the user what to do.
    void closeEvent(QCloseEvent* event) override;

private slots:
    /// Ask for the address and weight.
    void newOrder();

    /// Ask for the name of a new courier.
    void hireCourier();

    /// Give waiting orders to free couriers.
    void distribute();

    /// Start the selected delivery.
    void startDelivery();

    /// Finish the selected delivery and free the courier.
    void markDelivered();

    /// Switch between list order and weight order.
    void switchStrategy();

    /// Save both lists to data.txt. Return true on success.
    bool saveData();
};

#endif

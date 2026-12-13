#include "main_window.h"

#include <QApplication>
#include <QCloseEvent>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QFileInfo>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ordersTable(nullptr), couriersTable(nullptr), useFirstFree(true)
{
    setWindowTitle("Delivery Order Management System");
    service.setDistributor(FirstFreeCreator{});
    if (QFileInfo::exists("data.txt") && !service.loadFromFile("data.txt")) {
        canSave = false;
        QMessageBox::critical(this, "Load", "Invalid data.txt. Original file kept. Fix it and restart.");
    }
    buildLayout();
    centralWidget()->setEnabled(canSave);
    refresh();
}

void MainWindow::buildLayout()
{
    QWidget* central = new QWidget(this);
    QVBoxLayout* mainBox = new QVBoxLayout(central);

    QLabel* ordersTitle = new QLabel("Orders", central);
    ordersTable = new QTableWidget(central);
    ordersTable->setColumnCount(4);
    ordersTable->setHorizontalHeaderLabels({"id", "address", "weight (kg)", "status"});
    ordersTable->horizontalHeader()->setStretchLastSection(true);
    ordersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ordersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QLabel* couriersTitle = new QLabel("Couriers", central);
    couriersTable = new QTableWidget(central);
    couriersTable->setColumnCount(4);
    couriersTable->setHorizontalHeaderLabels({"id", "name", "status", "order"});
    couriersTable->horizontalHeader()->setStretchLastSection(true);
    couriersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    couriersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QHBoxLayout* buttons = new QHBoxLayout();
    QPushButton* addOrderButton = new QPushButton("New order", central);
    QPushButton* addCourierButton = new QPushButton("New courier", central);
    QPushButton* distributeButton = new QPushButton("Distribute", central);
    QPushButton* startButton = new QPushButton("Start delivery", central);
    QPushButton* deliveredButton = new QPushButton("Delivered", central);
    QPushButton* strategyButton = new QPushButton("Switch strategy", central);
    QPushButton* saveButton = new QPushButton("Save", central);

    buttons->addWidget(addOrderButton);
    buttons->addWidget(addCourierButton);
    buttons->addWidget(distributeButton);
    buttons->addWidget(startButton);
    buttons->addWidget(deliveredButton);
    buttons->addWidget(strategyButton);
    buttons->addWidget(saveButton);

    mainBox->addWidget(ordersTitle);
    mainBox->addWidget(ordersTable);
    mainBox->addWidget(couriersTitle);
    mainBox->addWidget(couriersTable);
    mainBox->addLayout(buttons);

    setCentralWidget(central);

    connect(addOrderButton, &QPushButton::clicked, this, &MainWindow::newOrder);
    connect(addCourierButton, &QPushButton::clicked, this, &MainWindow::hireCourier);
    connect(distributeButton, &QPushButton::clicked, this, &MainWindow::distribute);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startDelivery);
    connect(deliveredButton, &QPushButton::clicked, this, &MainWindow::markDelivered);
    connect(strategyButton, &QPushButton::clicked, this, &MainWindow::switchStrategy);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveData);
}

void MainWindow::refresh()
{
    ordersTable->setRowCount((int)service.orderCount());
    for (size_t i = 0; i < service.orderCount(); i++)
    {
        const Order& order = service.getOrder(i);
        ordersTable->setItem((int)i, 0, new QTableWidgetItem(QString::number(order.getId())));
        ordersTable->setItem((int)i, 1, new QTableWidgetItem(QString::fromStdString(order.getAddress())));
        ordersTable->setItem((int)i, 2, new QTableWidgetItem(QString::number(order.getWeightKg())));
        ordersTable->setItem((int)i, 3, new QTableWidgetItem(
            QString::fromStdString(statusToString(order.getStatus()))));
    }

    couriersTable->setRowCount((int)service.courierCount());
    for (size_t i = 0; i < service.courierCount(); i++)
    {
        const Courier& courier = service.getCourier(i);
        couriersTable->setItem((int)i, 0, new QTableWidgetItem(QString::number(courier.getId())));
        couriersTable->setItem((int)i, 1, new QTableWidgetItem(QString::fromStdString(courier.getName())));
        couriersTable->setItem((int)i, 2, new QTableWidgetItem(courier.isBusy() ? "busy" : "free"));
        couriersTable->setItem((int)i, 3, new QTableWidgetItem(
            courier.isBusy() ? QString::number(courier.getCurrentOrderId()) : "-"));
    }

    setWindowTitle(QString("Delivery Order Management System - strategy: %1")
                       .arg(useFirstFree ? "first free courier" : "heaviest first"));
}

int MainWindow::selectedOrderId()
{
    int row = ordersTable->currentRow();
    if (row < 0 || row >= ordersTable->rowCount())
    {
        QMessageBox::information(this, "No selection", "Select an order in the table first");
        return -1;
    }
    return ordersTable->item(row, 0)->text().toInt();
}

void MainWindow::newOrder()
{
    bool ok = false;
    QString address = QInputDialog::getText(this, "New order", "Address:",
                                            QLineEdit::Normal, "", &ok);
    if (!ok || address.trimmed().isEmpty())
    {
        return;
    }
    double weight = QInputDialog::getDouble(this, "New order", "Weight (kg):",
                                            1.0, 0.0, Order::maxWeight, 2, &ok);
    if (!ok)
    {
        return;
    }
    try {
        service.addOrder(address.toStdString(), weight);
    } catch (const DeliveryError& error) {
        QMessageBox::warning(this, "Input", error.what());
        return;
    }
    refresh();
}

void MainWindow::hireCourier()
{
    bool ok = false;
    QString name = QInputDialog::getText(this, "New courier", "Name:",
                                         QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty())
    {
        return;
    }
    try {
        service.addCourier(name.toStdString());
    } catch (const DeliveryError& error) {
        QMessageBox::warning(this, "Input", error.what());
        return;
    }
    refresh();
}

void MainWindow::distribute()
{
    int count = service.distributeOrders();
    if (count == 0)
    {
        QMessageBox::information(this, "Distribute",
                                 "Nothing to distribute or no free couriers");
    }
    refresh();
}

void MainWindow::startDelivery()
{
    int id = selectedOrderId();
    if (id == -1)
    {
        return;
    }
    if (!service.startDelivery(id))
    {
        QMessageBox::warning(this, "Start delivery",
                             QString("Order #%1 cannot start delivery").arg(id));
    }
    refresh();
}

void MainWindow::markDelivered()
{
    int id = selectedOrderId();
    if (id == -1)
    {
        return;
    }
    if (!service.markDelivered(id))
    {
        QMessageBox::warning(this, "Delivered",
                             QString("Order #%1 is not on the way").arg(id));
    }
    refresh();
}

void MainWindow::switchStrategy()
{
    useFirstFree = !useFirstFree;
    if (useFirstFree) service.setDistributor(FirstFreeCreator{});
    else service.setDistributor(HeavyFirstCreator{});
    refresh();
}

bool MainWindow::saveData()
{
    if (!canSave) return false;
    if (service.saveToFile("data.txt")) return true;
    QMessageBox::warning(this, "Save", "Cannot save data.txt. Check folder permissions.");
    return false;
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (!canSave || saveData()) event->accept();
    else if (QMessageBox::question(this, "Exit", "Discard unsaved changes?",
                                  QMessageBox::Yes | QMessageBox::No, QMessageBox::No)
             == QMessageBox::Yes) event->accept();
    else event->ignore();
}

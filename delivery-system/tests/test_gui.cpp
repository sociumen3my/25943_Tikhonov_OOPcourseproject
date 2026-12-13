#include "main_window.h"
#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <gtest/gtest.h>
#include <fstream>

namespace {
void click(MainWindow& w, const QString& text) {
    for (auto* b : w.findChildren<QPushButton*>()) {
        if (b->text() == text) {
            b->click();
            QApplication::processEvents();
            return;
        }
    }
    FAIL() << "Missing button " << text.toStdString();
}

void acceptText(QString text) {
    QTimer::singleShot(0, [text]() {
        auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        ASSERT_NE(dialog, nullptr);
        dialog->setTextValue(text);
        dialog->accept();
    });
}

void addOrder(MainWindow& w, QString address, double weight) {
    QTimer::singleShot(0, [address, weight]() {
        auto* dialog = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        ASSERT_NE(dialog, nullptr);
        dialog->setTextValue(address);
        dialog->accept();
        QTimer::singleShot(0, [weight]() {
            auto* mass = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
            ASSERT_NE(mass, nullptr);
            mass->setDoubleValue(weight);
            mass->accept();
        });
    });
    click(w, "New order");
}

void dismissWarning() {
    QTimer::singleShot(0, []() {
        auto* box = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        ASSERT_NE(box, nullptr);
        box->accept();
    });
}

TEST(Window, TwoOrdersSaveRestartAndRelease) {
    QFile::remove("data.txt");
    {
        MainWindow w;
        w.resize(900, 315);
        w.show();
        addOrder(w, "A", 1.0);
        addOrder(w, "B", 10.0);
        acceptText("Ivan");
        click(w, "New courier");
        auto tables = w.findChildren<QTableWidget*>();
        ASSERT_EQ(tables.size(), 2);
        ASSERT_EQ(tables[0]->rowCount(), 2);
        ASSERT_EQ(tables[1]->rowCount(), 1);
        click(w, "Switch strategy");
        click(w, "Distribute");
        tables[0]->selectRow(1);
        EXPECT_EQ(tables[0]->item(1, 3)->text(), "Assigned");
        dismissWarning();
        click(w, "Delivered");
        EXPECT_EQ(tables[0]->item(1, 3)->text(), "Assigned");
        click(w, "Start delivery");
        EXPECT_EQ(tables[0]->item(1, 3)->text(), "InTransit");
        EXPECT_EQ(tables[1]->item(0, 3)->text(), "2");
        click(w, "Save");
        EXPECT_TRUE(QFileInfo::exists("data.txt"));
        w.close();
    }
    MainWindow reopened;
    reopened.show();
    auto tables = reopened.findChildren<QTableWidget*>();
    ASSERT_EQ(tables[0]->rowCount(), 2);
    EXPECT_EQ(tables[0]->item(1, 3)->text(), "InTransit");
    tables[0]->selectRow(1);
    click(reopened, "Delivered");
    EXPECT_EQ(tables[1]->item(0, 2)->text(), "free");
    click(reopened, "Distribute");
    EXPECT_EQ(tables[1]->item(0, 3)->text(), "1");
    reopened.close();
}

TEST(Window, BadInputIsNotOverwrittenOnClose) {
    std::ofstream("data.txt") << "bad";
    dismissWarning();
    MainWindow w;
    EXPECT_FALSE(w.centralWidget()->isEnabled());
    w.show();
    w.close();
    std::string text;
    std::ifstream("data.txt") >> text;
    EXPECT_EQ(text, "bad");
}
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    QTemporaryDir tmp;
    const auto cwd = QDir::currentPath();
    if (!tmp.isValid() || !QDir::setCurrent(tmp.path())) return 1;
    const int result = RUN_ALL_TESTS();
    QDir::setCurrent(cwd);
    return result;
}

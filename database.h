#pragma once
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QDebug>
#include <QList>
#include "models.h"

class Database {
public:
    static Database& instanse();
    bool connect();
    void createTables();

    //Auth
    bool validateUser(const QString &username, const QString &password, User &outUser);

    //Menu
    QList<MenuItem> getMenuItems(int categoryId = -1);
    QStringList getCategories();

    //Orders
    int createOrder(OrderType type, int tableId, const QString &customerName,
                    const QString &address, int userId);
    bool addOrderItem(int orderId, const OrderItem &item);
    bool updateOrderStatus(int orderId, OrderStatus status);

    //Billing
    bool createBill(int orderId, double subtotal, double taxPct,
                    double discount, const QString &paymentMetthod);

private:
    Database() = default;
    QSqlDatabase m_db;
    void seedSampleData();
};

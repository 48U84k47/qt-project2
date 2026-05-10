#pragma once
#include <QString>

struct User {
    int id = 0;
    QString username;
    QString role; //admin, cashier, waiter
};

struct MenuItem {
    int id = 0;
    int categoryId = 0;
    QString name;
    QString description;
    double price = 0.0;
    bool isAvailable = true;
};

struct OrderItem {
    int menuItemId = 0;
    QString name;
    double unitPrice = 0.0;
    int quantity = 1;
    double subtotal() const { return unitPrice * quantity; }
};

enum class OrderType { DineIn, Takeaway, Delivery };
enum class OrderStatus { Pending, Preparing, Ready, Delivered, Cancelled };

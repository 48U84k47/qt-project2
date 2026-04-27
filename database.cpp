#include "database.h"

Database& Database::instance() {
    static Database db;
    return db;
}

bool Database::connect() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("restaurant.db");
    if (!m_db.open()) {
        qDebug() << "DB Error:" << m_db.lastError().text();
        return false;
    }
    createTables();
    seedSampleData();
    return true;
}

void Database::createTables() {
    QSqlQuery q;

    q.exec("CREATE TABLE IF NOT EXISTS users ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "username TEXT NOT NULL UNIQUE,"
           "password TEXT NOT NULL,"
           "role TEXT NOT NULL)");

    q.exec("CREATE TABLE IF NOT EXISTS categories ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "name TEXT NOT NULL UNIQUE)");

    q.exec("CREATE TABLE IF NOT EXISTS menu_items ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "category_id INTEGER,"
           "name TEXT NOT NULL,"
           "description TEXT,"
           "price REAL NOT NULL,"
           "is_available INTEGER DEFAULT 1)");

    q.exec("CREATE TABLE IF NOT EXISTS restaurant_tables ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "number INTEGER NOT NULL UNIQUE,"
           "capacity INTEGER DEFAULT 4,"
           "status TEXT DEFAULT 'free')");

    q.exec("CREATE TABLE IF NOT EXISTS orders ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "order_type TEXT NOT NULL,"
           "table_id INTEGER,"
           "customer_name TEXT,"
           "address TEXT,"
           "status TEXT DEFAULT 'pending',"
           "created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
           "user_id INTEGER)");

    q.exec("CREATE TABLE IF NOT EXISTS order_items ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "order_id INTEGER,"
           "menu_item_id INTEGER,"
           "quantity INTEGER DEFAULT 1,"
           "unit_price REAL NOT NULL)");

    q.exec("CREATE TABLE IF NOT EXISTS billing ("
           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "order_id INTEGER UNIQUE,"
           "subtotal REAL,"
           "tax_percent REAL DEFAULT 0,"
           "discount REAL DEFAULT 0,"
           "total REAL,"
           "payment_method TEXT,"
           "paid_at DATETIME DEFAULT CURRENT_TIMESTAMP)");
}

void Database::seedSampleData() {
    QSqlQuery check("SELECT COUNT(*) FROM users");
    check.next();
    if (check.value(0).toInt() > 0) return;

    QSqlQuery q;
    // Users
    q.exec("INSERT INTO users (username, password, role) VALUES ('admin','admin123','admin')");
    q.exec("INSERT INTO users (username, password, role) VALUES ('cashier1','cash123','cashier')");
    q.exec("INSERT INTO users (username, password, role) VALUES ('waiter1','wait123','waiter')");

    // Categories
    q.exec("INSERT INTO categories (name) VALUES ('Burgers')");
    q.exec("INSERT INTO categories (name) VALUES ('Pizza')");
    q.exec("INSERT INTO categories (name) VALUES ('Drinks')");
    q.exec("INSERT INTO categories (name) VALUES ('Desserts')");
    q.exec("INSERT INTO categories (name) VALUES ('Sides')");

    // Menu items
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (1,'Classic Burger','Beef, lettuce, tomato',650)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (1,'Cheese Burger','Double cheese & beef',750)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (2,'Margherita Pizza','Tomato, mozzarella',950)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (2,'BBQ Chicken Pizza','Grilled chicken, BBQ',1100)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (3,'Fresh Juice','Orange or mango',250)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (3,'Soft Drink','Pepsi, 7Up, Dew',150)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (4,'Chocolate Cake','Slice with cream',400)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (5,'Fries','Crispy salted fries',300)");
    q.exec("INSERT INTO menu_items (category_id,name,description,price) VALUES (5,'Coleslaw','Creamy coleslaw',200)");

    // Tables
    for (int i = 1; i <= 10; i++) {
        q.exec(QString("INSERT INTO restaurant_tables (number, capacity) VALUES (%1, 4)").arg(i));
    }
}

bool Database::validateUser(const QString &username, const QString &password, User &outUser) {
    QSqlQuery q;
    q.prepare("SELECT id, username, role FROM users WHERE username=? AND password=?");
    q.addBindValue(username);
    q.addBindValue(password);
    if (q.exec() && q.next()) {
        outUser.id       = q.value(0).toInt();
        outUser.username = q.value(1).toString();
        outUser.role     = q.value(2).toString();
        return true;
    }
    return false;
}

QList<MenuItem> Database::getMenuItems(int categoryId) {
    QList<MenuItem> items;
    QSqlQuery q;
    if (categoryId == -1)
        q.exec("SELECT id, category_id, name, description, price FROM menu_items WHERE is_available=1");
    else {
        q.prepare("SELECT id, category_id, name, description, price FROM menu_items WHERE is_available=1 AND category_id=?");
        q.addBindValue(categoryId);
        q.exec();
    }
    while (q.next()) {
        MenuItem m;
        m.id          = q.value(0).toInt();
        m.categoryId  = q.value(1).toInt();
        m.name        = q.value(2).toString();
        m.description = q.value(3).toString();
        m.price       = q.value(4).toDouble();
        items.append(m);
    }
    return items;
}

QStringList Database::getCategories() {
    QStringList cats;
    QSqlQuery q("SELECT name FROM categories ORDER BY id");
    while (q.next()) cats << q.value(0).toString();
    return cats;
}

int Database::createOrder(OrderType type, int tableId, const QString &customerName,
                          const QString &address, int userId) {
    QString typeStr;
    switch (type) {
    case OrderType::DineIn:   typeStr = "dine_in";   break;
    case OrderType::Takeaway: typeStr = "takeaway";  break;
    case OrderType::Delivery: typeStr = "delivery";  break;
    }
    QSqlQuery q;
    q.prepare("INSERT INTO orders (order_type, table_id, customer_name, address, user_id) "
              "VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(typeStr);
    q.addBindValue(tableId > 0 ? tableId : QVariant());
    q.addBindValue(customerName);
    q.addBindValue(address);
    q.addBindValue(userId);
    if (q.exec()) return q.lastInsertId().toInt();
    return -1;
}

bool Database::addOrderItem(int orderId, const OrderItem &item) {
    QSqlQuery q;
    q.prepare("INSERT INTO order_items (order_id, menu_item_id, quantity, unit_price) VALUES (?,?,?,?)");
    q.addBindValue(orderId);
    q.addBindValue(item.menuItemId);
    q.addBindValue(item.quantity);
    q.addBindValue(item.unitPrice);
    return q.exec();
}

bool Database::updateOrderStatus(int orderId, OrderStatus status) {
    QString s;
    switch (status) {
    case OrderStatus::Pending:   s = "pending";   break;
    case OrderStatus::Preparing: s = "preparing"; break;
    case OrderStatus::Ready:     s = "ready";     break;
    case OrderStatus::Delivered: s = "delivered"; break;
    case OrderStatus::Cancelled: s = "cancelled"; break;
    }
    QSqlQuery q;
    q.prepare("UPDATE orders SET status=? WHERE id=?");
    q.addBindValue(s);
    q.addBindValue(orderId);
    return q.exec();
}

bool Database::createBill(int orderId, double subtotal, double taxPct,
                          double discount, const QString &paymentMethod) {
    double total = subtotal + (subtotal * taxPct / 100.0) - discount;
    QSqlQuery q;
    q.prepare("INSERT INTO billing (order_id, subtotal, tax_percent, discount, total, payment_method) "
              "VALUES (?,?,?,?,?,?)");
    q.addBindValue(orderId);
    q.addBindValue(subtotal);
    q.addBindValue(taxPct);
    q.addBindValue(discount);
    q.addBindValue(total);
    q.addBindValue(paymentMethod);
    return q.exec();
}

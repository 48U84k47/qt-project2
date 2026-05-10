#include "poswidget.h"
#include "menuitemcard.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QInputDialog>

POSWidget::POSWidget(const User &user, QWidget *parent)
    : QWidget(parent), m_user(user)
{
    setObjectName("POSWidget");
    setStyleSheet(R"(
        #POSWidget { background: #F8FAFC; }
        #topBar {
            background: white;
            border-bottom: 1px solid #E5E7EB;
            padding: 10px 16px;
        }
        #pageTitle {
            font-size: 16px;
            font-weight: bold;
            color: #1A1A2E;
        }
        QPushButton.orderTypeBtn {
            border: 1px solid #D1D5DB;
            border-radius: 6px;
            padding: 5px 14px;
            font-size: 12px;
            color: #6B7280;
            background: white;
        }
        QPushButton.orderTypeBtn:hover { background: #F3F4F6; }
        QPushButton.orderTypeBtn:checked {
            background: #0F6E56;
            color: white;
            border-color: #0F6E56;
            font-weight: bold;
        }
        QPushButton.catBtn {
            border: 1px solid #E5E7EB;
            border-radius: 16px;
            padding: 4px 14px;
            font-size: 12px;
            color: #6B7280;
            background: white;
        }
        QPushButton.catBtn:hover { background: #F3F4F6; }
        QPushButton.catBtn:checked {
            background: #0F6E56;
            color: white;
            border-color: #0F6E56;
        }
    )");
    setupUI();
}

void POSWidget::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Top bar
    QFrame *topBar = new QFrame;
    topBar->setObjectName("topBar");
    QHBoxLayout *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(16, 10, 16, 10);

    QLabel *title = new QLabel("POS — New Order");
    title->setObjectName("pageTitle");

    // Order type toggle buttons
    QButtonGroup *typeGroup = new QButtonGroup(this);
    typeGroup->setExclusive(true);

    auto makeTypeBtn = [&](const QString &label, OrderType type) {
        QPushButton *btn = new QPushButton(label);
        btn->setProperty("class", "orderTypeBtn");
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        typeGroup->addButton(btn);
        connect(btn, &QPushButton::toggled, this, [this, type](bool checked) {
            if (checked) m_orderType = type;
        });
        return btn;
    };

    QPushButton *dineBtn     = makeTypeBtn("Dine-in",   OrderType::DineIn);
    QPushButton *takeBtn     = makeTypeBtn("Takeaway",  OrderType::Takeaway);
    QPushButton *deliveryBtn = makeTypeBtn("Delivery",  OrderType::Delivery);
    dineBtn->setChecked(true);

    topLayout->addWidget(title);
    topLayout->addStretch();
    topLayout->addWidget(dineBtn);
    topLayout->addWidget(takeBtn);
    topLayout->addWidget(deliveryBtn);

    // Content row
    QHBoxLayout *contentRow = new QHBoxLayout;
    contentRow->setSpacing(0);
    contentRow->setContentsMargins(0, 0, 0, 0);

    // Left: menu area
    QWidget *menuArea = new QWidget;
    QVBoxLayout *menuLayout = new QVBoxLayout(menuArea);
    menuLayout->setContentsMargins(14, 12, 14, 12);
    menuLayout->setSpacing(10);

    // Category bar
    QHBoxLayout *catLayout = new QHBoxLayout;
    catLayout->setSpacing(6);
    m_catGroup = new QButtonGroup(this);
    m_catGroup->setExclusive(true);
    buildCategoryBar(catLayout);
    catLayout->addStretch();

    // Items scroll area
    m_scrollArea = new QScrollArea;
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setStyleSheet("QScrollArea { border: none; background: transparent; }");

    m_itemsContainer = new QWidget;
    m_itemsContainer->setStyleSheet("background: transparent;");
    m_itemsGrid = new QGridLayout(m_itemsContainer);
    m_itemsGrid->setSpacing(10);
    m_itemsGrid->setContentsMargins(0, 0, 0, 0);
    m_scrollArea->setWidget(m_itemsContainer);

    menuLayout->addLayout(catLayout);
    menuLayout->addWidget(m_scrollArea);

    // Right: order panel
    m_orderPanel = new OrderPanel;

    contentRow->addWidget(menuArea, 1);
    contentRow->addWidget(m_orderPanel);

    mainLayout->addWidget(topBar);
    mainLayout->addLayout(contentRow, 1);

    connect(m_orderPanel, &OrderPanel::checkoutRequested, this, &POSWidget::onCheckOut);

    // Load all items initially
    loadCategory(-1);
}

void POSWidget::buildCategoryBar(QHBoxLayout *layout) {
    // All button
    QPushButton *allBtn = new QPushButton("All");
    allBtn->setProperty("class", "catBtn");
    allBtn->setCheckable(true);
    allBtn->setChecked(true);
    allBtn->setCursor(Qt::PointingHandCursor);
    m_catGroup->addButton(allBtn, -1);
    layout->addWidget(allBtn);

    // Category buttons
    QStringList cats = Database::instance().getCategories();
    for (int i = 0; i < cats.size(); i++) {
        QPushButton *btn = new QPushButton(cats[i]);
        btn->setProperty("class", "catBtn");
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        m_catGroup->addButton(btn, i + 1);
        layout->addWidget(btn);
    }

    connect(m_catGroup, &QButtonGroup::idClicked, this, &POSWidget::loadCategory);
}

void POSWidget::loadCategory(int categoryId) {
    // Clear existing cards
    QLayoutItem *child;
    while ((child = m_itemsGrid->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    QList<MenuItem> items = Database::instance().getMenuItems(categoryId);
    int col = 0, row = 0;
    const int COLS = 4;
    for (const auto &item : items) {
        MenuItemCard *card = new MenuItemCard(item, m_itemsContainer);
        connect(card, &MenuItemCard::addToOrder, m_orderPanel, &OrderPanel::addItem);
        m_itemsGrid->addWidget(card, row, col);
        col++;
        if (col >= COLS) { col = 0; row++; }
    }
    // Fill remaining columns with empty space
    if (col > 0) {
        for (int c = col; c < COLS; c++)
            m_itemsGrid->setColumnStretch(c, 1);
    }
}

void POSWidget::onCheckOut(QList<OrderItem> items, double total) {
    QString tableInfo;
    if (m_orderType == OrderType::DineIn) {
        bool ok;
        int tableNum = QInputDialog::getInt(this, "Table Number",
                                            "Enter table number:", 1, 1, 20, 1, &ok);
        if (!ok) return;
        tableInfo = QString("Table %1").arg(tableNum);
    }

    int orderId = Database::instance().createOrder(
        m_orderType, 1, tableInfo, "", m_user.id);

    if (orderId < 0) {
        QMessageBox::critical(this, "Error", "Failed to create order.");
        return;
    }

    for (const auto &item : items)
        Database::instance().addOrderItem(orderId, item);

    Database::instance().createBill(orderId,
                                    total / 1.05, 5.0, 0.0, "cash");

    QMessageBox::information(this, "Order Placed",
                             QString("Order #%1 placed!\nTotal: Rs. %2")
                                 .arg(orderId).arg(total, 0, 'f', 0));

    m_orderPanel->clearOrder();
}
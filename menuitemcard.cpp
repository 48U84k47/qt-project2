#include "menuitemcard.h"
#include <QVBoxLayout>

MenuItemCard::MenuItemCard(const MenuItem &item, QWidget *parent): QFrame(parent), m_item(item)
{
    setObjectName("MenuItemCard");
    setFixedSize(160, 180);
    setCursor(Qt::PointingHandCursor);
    setStyleSheet(R"(
        #MenuItemCard {
            background: white;
            border: 1px solid #E5E7EB;
            border-radius: 10px;
        }
        #MenuItemCard:hover {
            border-color: #0F6E56;
        }
        #itemName {
            font-size: 13px;
            font-weight: bold;
            color: #1A1A2E;
        }
        #itemDesc {
            font-size: 11px;
            color: #9CA3AF;
        }
        #itemPrice {
            font-size: 13px;
            font-weight: bold;
            color: #0F6E56;
        }
        #addBtn {
            background: #E1F5EE;
            color: #0F6E56;
            border: none;
            border-radius: 6px;
            font-size: 12px;
            font-weight: bold;
            padding: 5px;
        }
        #addBtn:hover {
            background: #0F6E56;
            color: white;
        }
        #imgBox {
            background: #F0FDF9;
            border-radius: 8px;
            font-size: 26px;
        }
    )");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(5);

    // Image placeholder with emoji based on category
    QLabel *img = new QLabel;
    img->setObjectName("imgBox");
    img->setFixedHeight(60);
    img->setAlignment(Qt::AlignCenter);
    // Pick emoji by category
    QStringList icons = {"🍔","🍕","🥤","🍰","🍟","🍗","🥗","🍜"};
    img->setText(icons.value(item.categoryId - 1, "🍽"));

    QLabel *name = new QLabel(item.name);
    name->setObjectName("itemName");
    name->setWordWrap(true);

    QLabel *desc = new QLabel(item.description);
    desc->setObjectName("itemDesc");
    desc->setWordWrap(true);

    QLabel *price = new QLabel(QString("Rs. %1").arg(item.price, 0, 'f', 0));
    price->setObjectName("itemPrice");

    QPushButton *addBtn = new QPushButton("+ Add to order");
    addBtn->setObjectName("addBtn");
    addBtn->setFixedHeight(30);
    addBtn->setCursor(Qt::PointingHandCursor);

    layout->addWidget(img);
    layout->addWidget(name);
    layout->addWidget(desc);
    layout->addWidget(price);
    layout->addWidget(addBtn);

    connect(addBtn, &QPushButton::clicked, this, [this]() {
        emit addToOrder(m_item);
    });
}

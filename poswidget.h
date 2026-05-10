#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QPushButton>
#include <QButtonGroup>
#include "orderpanel.h"
#include "models.h"

class POSWidget : public QWidget {
    Q_OBJECT
public:
    explicit POSWidget(const User &user, QWidget *parent = nullptr);

private slots:
    void loadCategory(int categoryId);
    void onCheckOut(QList<OrderItem> items, double total);

private:
    User          m_user;
    QGridLayout  *m_itemsGrid;
    QScrollArea  *m_scrollArea;
    QWidget      *m_itemsContainer;
    OrderPanel   *m_orderPanel;
    QButtonGroup *m_catGroup;
    OrderType     m_orderType = OrderType::DineIn;

    void setupUI();
    void buildCategoryBar(QHBoxLayout *layout);
};

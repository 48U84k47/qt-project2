#pragma once
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include "models.h"

class MenuItemCard : public QFrame {
    Q_OBJECT
public:
    explicit MenuItemCard(const MenuItem &item, QWidget *parent = nullptr);

signals:
    void addToOrder(const MenuItem &item);

private:
    MenuItem m_item;
};

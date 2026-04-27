#pragma once
#include <QWidget>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include "models.h"

class OrderPanel : public QWidget {
    Q_OBJECT
public:
    explicit OrderPanel(QWIdget *parent = nullptr);
    void addItem(const MenuItem &item);
    void clearOrder();
    QList<OrderItem> currentItem() const { return m_items; }
    double total() const;

signals:
    void checkoutRequested(QList<OrederItem> items, double total);

private:
    QList<OrderItem> m_items;
    QListWidget     *m_listWidget;
    QLabel          *m_subtotalLbl;
    QLabel          *m_taxLbl;
    QLabel          *m_totalLbl;
    QPushButton     *m_checkoutBtn;

    void setupUI();
    void refreshList();
    void updateToals();
};

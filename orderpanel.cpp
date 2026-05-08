#include "orderpanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>

OrderPanel::OrderPanel(QWidget *parent) : QWidget(parent) {
    setFixedWidth(230);
    setObjectName("OrderPanel");
    setStyleSheet(R"(
        #OrderPanel {
            background: white;
            border-left: 1px solid #E5E7EB;
        }
        #panelHeader {
            font-size: 14px;
            font-weight: bold;
            color: #1A1A2E;
            padding: 14px 14px 10px;
            border-bottom: 1px solid #E5E7EB;
        }
        QListWidget {
            border: none;
            background: white;
            font-size: 12px;
        }
        QListWidget::item {
            padding: 6px 0;
            border-bottom: 1px solid #F3F4F6;
            color: #374151;
        }
        #subtotalRow, #taxRow {
            font-size: 12px;
            color: #6B7280;
        }
        #totalRow {
            font-size: 14px;
            font-weight: bold;
            color: #1A1A2E;
        }
        #totalVal {
            font-size: 14px;
            font-weight: bold;
            color: #0F6E56;
        }
        #checkoutBtn {
            background: #0F6E56;
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 14px;
            font-weight: bold;
            padding: 10px;
        }
        #checkoutBtn:hover { background: #0d5f49; }
        #checkoutBtn:disabled {
            background: #D1D5DB;
            color: #9CA3AF;
        }
        #clearBtn {
            background: transparent;
            border: 1px solid #E5E7EB;
            border-radius: 6px;
            color: #9CA3AF;
            font-size: 12px;
            padding: 6px;
        }
        #clearBtn:hover {
            border-color: #DC2626;
            color: #DC2626;
        }
        #emptyLabel {
            color: #9CA3AF;
            font-size: 13px;
        }
    )");
    setupUI();
}

void OrderPanel::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QLabel *header = new QLabel("Current Order");
    header->setObjectName("panelHeader");

    m_listWidget = new QListWidget;
    m_listWidget->setSpacing(0);

    // Totals frame
    QFrame *totalsFrame = new QFrame;
    totalsFrame->setStyleSheet("background: white; border-top: 1px solid #E5E7EB;");
    QVBoxLayout *totalsLayout = new QVBoxLayout(totalsFrame);
    totalsLayout->setContentsMargins(14, 10, 14, 14);
    totalsLayout->setSpacing(6);

    auto makeRow = [](const QString &label, QLabel *&valLabel, const QString &objName) -> QHBoxLayout* {
        QHBoxLayout *row = new QHBoxLayout;
        QLabel *lbl = new QLabel(label);
        lbl->setObjectName(objName);
        valLabel = new QLabel("Rs. 0");
        valLabel->setObjectName(objName + "Val");
        row->addWidget(lbl);
        row->addStretch();
        row->addWidget(valLabel);
        return row;
    };

    totalsLayout->addLayout(makeRow("Subtotal", m_subtotalLbl, "subtotalRow"));
    totalsLayout->addLayout(makeRow("Tax (5%)",  m_taxLbl,     "taxRow"));

    QFrame *divider = new QFrame;
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color: #E5E7EB;");
    totalsLayout->addWidget(divider);

    QHBoxLayout *totalRow = new QHBoxLayout;
    QLabel *totalLbl = new QLabel("Total");
    totalLbl->setObjectName("totalRow");
    m_totalLbl = new QLabel("Rs. 0");
    m_totalLbl->setObjectName("totalVal");
    totalRow->addWidget(totalLbl);
    totalRow->addStretch();
    totalRow->addWidget(m_totalLbl);
    totalsLayout->addLayout(totalRow);

    m_checkoutBtn = new QPushButton("Proceed to billing  ➜");
    m_checkoutBtn->setObjectName("checkoutBtn");
    m_checkoutBtn->setFixedHeight(44);
    m_checkoutBtn->setCursor(Qt::PointingHandCursor);
    m_checkoutBtn->setEnabled(false);
    totalsLayout->addWidget(m_checkoutBtn);

    QPushButton *clearBtn = new QPushButton("Clear order");
    clearBtn->setObjectName("clearBtn");
    clearBtn->setCursor(Qt::PointingHandCursor);
    totalsLayout->addWidget(clearBtn);

    layout->addWidget(header);
    layout->addWidget(m_listWidget, 1);
    layout->addWidget(totalsFrame);

    connect(m_checkoutBtn, &QPushButton::clicked, this, [this]() {
        emit checkoutRequested(m_items, total());
    });
    connect(clearBtn, &QPushButton::clicked, this, &OrderPanel::clearOrder);
}

void OrderPanel::addItem(const MenuItem &item) {
    // Check if already in order → increment qty
    for (auto &oi : m_items) {
        if (oi.menuItemId == item.id) {
            oi.quantity++;
            refreshList();
            updateTotals();
            return;
        }
    }
    OrderItem oi;
    oi.menuItemId = item.id;
    oi.name       = item.name;
    oi.unitPrice  = item.price;
    oi.quantity   = 1;
    m_items.append(oi);
    refreshList();
    updateTotals();
}

void OrderPanel::clearOrder() {
    m_items.clear();
    refreshList();
    updateTotals();
}

void OrderPanel::refreshList() {
    m_listWidget->clear();
    for (const auto &oi : m_items) {
        QString text = QString("x%1  %2\n     Rs. %3")
        .arg(oi.quantity)
            .arg(oi.name)
            .arg(oi.subtotal(), 0, 'f', 0);
        m_listWidget->addItem(text);
    }
    m_checkoutBtn->setEnabled(!m_items.isEmpty());
}

void OrderPanel::updateTotals() {
    double sub = 0;
    for (const auto &oi : m_items) sub += oi.subtotal();
    double tax   = sub * 0.05;
    double grand = sub + tax;

    m_subtotalLbl->setText(QString("Rs. %1").arg(sub,   0, 'f', 0));
    m_taxLbl->setText(      QString("Rs. %1").arg(tax,   0, 'f', 0));
    m_totalLbl->setText(    QString("Rs. %1").arg(grand, 0, 'f', 0));
}

double OrderPanel::total() const {
    double sub = 0;
    for (const auto &oi : m_items) sub += oi.subtotal();
    return sub * 1.05;
}
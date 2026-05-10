#include "sidebar.h"
#include <QFrame>
#include <QStyle>
#include <QScrollArea>

Sidebar::Sidebar(const User &user, QWidget *parent) : QWidget(parent) {
    setFixedWidth(210);
    setObjectName("Sidebar");
    setStyleSheet(R"(
        #Sidebar {
            background-color: #1A1A2E;
            border-right: 1px solid #2D2D44;
        }
        #sidebarLogo {
            font-size: 18px;
            font-weight: bold;
            color: white;
            padding: 0;
        }
        #sidebarSub {
            font-size: 11px;
            color: rgba(255,255,255,0.5);
        }
        #sectionLabel {
            font-size: 10px;
            color: rgba(255,255,255,0.35);
            padding: 14px 16px 4px;
            letter-spacing: 1px;
        }
        QPushButton.navBtn {
            text-align: left;
            padding: 9px 16px;
            border: none;
            border-radius: 8px;
            color: rgba(255,255,255,0.65);
            font-size: 13px;
            background: transparent;
        }
        QPushButton.navBtn:hover {
            background: rgba(255,255,255,0.07);
            color: white;
        }
        QPushButton.navBtn[active="true"] {
            background: rgba(15, 110, 86, 0.85);
            color: white;
            font-weight: bold;
        }
        #userBox {
            background: rgba(255,255,255,0.06);
            border-radius: 8px;
            padding: 8px 10px;
        }
        #userName {
            font-size: 13px;
            font-weight: bold;
            color: white;
        }
        #userRole {
            font-size: 11px;
            color: rgba(255,255,255,0.5);
        }
        #logoutBtn {
            background: transparent;
            border: 1px solid rgba(255,255,255,0.15);
            border-radius: 6px;
            color: rgba(255,255,255,0.55);
            font-size: 12px;
            padding: 5px 10px;
        }
        #logoutBtn:hover {
            border-color: rgba(255,255,255,0.35);
            color: white;
        }
        #avatarCircle {
            background: #0F6E56;
            border-radius: 14px;
            min-width: 28px;
            max-width: 28px;
            min-height: 28px;
            max-height: 28px;
            font-size: 11px;
            font-weight: bold;
            color: white;
        }
    )");
    setupUI(user);
}

QPushButton* Sidebar::makeNavBtn(const QString &label, int index) {
    QPushButton *btn = new QPushButton(label);
    btn->setProperty("class", "navBtn");
    btn->setProperty("active", false);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setFixedHeight(38);
    connect(btn, &QPushButton::clicked, this, [this, index]() {
        setActivePage(index);
        emit pageChanged(index);
    });
    m_navBtns.append(btn);
    return btn;
}

void Sidebar::setActivePage(int index) {
    for (int i = 0; i < m_navBtns.size(); i++) {
        m_navBtns[i]->setProperty("active", i == index);
        m_navBtns[i]->style()->unpolish(m_navBtns[i]);
        m_navBtns[i]->style()->polish(m_navBtns[i]);
    }
    m_activeIndex = index;
}

void Sidebar::setupUI(const User &user) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 16, 12, 12);
    layout->setSpacing(0);

    // Logo
    QLabel *logo = new QLabel("🍽  Resto POS");
    logo->setObjectName("sidebarLogo");
    QLabel *sub  = new QLabel("Management System");
    sub->setObjectName("sidebarSub");

    QFrame *divider1 = new QFrame;
    divider1->setFrameShape(QFrame::HLine);
    divider1->setStyleSheet("color: rgba(255,255,255,0.1);");

    // Main section
    QLabel *mainSec = new QLabel("MAIN");
    mainSec->setObjectName("sectionLabel");

    // Nav buttons
    auto posBtn      = makeNavBtn("  ⊞  POS / Menu",      0);
    auto ordersBtn   = makeNavBtn("  ☰  Orders",           1);
    auto tablesBtn   = makeNavBtn("  ⊡  Tables",           2);
    auto deliveryBtn = makeNavBtn("  ➤  Delivery",         3);

    QLabel *manageSec = new QLabel("MANAGE");
    manageSec->setObjectName("sectionLabel");

    auto menuMgmtBtn = makeNavBtn("  ✦  Menu items",       4);
    auto billingBtn  = makeNavBtn("  ₨  Billing",          5);
    auto reportsBtn  = makeNavBtn("  ▲  Reports",          6);

    setActivePage(0);

    layout->addWidget(logo);
    layout->addWidget(sub);
    layout->addSpacing(14);
    layout->addWidget(divider1);
    layout->addWidget(mainSec);
    layout->addWidget(posBtn);
    layout->addWidget(ordersBtn);
    layout->addWidget(tablesBtn);
    layout->addWidget(deliveryBtn);
    layout->addWidget(manageSec);
    layout->addWidget(menuMgmtBtn);
    layout->addWidget(billingBtn);
    layout->addWidget(reportsBtn);
    layout->addStretch();

    // User info at bottom
    QFrame *divider2 = new QFrame;
    divider2->setFrameShape(QFrame::HLine);
    divider2->setStyleSheet("color: rgba(255,255,255,0.1);");
    layout->addWidget(divider2);
    layout->addSpacing(8);

    QFrame *userBox = new QFrame;
    userBox->setObjectName("userBox");
    QHBoxLayout *userLayout = new QHBoxLayout(userBox);
    userLayout->setContentsMargins(6, 4, 6, 4);

    QLabel *av = new QLabel(user.username.left(2).toUpper());
    av->setObjectName("avatarCircle");
    av->setAlignment(Qt::AlignCenter);
    av->setFixedSize(28, 28);

    QVBoxLayout *nameLayout = new QVBoxLayout;
    nameLayout->setSpacing(0);
    QLabel *uname = new QLabel(user.username);
    uname->setObjectName("userName");
    QLabel *urole = new QLabel(user.role);
    urole->setObjectName("userRole");
    nameLayout->addWidget(uname);
    nameLayout->addWidget(urole);

    QPushButton *logoutBtn = new QPushButton("↩");
    logoutBtn->setObjectName("logoutBtn");
    logoutBtn->setFixedSize(28, 28);
    logoutBtn->setToolTip("Logout");
    connect(logoutBtn, &QPushButton::clicked, this, &Sidebar::logoutRequested);

    userLayout->addWidget(av);
    userLayout->addLayout(nameLayout);
    userLayout->addStretch();
    userLayout->addWidget(logoutBtn);

    layout->addWidget(userBox);
}

#include "loginwindow.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>

LoginWindow::LoginWindow(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Resto POS — Login");
    setFixedSize(400, 480);
    setStyleSheet(styleSheet());
    setupUI();
}

void LoginWindow::setupUI() {
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // Top brand bar
    QFrame *brand = new QFrame;
    brand->setObjectName("brandBar");
    brand->setFixedHeight(120);
    QVBoxLayout *brandLayout = new QVBoxLayout(brand);
    brandLayout->setAlignment(Qt::AlignCenter);

    QLabel *logo = new QLabel("🍽");
    logo->setObjectName("logoIcon");
    logo->setAlignment(Qt::AlignCenter);

    QLabel *appName = new QLabel("Resto POS");
    appName->setObjectName("appName");
    appName->setAlignment(Qt::AlignCenter);

    QLabel *tagline = new QLabel("Restaurant Management System");
    tagline->setObjectName("tagline");
    tagline->setAlignment(Qt::AlignCenter);

    brandLayout->addWidget(logo);
    brandLayout->addWidget(appName);
    brandLayout->addWidget(tagline);

    // Form area
    QFrame *formFrame = new QFrame;
    formFrame->setObjectName("formFrame");
    QVBoxLayout *formLayout = new QVBoxLayout(formFrame);
    formLayout->setContentsMargins(40, 36, 40, 36);
    formLayout->setSpacing(16);

    QLabel *signInLbl = new QLabel("Sign in to your account");
    signInLbl->setObjectName("signInLbl");

    QLabel *userLbl = new QLabel("Username");
    userLbl->setObjectName("fieldLabel");
    m_userEdit = new QLineEdit;
    m_userEdit->setPlaceholderText("Enter username");
    m_userEdit->setObjectName("inputField");
    m_userEdit->setFixedHeight(42);

    QLabel *passLbl = new QLabel("Password");
    passLbl->setObjectName("fieldLabel");
    m_passEdit = new QLineEdit;
    m_passEdit->setPlaceholderText("Enter password");
    m_passEdit->setEchoMode(QLineEdit::Password);
    m_passEdit->setObjectName("inputField");
    m_passEdit->setFixedHeight(42);

    m_errorLabel = new QLabel;
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->hide();

    QPushButton *loginBtn = new QPushButton("Sign In");
    loginBtn->setObjectName("loginBtn");
    loginBtn->setFixedHeight(44);
    loginBtn->setCursor(Qt::PointingHandCursor);

    QLabel *hint = new QLabel("Demo: admin / admin123");
    hint->setObjectName("hintLabel");
    hint->setAlignment(Qt::AlignCenter);

    formLayout->addWidget(signInLbl);
    formLayout->addSpacing(8);
    formLayout->addWidget(userLbl);
    formLayout->addWidget(m_userEdit);
    formLayout->addWidget(passLbl);
    formLayout->addWidget(m_passEdit);
    formLayout->addWidget(m_errorLabel);
    formLayout->addSpacing(4);
    formLayout->addWidget(loginBtn);
    formLayout->addWidget(hint);

    root->addWidget(brand);
    root->addWidget(formFrame);

    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLogin);
    connect(m_passEdit, &QLineEdit::returnPressed, this, &LoginWindow::onLogin);
    connect(m_userEdit, &QLineEdit::returnPressed, this, &LoginWindow::onLogin);
}

void LoginWindow::onLogin() {
    QString user = m_userEdit->text().trimmed();
    QString pass = m_passEdit->text();

    if (user.isEmpty() || pass.isEmpty()) {
        m_errorLabel->setText("Please enter username and password.");
        m_errorLabel->show();
        return;
    }

    if (Database::instance().validateUser(user, pass, m_user)) {
        m_errorLabel->hide();
        accept();
    } else {
        m_errorLabel->setText("Invalid username or password.");
        m_errorLabel->show();
        m_passEdit->clear();
    }
}

QString LoginWindow::styleSheet() const {
    return R"(
        QDialog {
            background-color: #F4F6F9;
        }
        #brandBar {
            background-color: #0F6E56;
        }
        #logoIcon {
            font-size: 32px;
            color: white;
        }
        #appName {
            font-size: 22px;
            font-weight: bold;
            color: white;
        }
        #tagline {
            font-size: 12px;
            color: rgba(255,255,255,0.75);
        }
        #formFrame {
            background-color: white;
        }
        #signInLbl {
            font-size: 17px;
            font-weight: bold;
            color: #1A1A2E;
        }
        #fieldLabel {
            font-size: 13px;
            font-weight: 600;
            color: #444;
        }
        #inputField {
            border: 1px solid #D1D5DB;
            border-radius: 8px;
            padding: 0 12px;
            font-size: 14px;
            color: #1A1A2E;
            background: #FAFAFA;
        }
        #inputField:focus {
            border: 1.5px solid #0F6E56;
            background: white;
        }
        #loginBtn {
            background-color: #0F6E56;
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 15px;
            font-weight: bold;
        }
        #loginBtn:hover {
            background-color: #0d5f49;
        }
        #loginBtn:pressed {
            background-color: #0a4f3c;
        }
        #errorLabel {
            color: #DC2626;
            font-size: 13px;
        }
        #hintLabel {
            font-size: 12px;
            color: #9CA3AF;
        }
    )";
}

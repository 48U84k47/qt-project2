#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "models.h"

class LoginWindow : public QDialog {
    Q_OBJECT
public:
    explicit LoginWindow(QWidget *parent = nullptr);
    User loggedInUser() const { return m_user;}

private slots:
    void onLogin();

private:
    QLineEdit *m_userEdit;
    QLineEdit *m_passEdit;
    QLabel    *m_errorLabel;
    User      m_user;

    void setupUI();
    QString styleSheet() const;
};

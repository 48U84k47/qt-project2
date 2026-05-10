#include "mainwindow.h"
#include"poswidget.h"
#include"loginwindow.h"
#include<QHBoxLayout>
#include<QLabel>
#include<QLayout>
#include<QVBoxLayout>
#include<QApplication>
#include<QMessageBox>

MainWindow::MainWindow(const User &user,QWidget*parent)
    :QMainWindow(parent), m_user(user)
{
    setWindowTitle("Resto POS-" + user.username);
    setMinimumSize(1100,680);
    resize(1280,750);
    setupUI();
}

void MainWindow::setupUI(){
    QWidget *central = new QWidget;
    setCentralWidget(central);

    QHBoxLayout *Layout = new QHBoxLayout(central);
    Layout->setContentsMargins(0,0,0,0);
    Layout->setSpacing(0);

    m_sidebar= new Sidebar(m_user);
    m_stack= new QStackedWidget;

    //Pages - index must match sidebar nav order
    m_stack->addWidget(new POSWidget(m_user));
    //0:POS
    m_stack->addWidget(makePlaceholder("Orders",     "☰"));
    //1:POS
    m_stack->addWidget(makePlaceholder("Tables",     "⊡"));
    //2:POS
    m_stack->addWidget(makePlaceholder("Delivery",   "➤"));
    //3:POS
    m_stack->addWidget(makePlaceholder("Menu Items", "✦"));
    //4:POS
    m_stack->addWidget(makePlaceholder("Biling",     "Rs."));
    //5:POS
    m_stack->addWidget(makePlaceholder("Reports",    "▲"));
    //6:POS

    m_stack->setCurrentIndex(0);

    Layout->addWidget(m_sidebar);
    Layout->addWidget(m_stack,1);

    connect (m_sidebar,&Sidebar::pageChanged, this,&MainWindow::onPageChanged);

    connect(m_sidebar,&Sidebar::logoutRequested,this,&MainWindow::onLogout);

}

void MainWindow::onPageChanged(int index){
    m_stack->setCurrentIndex(index);
}
void MainWindow::onLogout(){
    auto reply=QMessageBox::question(this,"logout","Are you sure you want to logout?",
     QMessageBox::Yes|QMessageBox::No);
    if(reply!=QMessageBox::Yes)return;

    LoginWindow*Login=new LoginWindow;
    if(Login->exec()==QDialog::Accepted){
        MainWindow *w=new MainWindow(Login->loggedInUser());
        w->show();
    }
    delete Login;
    close();
}

QWidget*MainWindow::makePlaceholder(const QString &title,const QString &icon){
    QWidget *w=new QWidget;
    w->setStyleSheet("background:#F8FAFC;");
    QVBoxLayout *l=new QVBoxLayout(w);
    l->setAlignment(Qt::AlignCenter);

    QLabel*ico=new QLabel(icon);
    ico->setAlignment(Qt::AlignCenter);
    ico->setStyleSheet("font-size: 48px; color: #D1D5DB;");


    QLabel *lbl=new QLabel(title);
    lbl->setAlignment(Qt::AlignCenter);
    lbl->setStyleSheet("font-size: 22px; font-weight: bold; color: #9CA3AF;");


    QLabel *sub=new QLabel("This module is coming soon.\nWill be built in the next phase.");
    sub->setAlignment(Qt::AlignCenter);
    setStyleSheet("font-size: 13px; color: #C4C9D4;");

    l->addWidget(ico);
    l->addSpacing(8);
    l->addWidget(lbl);
    l->addWidget(sub);
    return w;
}

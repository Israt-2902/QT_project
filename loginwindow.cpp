#include "loginwindow.h"
#include "ui_loginwindow.h"

#include "mainwindow.h"
#include "userwindow.h"

#include <QMessageBox>

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    setWindowTitle("Login");
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_loginButton_clicked()
{
    QString username = ui->usernameEdit->text().trimmed();
    QString password = ui->passwordEdit->text().trimmed();

    // ---------------- ADMIN ----------------
    if(username == "admin" && password == "admin123")
    {
        MainWindow *admin = new MainWindow();

        admin->show();

        this->close();
    }

    // ---------------- USER ----------------
    else if(username == "user" && password == "user123")
    {
        UserWindow *user = new UserWindow();

        user->show();

        this->close();
    }

    // ---------------- INVALID LOGIN ----------------
    else
    {
        QMessageBox::warning(
            this,
            "Login Failed",
            "Invalid Username or Password."
            );

        ui->usernameEdit->clear();
        ui->passwordEdit->clear();

        ui->usernameEdit->setFocus();
    }
}
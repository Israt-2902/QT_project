#include <QDebug>
#include <QSqlError>

#include "userwindow.h"
#include "ui_userwindow.h"

#include "database.h"
#include "loginwindow.h"

#include <QSqlQuery>
#include <QTableWidgetItem>
#include <QHeaderView>

UserWindow::UserWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UserWindow)
{
    ui->setupUi(this);
    if(Database::connectDatabase())
    {
        qDebug() << "Database Connected";
    }
    else
    {
        qDebug() << "Database Connection Failed";
    }

    ui->studentTable->setColumnCount(3);
    ui->studentTable->setHorizontalHeaderLabels(
        {"Student ID", "Student Name", "Department"}
        );

    ui->studentTable->setAlternatingRowColors(true);
    ui->studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->studentTable->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->studentTable->verticalHeader()->setVisible(false);

    loadStudents();
}

UserWindow::~UserWindow()
{
    delete ui;
}

void UserWindow::loadStudents()
{
    ui->studentTable->setRowCount(0);

    QSqlQuery query;

    if(!query.exec("SELECT * FROM students"))
    {
        qDebug() << "SELECT ERROR:" << query.lastError().text();
        return;
    }

    int count = 0;

    while(query.next())
    {
        count++;

        int row = ui->studentTable->rowCount();
        ui->studentTable->insertRow(row);

        ui->studentTable->setItem(row, 0,
                                  new QTableWidgetItem(query.value(0).toString()));

        ui->studentTable->setItem(row, 1,
                                  new QTableWidgetItem(query.value(1).toString()));

        ui->studentTable->setItem(row, 2,
                                  new QTableWidgetItem(query.value(2).toString()));
    }

    qDebug() << "Students Loaded =" << count;
}
void UserWindow::on_searchButton_clicked()
{
    QString search = ui->searchEdit->text().trimmed();

    if(search.isEmpty())
    {
        for(int row = 0; row < ui->studentTable->rowCount(); row++)
        {
            ui->studentTable->setRowHidden(row, false);
        }
        return;
    }

    for(int row = 0; row < ui->studentTable->rowCount(); row++)
    {
        bool found = false;

        for(int col = 0; col < ui->studentTable->columnCount(); col++)
        {
            QTableWidgetItem *item = ui->studentTable->item(row, col);

            if(item && item->text().contains(search, Qt::CaseInsensitive))
            {
                found = true;
                break;
            }
        }

        ui->studentTable->setRowHidden(row, !found);
    }
}

void UserWindow::on_logoutButton_clicked()
{
    LoginWindow *login = new LoginWindow();

    login->show();

    this->close();
}

void UserWindow::on_studentTable_itemClicked(QTableWidgetItem *item)
{
    Q_UNUSED(item);
}
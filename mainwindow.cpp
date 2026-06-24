#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "database.h"
#include "loginwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QTableWidgetItem>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //table settings
    ui->studentTable->setAlternatingRowColors(true);
    ui->studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->studentTable->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->studentTable->horizontalHeader()->setStretchLastSection(true);
    ui->studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->studentTable->verticalHeader()->setVisible(false);

    //createtable kolam
    ui->studentTable->setColumnCount(3);
    ui->studentTable->setHorizontalHeaderLabels(
        {"Student ID", "Student Name", "Department"}
        );

    Database::connectDatabase();

    loadStudents();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadStudents()
{
    ui->studentTable->setRowCount(0);

    QSqlQuery query;
    query.exec("SELECT * FROM students");

    while(query.next())
    {
        int row = ui->studentTable->rowCount();

        ui->studentTable->insertRow(row);

        ui->studentTable->setItem(
            row,
            0,
            new QTableWidgetItem(query.value(0).toString())
            );

        ui->studentTable->setItem(
            row,
            1,
            new QTableWidgetItem(query.value(1).toString())
            );

        ui->studentTable->setItem(
            row,
            2,
            new QTableWidgetItem(query.value(2).toString())
            );
    }
}

void MainWindow::clearFields()
{
    ui->studentIdEdit->clear();
    ui->studentNameEdit->clear();
    ui->departmentEdit->clear();
    ui->searchEdit->clear();

    ui->studentIdEdit->setFocus();
}

void MainWindow::on_addStudentButton_clicked()
{
    QString id = ui->studentIdEdit->text().trimmed();
    QString name = ui->studentNameEdit->text().trimmed();
    QString department = ui->departmentEdit->text().trimmed();

    if(id.isEmpty() || name.isEmpty() || department.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please fill all fields."
            );
        return;
    }

    QSqlQuery query;

    query.prepare(
        "INSERT INTO students(student_id, student_name, department)"
        "VALUES(:id,:name,:department)"
        );

    query.bindValue(":id", id);
    query.bindValue(":name", name);
    query.bindValue(":department", department);

    if(query.exec())
    {
        QMessageBox::information(
            this,
            "Success",
            "Student Added Successfully."
            );

        loadStudents();
        clearFields();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Database Error",
            query.lastError().text()
            );
    }
}
void MainWindow::on_deleteStudentButton_clicked()
{
    int row = ui->studentTable->currentRow();

    if(row < 0)
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please select a student."
            );
        return;
    }

    QString id = ui->studentTable->item(row,0)->text();

    QSqlQuery query;
    query.prepare("DELETE FROM students WHERE student_id=:id");
    query.bindValue(":id", id);

    if(query.exec())
    {
        QMessageBox::information(
            this,
            "Success",
            "Student Deleted Successfully."
            );

        loadStudents();
        clearFields();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Database Error",
            query.lastError().text()
            );
    }
}

void MainWindow::on_updateStudentButton_clicked()
{
    QString id = ui->studentIdEdit->text().trimmed();
    QString name = ui->studentNameEdit->text().trimmed();
    QString department = ui->departmentEdit->text().trimmed();

    if(id.isEmpty() || name.isEmpty() || department.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please fill all fields."
            );
        return;
    }

    QSqlQuery query;

    query.prepare(
        "UPDATE students "
        "SET student_name=:name,"
        "department=:department "
        "WHERE student_id=:id"
        );

    query.bindValue(":id", id);
    query.bindValue(":name", name);
    query.bindValue(":department", department);

    if(query.exec())
    {
        QMessageBox::information(
            this,
            "Success",
            "Student Updated Successfully."
            );

        loadStudents();
        clearFields();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Database Error",
            query.lastError().text()
            );
    }
}

void MainWindow::on_searchButton_clicked()
{
    QString search = ui->searchEdit->text().trimmed();

    for(int row = 0; row < ui->studentTable->rowCount(); row++)
    {
        bool found = false;

        for(int col = 0; col < ui->studentTable->columnCount(); col++)
        {
            QTableWidgetItem *item = ui->studentTable->item(row,col);

            if(item &&
                item->text().contains(search, Qt::CaseInsensitive))
            {
                found = true;
                break;
            }
        }

        ui->studentTable->setRowHidden(row,!found);
    }
}

void MainWindow::on_clearButton_clicked()
{
    clearFields();

    for(int row = 0; row < ui->studentTable->rowCount(); row++)
    {
        ui->studentTable->setRowHidden(row,false);
    }
}

void MainWindow::on_studentTable_itemClicked(QTableWidgetItem *item)
{
    int row = item->row();

    ui->studentIdEdit->setText(
        ui->studentTable->item(row,0)->text());

    ui->studentNameEdit->setText(
        ui->studentTable->item(row,1)->text());

    ui->departmentEdit->setText(
        ui->studentTable->item(row,2)->text());
}

void MainWindow::on_logoutButton_clicked()
{
    QMessageBox::StandardButton reply;

    reply = QMessageBox::question(
        this,
        "Logout",
        "Are you sure you want to logout?",
        QMessageBox::Yes | QMessageBox::No
        );

    if(reply == QMessageBox::Yes)
    {
        LoginWindow *login = new LoginWindow();

        login->show();

        this->close();
    }
}


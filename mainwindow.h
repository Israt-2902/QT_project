#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTableWidgetItem;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addStudentButton_clicked();
    void on_deleteStudentButton_clicked();
    void on_updateStudentButton_clicked();
    void on_searchButton_clicked();
    void on_clearButton_clicked();
    void on_studentTable_itemClicked(QTableWidgetItem *item);
    void on_logoutButton_clicked();
   // void on_logoutButton_clicked();

private:
    Ui::MainWindow *ui;

    void loadStudents();
    void clearFields();
};

#endif // MAINWINDOW_H
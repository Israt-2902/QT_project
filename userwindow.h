#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QWidget>
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class UserWindow;
}
QT_END_NAMESPACE

class QTableWidgetItem;

class UserWindow : public QWidget
{
    Q_OBJECT

public:
    explicit UserWindow(QWidget *parent = nullptr);
    ~UserWindow();

private slots:
    void on_searchButton_clicked();
    void on_logoutButton_clicked();
    void on_studentTable_itemClicked(QTableWidgetItem *item);

private:
    Ui::UserWindow *ui;

    void loadStudents();
};

#endif // USERWINDOW_H

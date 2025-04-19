#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlQuery>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();
    void testSql();

private slots:
    void on_pushButton_clicked();

private:
    Ui::Widget *ui;
    QSqlDatabase *db;
    QSqlQuery *query;
};

#endif // WIDGET_H

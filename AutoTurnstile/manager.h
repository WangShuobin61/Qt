// manager.h
#ifndef MANAGER_H
#define MANAGER_H

#include "basewindow.h"
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QList>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class Manager : public BaseWindow
{
    Q_OBJECT

public:
    explicit Manager(QWidget *parent = nullptr);
    ~Manager() = default;

private slots:
    void onBackButtonClicked();

private:
    void setupUI();
    bool eventFilter(QObject *obj, QEvent *event) override;

    QLabel *titleLabel;
    QPushButton *backButton;
    QList<QLabel*> menuItems;
};

#endif // MANAGER_H

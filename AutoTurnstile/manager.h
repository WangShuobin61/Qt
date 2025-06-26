#ifndef MANAGER_H
#define MANAGER_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QTableWidget>

class Manager : public QWidget
{
    Q_OBJECT

public:
    explicit Manager(QWidget *parent = nullptr);
    ~Manager();

private slots:
    void onAddButtonClicked();
    void onDeleteButtonClicked();
    void onModifyButtonClicked();

private:
    QLabel *titleLabel;
    QTableWidget *userTable;
    QPushButton *addButton;
    QPushButton *deleteButton;
    QPushButton *modifyButton;
    QVBoxLayout *mainLayout;
    QHBoxLayout *buttonLayout;
    Manager *managerPage;
};

#endif // MANAGER_H

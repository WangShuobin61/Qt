#ifndef INDEX_H
#define INDEX_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include "manager.h"


class Index : public QWidget
{
    Q_OBJECT

public:
    explicit Index(QWidget *parent = nullptr);
    ~Index();

private slots:
    // void onMapButtonClicked();
    // void onDeviceButtonClicked();
    void onManagerButtonClicked();
    void onExitButtonClicked();

private:
    QLabel *titleLabel;
    QPushButton *mapButton;
    QPushButton *deviceButton;
    QPushButton *managerButton;
    QVBoxLayout *mainLayout;
    Manager *managerPage;
    // Widget *widgetPage;
};

#endif // INDEX_H

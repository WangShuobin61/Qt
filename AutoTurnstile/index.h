#ifndef INDEX_H
#define INDEX_H

#include "basewindow.h"
#include <QPushButton>
#include <QLabel>
#include <QGridLayout>
#include <QFrame>

class Index : public BaseWindow
{
    Q_OBJECT

public:
    explicit Index(QWidget *parent = nullptr);
    ~Index() = default;

private slots:
    void onManagerButtonClicked();
    void onExitButtonClicked();
    void onSelectAllClicked();
    void onInvertSelectionClicked();
    void onDeselectAllClicked();
    void onOpenRampClicked();
    void onCloseRampClicked();
    void onOpenAllClicked();

private:
    void setupUI();

    QLabel *titleLabel;
    QPushButton *managerButton;
    QPushButton *exitButton;
};

#endif // INDEX_H

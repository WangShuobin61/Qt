#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();

private slots:
    void on_okBtn_clicked();
    void replyFinishedSlot();

private:
    Ui::Widget *ui;
    QNetworkReply *reply;
    QNetworkRequest *request;
    QNetworkAccessManager *manager;
};

#endif // WIDGET_H

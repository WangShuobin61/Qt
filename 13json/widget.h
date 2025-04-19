#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

namespace Ui {
class Widget;
}

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = 0);
    ~Widget();
    // 生成json
    void creatJson();

private:
    Ui::Widget *ui;
};

#endif // WIDGET_H

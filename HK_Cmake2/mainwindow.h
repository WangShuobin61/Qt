#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QCoreApplication>
#include <QProcess>
#include <QApplication>
#include <QDebug>
#include <QMainWindow>
#include "QPushButton"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btn_start_clicked();

    void on_btn_stop_clicked();

    void on_btn_close_clicked();

    void on_btn_max_clicked();

    void on_btn_min_clicked();

    void on_btn_normal_clicked();

private:
    Ui::MainWindow *ui;

};
#endif // MAINWINDOW_H

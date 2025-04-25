/********************************************************************************
** Form generated from reading UI file 'selectwin.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SELECTWIN_H
#define UI_SELECTWIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SelectWin
{
public:
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_4;
    QVBoxLayout *verticalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QRadioButton *empRb;
    QRadioButton *attRb;
    QPushButton *selectBt;
    QHBoxLayout *horizontalLayout_3;
    QLineEdit *filterEdit;
    QComboBox *filterBox;
    QTableView *tableView;
    QVBoxLayout *verticalLayout;
    QPushButton *transactionBt;
    QPushButton *rollBackBt;
    QPushButton *deletBt;
    QPushButton *modifyBt;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *excelPathEdit;
    QPushButton *exportBt;
    QPushButton *startExportBt;

    void setupUi(QWidget *SelectWin)
    {
        if (SelectWin->objectName().isEmpty())
            SelectWin->setObjectName("SelectWin");
        SelectWin->resize(812, 549);
        horizontalLayout_5 = new QHBoxLayout(SelectWin);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        empRb = new QRadioButton(SelectWin);
        empRb->setObjectName("empRb");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(empRb->sizePolicy().hasHeightForWidth());
        empRb->setSizePolicy(sizePolicy);
        QFont font;
        font.setPointSize(12);
        empRb->setFont(font);

        horizontalLayout->addWidget(empRb);

        attRb = new QRadioButton(SelectWin);
        attRb->setObjectName("attRb");
        sizePolicy.setHeightForWidth(attRb->sizePolicy().hasHeightForWidth());
        attRb->setSizePolicy(sizePolicy);
        attRb->setFont(font);

        horizontalLayout->addWidget(attRb);

        selectBt = new QPushButton(SelectWin);
        selectBt->setObjectName("selectBt");
        sizePolicy.setHeightForWidth(selectBt->sizePolicy().hasHeightForWidth());
        selectBt->setSizePolicy(sizePolicy);
        selectBt->setFont(font);

        horizontalLayout->addWidget(selectBt);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        filterEdit = new QLineEdit(SelectWin);
        filterEdit->setObjectName("filterEdit");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(filterEdit->sizePolicy().hasHeightForWidth());
        filterEdit->setSizePolicy(sizePolicy1);
        filterEdit->setFont(font);

        horizontalLayout_3->addWidget(filterEdit);

        filterBox = new QComboBox(SelectWin);
        filterBox->addItem(QString());
        filterBox->setObjectName("filterBox");
        sizePolicy.setHeightForWidth(filterBox->sizePolicy().hasHeightForWidth());
        filterBox->setSizePolicy(sizePolicy);
        filterBox->setFont(font);

        horizontalLayout_3->addWidget(filterBox);

        horizontalLayout_3->setStretch(0, 2);
        horizontalLayout_3->setStretch(1, 1);

        verticalLayout_2->addLayout(horizontalLayout_3);


        verticalLayout_3->addLayout(verticalLayout_2);

        tableView = new QTableView(SelectWin);
        tableView->setObjectName("tableView");

        verticalLayout_3->addWidget(tableView);

        verticalLayout_3->setStretch(0, 1);
        verticalLayout_3->setStretch(1, 6);

        horizontalLayout_4->addLayout(verticalLayout_3);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        transactionBt = new QPushButton(SelectWin);
        transactionBt->setObjectName("transactionBt");
        sizePolicy.setHeightForWidth(transactionBt->sizePolicy().hasHeightForWidth());
        transactionBt->setSizePolicy(sizePolicy);
        transactionBt->setFont(font);

        verticalLayout->addWidget(transactionBt);

        rollBackBt = new QPushButton(SelectWin);
        rollBackBt->setObjectName("rollBackBt");
        rollBackBt->setEnabled(false);
        sizePolicy.setHeightForWidth(rollBackBt->sizePolicy().hasHeightForWidth());
        rollBackBt->setSizePolicy(sizePolicy);
        rollBackBt->setFont(font);

        verticalLayout->addWidget(rollBackBt);

        deletBt = new QPushButton(SelectWin);
        deletBt->setObjectName("deletBt");
        deletBt->setEnabled(false);
        sizePolicy.setHeightForWidth(deletBt->sizePolicy().hasHeightForWidth());
        deletBt->setSizePolicy(sizePolicy);
        deletBt->setFont(font);

        verticalLayout->addWidget(deletBt);

        modifyBt = new QPushButton(SelectWin);
        modifyBt->setObjectName("modifyBt");
        modifyBt->setEnabled(false);
        sizePolicy.setHeightForWidth(modifyBt->sizePolicy().hasHeightForWidth());
        modifyBt->setSizePolicy(sizePolicy);
        modifyBt->setFont(font);

        verticalLayout->addWidget(modifyBt);


        horizontalLayout_4->addLayout(verticalLayout);


        verticalLayout_4->addLayout(horizontalLayout_4);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        excelPathEdit = new QLineEdit(SelectWin);
        excelPathEdit->setObjectName("excelPathEdit");
        sizePolicy1.setHeightForWidth(excelPathEdit->sizePolicy().hasHeightForWidth());
        excelPathEdit->setSizePolicy(sizePolicy1);

        horizontalLayout_2->addWidget(excelPathEdit);

        exportBt = new QPushButton(SelectWin);
        exportBt->setObjectName("exportBt");
        sizePolicy.setHeightForWidth(exportBt->sizePolicy().hasHeightForWidth());
        exportBt->setSizePolicy(sizePolicy);
        exportBt->setFont(font);

        horizontalLayout_2->addWidget(exportBt);

        startExportBt = new QPushButton(SelectWin);
        startExportBt->setObjectName("startExportBt");
        sizePolicy.setHeightForWidth(startExportBt->sizePolicy().hasHeightForWidth());
        startExportBt->setSizePolicy(sizePolicy);
        startExportBt->setFont(font);

        horizontalLayout_2->addWidget(startExportBt);


        verticalLayout_4->addLayout(horizontalLayout_2);

        verticalLayout_4->setStretch(0, 13);
        verticalLayout_4->setStretch(1, 1);

        horizontalLayout_5->addLayout(verticalLayout_4);


        retranslateUi(SelectWin);

        QMetaObject::connectSlotsByName(SelectWin);
    } // setupUi

    void retranslateUi(QWidget *SelectWin)
    {
        SelectWin->setWindowTitle(QCoreApplication::translate("SelectWin", "Form", nullptr));
        empRb->setText(QCoreApplication::translate("SelectWin", "\345\221\230\345\267\245", nullptr));
        attRb->setText(QCoreApplication::translate("SelectWin", "\350\200\203\345\213\244", nullptr));
        selectBt->setText(QCoreApplication::translate("SelectWin", "\346\237\245\350\257\242", nullptr));
        filterBox->setItemText(0, QCoreApplication::translate("SelectWin", "default", nullptr));

        transactionBt->setText(QCoreApplication::translate("SelectWin", "\345\274\200\345\247\213\344\272\213\345\212\241", nullptr));
        rollBackBt->setText(QCoreApplication::translate("SelectWin", "\346\222\244\351\224\200", nullptr));
        deletBt->setText(QCoreApplication::translate("SelectWin", "\345\210\240\351\231\244", nullptr));
        modifyBt->setText(QCoreApplication::translate("SelectWin", "\345\274\200\345\220\257\344\277\256\346\224\271", nullptr));
        exportBt->setText(QCoreApplication::translate("SelectWin", "\351\200\211\346\213\251\345\257\274\345\207\272\350\267\257\345\276\204", nullptr));
        startExportBt->setText(QCoreApplication::translate("SelectWin", "\345\257\274\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SelectWin: public Ui_SelectWin {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SELECTWIN_H

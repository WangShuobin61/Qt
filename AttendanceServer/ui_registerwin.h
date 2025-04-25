/********************************************************************************
** Form generated from reading UI file 'registerwin.ui'
**
** Created by: Qt User Interface Compiler version 6.9.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERWIN_H
#define UI_REGISTERWIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RegisterWin
{
public:
    QHBoxLayout *horizontalLayout_10;
    QHBoxLayout *horizontalLayout_9;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *nameEdit;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_5;
    QRadioButton *maleRb;
    QRadioButton *femaleRb;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QDateEdit *birthdayEdit;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *addressEdit;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *phoneEdit;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_6;
    QLineEdit *departmentEdit;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *registerBt;
    QPushButton *resetBt;
    QVBoxLayout *verticalLayout_2;
    QLabel *headPicLb;
    QLineEdit *picFileEdit;
    QHBoxLayout *horizontalLayout_7;
    QPushButton *addPicBt;
    QPushButton *videoSwitchBt;
    QPushButton *cameraBt;

    void setupUi(QWidget *RegisterWin)
    {
        if (RegisterWin->objectName().isEmpty())
            RegisterWin->setObjectName("RegisterWin");
        RegisterWin->resize(900, 527);
        horizontalLayout_10 = new QHBoxLayout(RegisterWin);
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(RegisterWin);
        label->setObjectName("label");
        QFont font;
        font.setPointSize(15);
        label->setFont(font);

        horizontalLayout->addWidget(label);

        nameEdit = new QLineEdit(RegisterWin);
        nameEdit->setObjectName("nameEdit");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(nameEdit->sizePolicy().hasHeightForWidth());
        nameEdit->setSizePolicy(sizePolicy);
        nameEdit->setFont(font);

        horizontalLayout->addWidget(nameEdit);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        label_5 = new QLabel(RegisterWin);
        label_5->setObjectName("label_5");
        label_5->setFont(font);

        horizontalLayout_5->addWidget(label_5);

        maleRb = new QRadioButton(RegisterWin);
        maleRb->setObjectName("maleRb");
        maleRb->setFont(font);

        horizontalLayout_5->addWidget(maleRb);

        femaleRb = new QRadioButton(RegisterWin);
        femaleRb->setObjectName("femaleRb");
        femaleRb->setFont(font);

        horizontalLayout_5->addWidget(femaleRb);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_4 = new QLabel(RegisterWin);
        label_4->setObjectName("label_4");
        label_4->setFont(font);

        horizontalLayout_4->addWidget(label_4);

        birthdayEdit = new QDateEdit(RegisterWin);
        birthdayEdit->setObjectName("birthdayEdit");
        sizePolicy.setHeightForWidth(birthdayEdit->sizePolicy().hasHeightForWidth());
        birthdayEdit->setSizePolicy(sizePolicy);
        birthdayEdit->setFont(font);

        horizontalLayout_4->addWidget(birthdayEdit);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_2 = new QLabel(RegisterWin);
        label_2->setObjectName("label_2");
        label_2->setFont(font);

        horizontalLayout_2->addWidget(label_2);

        addressEdit = new QLineEdit(RegisterWin);
        addressEdit->setObjectName("addressEdit");
        sizePolicy.setHeightForWidth(addressEdit->sizePolicy().hasHeightForWidth());
        addressEdit->setSizePolicy(sizePolicy);
        addressEdit->setFont(font);

        horizontalLayout_2->addWidget(addressEdit);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_3 = new QLabel(RegisterWin);
        label_3->setObjectName("label_3");
        label_3->setFont(font);

        horizontalLayout_3->addWidget(label_3);

        phoneEdit = new QLineEdit(RegisterWin);
        phoneEdit->setObjectName("phoneEdit");
        sizePolicy.setHeightForWidth(phoneEdit->sizePolicy().hasHeightForWidth());
        phoneEdit->setSizePolicy(sizePolicy);
        phoneEdit->setFont(font);

        horizontalLayout_3->addWidget(phoneEdit);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        label_6 = new QLabel(RegisterWin);
        label_6->setObjectName("label_6");
        label_6->setFont(font);

        horizontalLayout_8->addWidget(label_6);

        departmentEdit = new QLineEdit(RegisterWin);
        departmentEdit->setObjectName("departmentEdit");
        sizePolicy.setHeightForWidth(departmentEdit->sizePolicy().hasHeightForWidth());
        departmentEdit->setSizePolicy(sizePolicy);
        departmentEdit->setFont(font);

        horizontalLayout_8->addWidget(departmentEdit);


        verticalLayout->addLayout(horizontalLayout_8);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        registerBt = new QPushButton(RegisterWin);
        registerBt->setObjectName("registerBt");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(registerBt->sizePolicy().hasHeightForWidth());
        registerBt->setSizePolicy(sizePolicy1);
        registerBt->setFont(font);

        horizontalLayout_6->addWidget(registerBt);

        resetBt = new QPushButton(RegisterWin);
        resetBt->setObjectName("resetBt");
        sizePolicy1.setHeightForWidth(resetBt->sizePolicy().hasHeightForWidth());
        resetBt->setSizePolicy(sizePolicy1);
        resetBt->setFont(font);

        horizontalLayout_6->addWidget(resetBt);


        verticalLayout->addLayout(horizontalLayout_6);


        horizontalLayout_9->addLayout(verticalLayout);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        headPicLb = new QLabel(RegisterWin);
        headPicLb->setObjectName("headPicLb");
        headPicLb->setStyleSheet(QString::fromUtf8("background-color: rgb(51, 153, 204);"));

        verticalLayout_2->addWidget(headPicLb);

        picFileEdit = new QLineEdit(RegisterWin);
        picFileEdit->setObjectName("picFileEdit");

        verticalLayout_2->addWidget(picFileEdit);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        addPicBt = new QPushButton(RegisterWin);
        addPicBt->setObjectName("addPicBt");
        sizePolicy1.setHeightForWidth(addPicBt->sizePolicy().hasHeightForWidth());
        addPicBt->setSizePolicy(sizePolicy1);
        addPicBt->setFont(font);

        horizontalLayout_7->addWidget(addPicBt);

        videoSwitchBt = new QPushButton(RegisterWin);
        videoSwitchBt->setObjectName("videoSwitchBt");
        sizePolicy1.setHeightForWidth(videoSwitchBt->sizePolicy().hasHeightForWidth());
        videoSwitchBt->setSizePolicy(sizePolicy1);
        videoSwitchBt->setFont(font);

        horizontalLayout_7->addWidget(videoSwitchBt);

        cameraBt = new QPushButton(RegisterWin);
        cameraBt->setObjectName("cameraBt");
        sizePolicy1.setHeightForWidth(cameraBt->sizePolicy().hasHeightForWidth());
        cameraBt->setSizePolicy(sizePolicy1);
        cameraBt->setFont(font);

        horizontalLayout_7->addWidget(cameraBt);


        verticalLayout_2->addLayout(horizontalLayout_7);

        verticalLayout_2->setStretch(0, 3);
        verticalLayout_2->setStretch(1, 1);
        verticalLayout_2->setStretch(2, 1);

        horizontalLayout_9->addLayout(verticalLayout_2);


        horizontalLayout_10->addLayout(horizontalLayout_9);


        retranslateUi(RegisterWin);

        QMetaObject::connectSlotsByName(RegisterWin);
    } // setupUi

    void retranslateUi(QWidget *RegisterWin)
    {
        RegisterWin->setWindowTitle(QCoreApplication::translate("RegisterWin", "Form", nullptr));
        label->setText(QCoreApplication::translate("RegisterWin", "\345\247\223\345\220\215\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("RegisterWin", "\346\200\247\345\210\253\357\274\232", nullptr));
        maleRb->setText(QCoreApplication::translate("RegisterWin", "\347\224\267", nullptr));
        femaleRb->setText(QCoreApplication::translate("RegisterWin", "\345\245\263", nullptr));
        label_4->setText(QCoreApplication::translate("RegisterWin", "\347\224\237\346\227\245\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("RegisterWin", "\345\234\260\345\235\200\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("RegisterWin", "\347\224\265\350\257\235\357\274\232", nullptr));
        label_6->setText(QCoreApplication::translate("RegisterWin", "\351\203\250\351\227\250\357\274\232", nullptr));
        registerBt->setText(QCoreApplication::translate("RegisterWin", "\346\263\250\345\206\214", nullptr));
        resetBt->setText(QCoreApplication::translate("RegisterWin", "\351\207\215\347\275\256", nullptr));
        headPicLb->setText(QString());
        addPicBt->setText(QCoreApplication::translate("RegisterWin", "\346\267\273\345\212\240\345\244\264\345\203\217", nullptr));
        videoSwitchBt->setText(QCoreApplication::translate("RegisterWin", "\346\211\223\345\274\200\346\221\204\345\203\217\345\244\264", nullptr));
        cameraBt->setText(QCoreApplication::translate("RegisterWin", "\346\213\215\347\205\247", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegisterWin: public Ui_RegisterWin {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERWIN_H

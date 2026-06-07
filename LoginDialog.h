#pragma once
#include <QDialog>
#include "ui_LoginDialog.h"

class LoginDialog : public QDialog// 继承自QDialog，表示这是一个对话框窗口，不需要再去写关闭 开启 点击等基础功能，我们只用加逻辑
{
    Q_OBJECT//宏，代表一大串编码

public:
    LoginDialog(QWidget* parent = nullptr);
    ~LoginDialog();

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    Ui::LoginDialog ui;
};

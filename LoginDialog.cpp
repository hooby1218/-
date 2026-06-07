#pragma execution_character_set("utf-8")
#include "LoginDialog.h"
#include "DataManager.h"
#include "RegisterDialog.h"
#include "MainWindow.h"
#include "AdminWindow.h"
#include <QMessageBox>
#include<QDebug>
//构造函数
LoginDialog::LoginDialog(QWidget* parent)
    : QDialog(parent)
{
    ui.setupUi(this);
    setWindowTitle("体育馆预约系统 - 登录");

    ui.radioStudent->setChecked(true);

    connect(ui.btnLogin, &QPushButton::clicked,
        this, &LoginDialog::onLoginClicked);
    connect(ui.btnRegister, &QPushButton::clicked,
        this, &LoginDialog::onRegisterClicked);

    // 显示公告
    QString notice = DataManager::instance().announcement.content;
    if (!notice.isEmpty()) {
        ui.labelAnnouncement->setText("📢 " + notice);
    }
}

LoginDialog::~LoginDialog() {}

void LoginDialog::onLoginClicked()
{
	QString username = ui.lineEditUsername->text().trimmed();// trimmed()去除首尾空格
    QString password = ui.lineEditPassword->text();

    int idx = DataManager::instance().findUserIndex(username);
    qDebug() << "查找用户：" << username << "结果idx：" << idx;
    if (idx != -1) {
        qDebug() << "存储密码：[" << DataManager::instance().users[idx].password << "]";
        qDebug() << "输入密码：[" << password << "]";
        qDebug() << "长度是否相等：" << (DataManager::instance().users[idx].password.length() == password.length());
    }

    if (idx == -1 || DataManager::instance().users[idx].password != password) {
        QMessageBox::warning(this, "错误", "用户名或密码错误！");
        return;
    }

    User& user = DataManager::instance().users[idx];

    QString selectedRole;
    if (ui.radioStudent->isChecked())  selectedRole = "student";
    if (ui.radioStaff->isChecked())    selectedRole = "staff";
    if (ui.radioOutside->isChecked())  selectedRole = "outside";
    if (ui.radioAdmin->isChecked())    selectedRole = "admin";

    if (user.role != selectedRole) {
        QMessageBox::warning(this, "错误", "角色选择不正确！");
        return;
    }

    DataManager::instance().currentUser = &user;

    if (user.role == "admin") {
        AdminWindow* w = new AdminWindow();
        w->show();
    }
    else {
        MainWindow* w = new MainWindow();
        w->show();
    }

    this->close();
}
void LoginDialog::onRegisterClicked()
{
    RegisterDialog* dlg = new RegisterDialog(this);
    dlg->exec();
}
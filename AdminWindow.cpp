#pragma execution_character_set("utf-8")
#include "AdminWindow.h"
#include "LoginDialog.h"
#include <QMessageBox>
#include <QDateTime>

AdminWindow::AdminWindow(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    setWindowTitle("体育馆管理系统");

    // 设置标题字体
    QFont titleFont("华文新魏", 24, QFont::Bold);
    ui.labelTitle->setFont(titleFont);
    ui.labelTitle->setStyleSheet("color: #89b4fa;");

    connect(ui.btnLogout, &QPushButton::clicked,
        this, &AdminWindow::onLogoutClicked);
    connect(ui.btnAdminCancel, &QPushButton::clicked,
        this, &AdminWindow::onAdminCancelClicked);
    connect(ui.listUsers, &QListWidget::currentRowChanged,
        this, &AdminWindow::onUserSelected);
    connect(ui.listVenues, &QListWidget::currentRowChanged,
        this, &AdminWindow::onVenueSelected);
    connect(ui.btnSaveTimeSlot, &QPushButton::clicked,
        this, &AdminWindow::onSaveTimeSlotClicked);
    connect(ui.btnPublish, &QPushButton::clicked,
        this, &AdminWindow::onPublishClicked);
    connect(ui.tabWidget, &QTabWidget::currentChanged,
        this, [=](int idx) {
            if (idx == 3) refreshIncome(); // 切到收入统计Tab时刷新
        });

    refreshBookings();
    refreshUsers();
    refreshVenues();
    refreshAnnouncement();
    refreshIncome();
}

AdminWindow::~AdminWindow() {}

void AdminWindow::refreshBookings()
{
    User* user = DataManager::instance().currentUser;
    ui.listBookings->clear();
    for (auto& b : DataManager::instance().bookings) {
        // 找用户名
        QString userName = user->username;
        for (auto& u : DataManager::instance().users)
            if (u.id == b.userId) { userName = u.name; break; }

        // 找场地名
        QString venueName = "未知";
        for (auto& v : DataManager::instance().venues)
            if (v.id == b.venueId) { venueName = v.name; break; }

        QString status = (b.status == "active") ? "✅" : "❌已取消";
        ui.listBookings->addItem(
            status + " " + userName + " | " +venueName + " | " +b.date + " " + b.timeStart + "~" + b.timeEnd +" | ¥" + QString::number(b.price, 'f', 2));
    }
}

void AdminWindow::refreshUsers()
{
    ui.listUsers->clear();
    for (auto& u : DataManager::instance().users) {
        if (u.role == "admin") continue; // 不显示管理员
        QString roleStr;
        if (u.role == "student") roleStr = "学生";
        if (u.role == "staff")   roleStr = "教职工";
        if (u.role == "outside") roleStr = "校外";
        ui.listUsers->addItem(
            u.name + " | " + roleStr +
            " | 余额：¥" + QString::number(u.balance, 'f', 2));
    }
}

void AdminWindow::onUserSelected()
{
    int row = ui.listUsers->currentRow();
    if (row < 0) return;

    // 跳过管理员，找对应用户
    int count = 0;
    for (auto& u : DataManager::instance().users) {
        if (u.role == "admin") continue;
        if (count == row) {
            QString roleStr;
            if (u.role == "student") roleStr = "学生";
            if (u.role == "staff")   roleStr = "教职工";
            if (u.role == "outside") roleStr = "校外人员";

            QString info =
                "姓名：" + u.name + "\n" +
                "角色：" + roleStr + "\n" +
                "身份证：" + u.idCard + "\n" +
                "电话：" + u.phone + "\n" +
                "余额：¥" + QString::number(u.balance, 'f', 2) + "\n" +
                "本月取消次数：" + QString::number(u.cancelCount);

            if (u.role == "student") {
                info += "\n学号：" + u.studentId;
                info += "\n学院：" + u.college;
            }
            if (u.role == "staff") {
                info += "\n学院：" + u.college;
            }

            ui.labelUserDetail->setText(info);
            break;
        }
        count++;
    }
}

void AdminWindow::refreshVenues()
{
    ui.listVenues->clear();
    for (auto& v : DataManager::instance().venues) {
        ui.listVenues->addItem(
            v.name + "  可预约：" + v.timeStart + "~" + v.timeEnd);
    }
}

void AdminWindow::onVenueSelected()
{
    int row = ui.listVenues->currentRow();
    if (row < 0 || row >= DataManager::instance().venues.size()) return;

    auto& v = DataManager::instance().venues[row];
    ui.timeSlotStart->setTime(QTime::fromString(v.timeStart, "HH:mm"));
    ui.timeSlotEnd->setTime(QTime::fromString(v.timeEnd, "HH:mm"));
}

void AdminWindow::onSaveTimeSlotClicked()
{
    int row = ui.listVenues->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择场地！");
        return;
    }

    QTime start = ui.timeSlotStart->time();
    QTime end = ui.timeSlotEnd->time();
    if (start >= end) {
        QMessageBox::warning(this, "提示", "结束时间必须大于开始时间！");
        return;
    }

    DataManager::instance().venues[row].timeStart = start.toString("HH:mm");
    DataManager::instance().venues[row].timeEnd = end.toString("HH:mm");

    refreshVenues();
    QMessageBox::information(this, "成功", "时间段保存成功！");
}

void AdminWindow::onAdminCancelClicked()
{
    int row = ui.listBookings->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要取消的预约！");
        return;
    }

    if (row >= DataManager::instance().bookings.size()) return;
    Booking& b = DataManager::instance().bookings[row];

    if (b.status != "active") {
        QMessageBox::warning(this, "提示", "该预约已取消！");
        return;
    }

    auto reply = QMessageBox::question(this, "确认",
        "确定取消该预约？\n管理员取消不退款。");
    if (reply != QMessageBox::Yes) return;

    b.status = "cancelled";
    b.cancelledBy = "admin";

    refreshBookings();
    QMessageBox::information(this, "成功", "预约已取消！");
}

void AdminWindow::refreshAnnouncement()
{
    ui.labelCurrentAnnouncement->setText(
        "当前公告：" + DataManager::instance().announcement.content);
    ui.textAnnouncement->setPlainText(
        DataManager::instance().announcement.content);
}

void AdminWindow::onPublishClicked()
{
    QString content = ui.textAnnouncement->toPlainText().trimmed();
    if (content.isEmpty()) {
        QMessageBox::warning(this, "提示", "公告内容不能为空！");
        return;
    }

    DataManager::instance().announcement.content = content;
    DataManager::instance().announcement.updatedAt =
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm");

    refreshAnnouncement();
    QMessageBox::information(this, "成功", "公告发布成功！");
}

void AdminWindow::refreshIncome()
{
    QString today = QDate::currentDate().toString("yyyy-MM-dd");
    QString tomorrow = QDate::currentDate().addDays(1).toString("yyyy-MM-dd");

    double todayTotal = 0;
    double tomorrowTotal = 0;

    ui.listIncomeDetail->clear();

    for (auto& b : DataManager::instance().bookings) {
        if (b.status != "active") continue;

        QString venueName = "未知";
        for (auto& v : DataManager::instance().venues)
            if (v.id == b.venueId) { venueName = v.name; break; }

        QString userName = "未知";
        for (auto& u : DataManager::instance().users)
            if (u.id == b.userId) { userName = u.name; break; }

        if (b.date == today) {
            todayTotal += b.price;
            ui.listIncomeDetail->addItem(
                "【今日】" + userName + " | " + venueName +
                " | " + b.timeStart + "~" + b.timeEnd +
                " | ¥" + QString::number(b.price, 'f', 2));
        }
        else if (b.date == tomorrow) {
            tomorrowTotal += b.price;
            ui.listIncomeDetail->addItem(
                "【明日】" + userName + " | " + venueName +
                " | " + b.timeStart + "~" + b.timeEnd +
                " | ¥" + QString::number(b.price, 'f', 2));
        }
    }

    ui.labelTodayIncome->setText(
        "今日预计收入：¥" + QString::number(todayTotal, 'f', 2));
    ui.labelTomorrowIncome->setText(
        "明日预计收入：¥" + QString::number(tomorrowTotal, 'f', 2));
}

void AdminWindow::onLogoutClicked()
{
    DataManager::instance().currentUser = nullptr;
    LoginDialog* login = new LoginDialog();
    login->show();
    this->close();
}
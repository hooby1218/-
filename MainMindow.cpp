#pragma execution_character_set("utf-8")
#include "MainWindow.h"
#include "LoginDialog.h"
#include <QMessageBox>
#include <QDateTime>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    setWindowTitle("体育馆预约系统");

    // 显示欢迎信息
    User* user = DataManager::instance().currentUser;
    if (user) {
        ui.labelWellcome->setText("体育馆预约系统    欢迎：" + user->name);//字符串拼接
    }

    // 设置日期范围：今天和明天
    QDate today = QDate::currentDate();
    ui.dateEdit->setMinimumDate(today);
    ui.dateEdit->setMaximumDate(today.addDays(1));
    ui.dateEdit->setDate(today);

    // 设置默认时间
    ui.timeStart->setTime(QTime(8, 0));
    ui.timeEnd->setTime(QTime(9, 0));

    // 连接场地分类按钮
    connect(ui.btnPingpong, &QPushButton::clicked,
        this, &MainWindow::onVenueTypeClicked);
    connect(ui.btnBadminton, &QPushButton::clicked,
        this, &MainWindow::onVenueTypeClicked);
    connect(ui.btnBasketball, &QPushButton::clicked,
        this, &MainWindow::onVenueTypeClicked);
    connect(ui.btnVolleyball, &QPushButton::clicked,
        this, &MainWindow::onVenueTypeClicked);
    connect(ui.btnSwimming, &QPushButton::clicked,
        this, &MainWindow::onVenueTypeClicked);

    // 连接其他信号
    connect(ui.listVenues, &QListWidget::currentRowChanged,
        this, &MainWindow::onVenueSelected);
    connect(ui.timeStart, &QTimeEdit::timeChanged,
        this, &MainWindow::onTimeChanged);
    connect(ui.timeEnd, &QTimeEdit::timeChanged,
        this, &MainWindow::onTimeChanged);
    connect(ui.spinPeople, &QSpinBox::valueChanged,
        this, &MainWindow::onTimeChanged);
    connect(ui.btnBook, &QPushButton::clicked,
        this, &MainWindow::onBookClicked);
    connect(ui.btnCancel, &QPushButton::clicked,
        this, &MainWindow::onCancelClicked);
    connect(ui.btnLogout, &QPushButton::clicked,
        this, &MainWindow::onLogoutClicked);
	connect(ui.btnDelete, &QPushButton::clicked,
		this, &MainWindow::onDeleteClicked);

    // 默认显示乒乓球场地
    m_currentType = "pingpong";
    refreshVenueList();
    refreshMyBookings();
}

MainWindow::~MainWindow() {}

void MainWindow::onVenueTypeClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    // 根据按钮判断类型
    if (btn == ui.btnPingpong)   m_currentType = "pingpong";
    if (btn == ui.btnBadminton)  m_currentType = "badminton";
    if (btn == ui.btnBasketball) m_currentType = "basketball";
    if (btn == ui.btnVolleyball) m_currentType = "volleyball";
    if (btn == ui.btnSwimming)   m_currentType = "swimming";

    // 游泳馆才显示人数
    ui.spinPeople->setVisible(m_currentType == "swimming");

    refreshVenueList();
}

void MainWindow::refreshVenueList()
{
    ui.listVenues->clear();
    QString date = ui.dateEdit->date().toString("yyyy-MM-dd");

    for (auto& v : DataManager::instance().venues) 
    {
        if (v.type != m_currentType || !v.isOpen) continue;

        // 检查该时段是否已被预约
        bool isBooked = false;
        for (auto& b : DataManager::instance().bookings) 
        {
            if (b.venueId == v.id && b.date == date
                && b.status == "active") 
            {
                isBooked = true;
                break;
            }
        }

        QString status = isBooked ? "【已预约】" : "【可预约】";
        ui.listVenues->addItem(status + v.name +
            "  全价：¥" + QString::number(v.price) + "/小时");
    }
}

void MainWindow::onVenueSelected()
{
    updatePrice();
}

void MainWindow::onTimeChanged()
{
    updatePrice();
}

void MainWindow::updatePrice()
{
    int row = ui.listVenues->currentRow();
    if (row < 0) {
        ui.labelPrice->setText("¥0.00");
        return;
    }

    // 找到对应场地
    int count = 0;
    Venue* selectedVenue = nullptr;
    for (auto& v : DataManager::instance().venues) {
        if (v.type != m_currentType || !v.isOpen) continue;
        if (count == row) { selectedVenue = &v; break; }
        count++;
    }
    if (!selectedVenue) return;

    // 计算小时数
    QTime start = ui.timeStart->time();
    QTime end = ui.timeEnd->time();
    double hours = start.secsTo(end) / 3600.0;
    if (hours <= 0) {
        ui.labelPrice->setText("时间无效");
        return;
    }

    // 计算费用
    User* user = DataManager::instance().currentUser;
    double basePrice = selectedVenue->price * hours;

    // 游泳馆按人数
    if (m_currentType == "swimming") {
        basePrice = selectedVenue->price * ui.spinPeople->value();//QSpinBox::value()会返回输入的整数数据
    }

    double finalPrice = DataManager::instance()
        .calcPrice(basePrice, user->role);

    ui.labelPrice->setText("¥" + QString::number(finalPrice, 'f', 2));//将finalprice转化为format（小数字符串），精度为2
}

void MainWindow::onBookClicked()
{
    int row = ui.listVenues->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择场地！");
        return;
    }

    // 找到选中的场地
    int count = 0;
    Venue* selectedVenue = nullptr;
    for (auto& v : DataManager::instance().venues) {
        if (v.type != m_currentType || !v.isOpen) continue;
        if (count == row) { selectedVenue = &v; break; }
        count++;
    }
    if (!selectedVenue) return;

    // 检查时间
    QTime start = ui.timeStart->time();
    QTime end = ui.timeEnd->time();
    if (start >= end) {
        QMessageBox::warning(this, "提示", "结束时间必须大于开始时间！");
        return;
    }

    QString date = ui.dateEdit->date().toString("yyyy-MM-dd");

    // 检查是否已被预约
    for (auto& b : DataManager::instance().bookings) {
        if (b.venueId == selectedVenue->id && b.date == date
            && b.status == "active") {
            QMessageBox::warning(this, "提示", "该场地此时段已被预约！");
            return;
        }
    }

    // 检查本月取消次数
    User* user = DataManager::instance().currentUser;
    QString thisMonth = QDate::currentDate().toString("yyyy-MM");
    if (user->cancelMonth == thisMonth && user->cancelCount >= 2) {
        QMessageBox::warning(this, "提示",
            "您本月取消预约已超过2次，本月无法再次预约！");
        return;
    }

    // 计算费用
    double hours = start.secsTo(end) / 3600.0;
    double basePrice = selectedVenue->price * hours;
    if (m_currentType == "swimming") {
        basePrice = selectedVenue->price * ui.spinPeople->value();
    }
    double finalPrice = DataManager::instance()
        .calcPrice(basePrice, user->role);

    // 检查余额
    if (user->balance < finalPrice) {
        QMessageBox::warning(this, "提示",
            "余额不足！当前余额：¥" +
            QString::number(user->balance, 'f', 2));
        return;
    }

    // 创建预约
    Booking newBooking;
    newBooking.id = DataManager::instance().nextBookingId();
    newBooking.userId = user->id;
    newBooking.venueId = selectedVenue->id;
    newBooking.date = date;
    newBooking.timeStart = start.toString("HH:mm");
    newBooking.timeEnd = end.toString("HH:mm");
    newBooking.peopleCount = ui.spinPeople->value();
    newBooking.price = finalPrice;
    newBooking.status = "active";

    // 扣除余额
    user->balance -= finalPrice;
    DataManager::instance().bookings.append(newBooking);

    QMessageBox::information(this, "成功",
        "预约成功！\n费用：¥" + QString::number(finalPrice, 'f', 2) +
        "\n剩余余额：¥" + QString::number(user->balance, 'f', 2));

    refreshVenueList();
    refreshMyBookings();
}

void MainWindow::refreshMyBookings()
{
    ui.listMyBookings->clear();
    User* user = DataManager::instance().currentUser;
    if (!user) return;

    for (auto& b : DataManager::instance().bookings) {
        if (b.userId != user->id) continue;

        Venue* v = nullptr;
        for (auto& venue : DataManager::instance().venues)
            if (venue.id == b.venueId) { v = &venue; break; }

        QString venueName = v ? v->name : "未知场地";
        QString status = (b.status == "active") ? "✅" : "❌已取消";

        ui.listMyBookings->addItem(
            status + " " + b.date + " " +
            b.timeStart + "~" + b.timeEnd +
            " " + venueName +
            " ¥" + QString::number(b.price, 'f', 2));
    }
}

void MainWindow::onCancelClicked()
{
    int row = ui.listMyBookings->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要取消的预约！");
        return;
    }

    User* user = DataManager::instance().currentUser;

    // 找到对应预约
    int count = 0;
    int bookingIdx = -1;
    for (int i = 0; i < DataManager::instance().bookings.size(); i++) {
        auto& b = DataManager::instance().bookings[i];
        if (b.userId != user->id) continue;
        if (count == row) { bookingIdx = i; break; }
        count++;
    }

    if (bookingIdx < 0) return;
    Booking& booking = DataManager::instance().bookings[bookingIdx];

    if (booking.status != "active") {
        QMessageBox::warning(this, "提示", "该预约已取消！");
        return;
    }

    // 确认取消
    auto reply = QMessageBox::question(this, "确认",
        "确定取消预约？将退还90%费用：¥" +
        QString::number(booking.price * 0.9, 'f', 2));
    if (reply != QMessageBox::Yes) return;

    // 退款90%
    double refund = booking.price * 0.9;
    user->balance += refund;
    booking.status = "cancelled";
    booking.cancelledBy = "user";

    // 更新取消次数
    QString thisMonth = QDate::currentDate().toString("yyyy-MM");//转字符串
    if (user->cancelMonth != thisMonth) {
        user->cancelMonth = thisMonth;
        user->cancelCount = 0;
    }
    user->cancelCount++;

    QMessageBox::information(this, "成功",
        "取消成功！退还：¥" + QString::number(refund, 'f', 2) +
        "\n本月已取消：" + QString::number(user->cancelCount) + "次");

    refreshVenueList();
    refreshMyBookings();
}



void MainWindow::onLogoutClicked()
{
    DataManager::instance().currentUser = nullptr;
    LoginDialog* login = new LoginDialog();
    login->show();
    this->close();
}


void MainWindow::onDeleteClicked()
{
	auto reply = QMessageBox::question(this, "确认",
		"确定注销账号？将删除所有预约记录！");
	if (reply != QMessageBox::Yes) return;
	User* user = DataManager::instance().currentUser;
	if (!user) return;
	// 删除用户的预约记录
	for (auto& b : DataManager::instance().bookings) {
		if (b.userId == user->id && b.status == "active") 
        {
			b.status = "cancelled";
			b.cancelledBy = "user_deleted";
		}
	}
	// 从用户列表中删除
	int userIdx = DataManager::instance().findUserIndex(user->username);
	if (userIdx >= 0) {
		DataManager::instance().users.removeAt(userIdx);
	}
	DataManager::instance().currentUser = nullptr;
	QMessageBox::information(this, "成功", "账号已注销！");
	LoginDialog* login = new LoginDialog();
	login->show();
	this->close();
}
#include "QtWidgetsApplication.h"

QtWidgetsApplication::QtWidgetsApplication(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
}

QtWidgetsApplication::~QtWidgetsApplication()
{}

// 用户结构体
struct User {
    //为什么用结构体？因为它简单，适合存储和传递数据。
    /*相比于类，结构体默认的访问权限是public，这使得我们可以直接访问成员变量，
    而不需要编写额外的getter和setter方法。这对于我们这种主要用于存储数据的场景
    来说非常方便。此外，结构体在内存布局上也更紧凑，适合大量创建和销毁对象的情况。
    */
    int id;
    QString username;
    QString password;
    QString role;        // student/staff/outside/admin
    QString name;
    QString idCard;
    QString studentId;   // 学生专用
    QString college;     // 学生/教职工
    QString phone;
    int cancelCount = 0; // 本月取消次数
    QString cancelMonth; // 记录哪个月
    double balance = 0;  // 余额
};

// 场地结构体
struct Venue {
    int id;
    QString name;
    QString type;        // badminton/pingpong/basketball/volleyball/swimming
    double price;
    int capacity;        // 游泳馆用
    bool isOpen = true;
};

// 预约结构体
struct Booking {
    int id;
    int userId;
    int venueId;
    QString date;        // 2025-06-01
    QString timeStart;   // 09:00
    QString timeEnd;     // 11:00
    int peopleCount = 1; // 游泳馆人数
    double price;        // 实际支付金额
    QString status;      // active/cancelled
    QString cancelledBy; // user/admin
};


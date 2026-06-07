#pragma once
#include <QList>// 用于存储用户、场地和预约的列表
#include <QString>// 用于字符串处理，如用户名、密码等

// ===== 数据结构体 =====
struct User {
    int id;
    QString username;
    QString password;
    QString role;
    QString name;
    QString idCard;
    QString studentId;
    QString college;
    QString phone;
    int cancelCount = 0;
    QString cancelMonth;
    double balance = 1000.0; // 默认余额
};

struct Venue {
    int id;
    QString name;
    QString type;
    double price;
    int capacity = 1;
    bool isOpen = true;
    QString timeStart = "08:00";
    QString timeEnd = "22:00";
};

struct Booking {
    int id;
    int userId;
    int venueId;
    QString date;
    QString timeStart;
    QString timeEnd;
    int peopleCount = 1;
    double price;
    QString status = "active";
    QString cancelledBy;
};

struct Announcement {
    QString content = "欢迎使用体育馆预约系统！";
    QString updatedAt;
};
// ===== 数据管理器 =====
class DataManager
{
public:
	static DataManager& instance();//通过单例模式获取唯一实例，确保全局只有一个数据管理器对象，方便在各个窗口中访问和修改数据。
	//为什么要用引用？因为单例模式要求全局只有一个实例，返回引用可以避免复制对象，同时保证访问的是同一个实例。
    // 指针也可以，但需要担心空指针问题。直接返回对象会导致每次调用都创建一个新DataManager对象，无法做到都储存在一个管理器内

    void init(); // 初始化默认数据->下面的数据容器

	// 数据容器QList是Qt提供的一个模板类，类似于std::vector，
    // 但在Qt中更常用。它提供了动态数组的功能，可以存储任意类型的数据，并且支持自动扩展和内存管理。
	//可接收数据类型：int double QString QDate QTime等基本类型，指针以及User Venue Booking等自定义结构体类型。
	//QStingList是QString的专用版本，QList<QString>则是一个可以存储QString对象的列表。
    
    //// 通过索引访问（从0开始）***
    //QString first = names[0]; // "Alice"
    
    //// 安全访问（带边界检查）
    //QString safe = names.at(1); // "Bob"
    
    //// 遍历方式一：for-each
    //for (const QString& name : names) {
    //    qDebug() << name;}
    
    //// 遍历方式二：迭代器
    //for (auto it = names.begin(); it != names.end(); ++it) {
    //    qDebug() << *it;}
    
    //// 获取大小
    //int count = names.size(); // 或 names.count()
    
    //// 判断是否为空***
    //bool isEmpty = names.isEmpty();
    
    //// 删除元素
    //names.removeAt(2); // 删除索引为2的元素
    //names.removeAll("Bob"); // 删除所有值为"Bob"的元素
    
    //// 查找元素***
    //int index = names.indexOf("Charlie"); 
    // 返回索引，未找到返回-1
    
    //// 清空列表
    //names.clear();
    QList<User>    users;
    QList<Venue>   venues;
    QList<Booking> bookings;
    Announcement announcement;

    // 当前登录用户
    User* currentUser = nullptr;

    // 工具函数
    int findUserIndex(const QString& username);
    Venue* findVenue(int venueId);
    double   calcPrice(double basePrice, const QString& role);
    int      nextUserId();
    int      nextBookingId();

private:
    DataManager() {}
};

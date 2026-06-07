#pragma execution_character_set("utf-8")
#include "DataManager.h"

DataManager& DataManager::instance()
{
    static DataManager ins;
    return ins;
}//返回一个静态局部变量，保证全局只有一个实例，并且在第一次调用时创建，之后直接返回该实例的引用。

void DataManager::init()
{
    // ===== 默认管理员 =====
    users.append({ 1, "admin", "123456", "admin", "管理员" });

    // ===== 测试用户 =====
    users.append({ 2, "student1", "123456", "student",
                  "张三", "110101200001011234", "2021001",
                  "计算机学院", "13800001111" });

    // ===== 默认场地 =====
    venues.append({ 1, "乒乓球1号桌", "pingpong", 20, 1 });
    venues.append({ 2, "乒乓球2号桌", "pingpong", 20, 1 });
    venues.append({ 3, "羽毛球1号场", "badminton", 30, 1 });
    venues.append({ 4, "羽毛球2号场", "badminton", 30, 1 });
    venues.append({ 5, "篮球场",     "basketball", 40, 1 });
    venues.append({ 6, "排球场",     "volleyball", 40, 1 });
    venues.append({ 7, "游泳馆",     "swimming",   50, 50 });

    announcement.content = "欢迎进入体育馆预约系统";
    announcement.updatedAt = "";
}

int DataManager::findUserIndex(const QString& username)
{
    for (int i = 0; i < users.size(); i++)
        if (users[i].username == username) return i;
    return -1;
}


Venue* DataManager::findVenue(int venueId)
{
	for (auto& v : venues)//auto是占位符，编译器会根据上下文自动推断出v的类型，这里v的类型是Venue&（引用），因为我们在循环中直接使用了venues容器中的元素。
        if (v.id == venueId) return &v;
    return nullptr;
}

double DataManager::calcPrice(double basePrice, const QString& role)
{
    if (role == "student")  return basePrice * 0.25;
    if (role == "staff")    return basePrice * 0.50;
    return basePrice; // outside 全价
}


//下面两个函数都是为了生成新的用户ID和预约ID，确保每个用户和预约都有唯一的标识符。它们通过遍历现有的用户或预约列表，
// 找到当前最大的ID值，然后返回该值加1作为新的ID。这种方法简单有效，适用于小规模的数据管理，但在大规模数据或高并发环境下可能需要更复杂的ID生成策略（如使用UUID或数据库自增字段）。
int DataManager::nextUserId()
{
    int maxId = 0;
    for (auto& u : users) maxId = qMax(maxId, u.id);
    return maxId + 1;
}

int DataManager::nextBookingId()
{
    int maxId = 0;
    for (auto& b : bookings) maxId = qMax(maxId, b.id);
    return maxId + 1;
}
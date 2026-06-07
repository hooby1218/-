#pragma once
#include <QMainWindow>
#include "ui_AdminWindow.h"
#include "DataManager.h"

class AdminWindow : public QMainWindow
{
    Q_OBJECT

public:
    AdminWindow(QWidget* parent = nullptr);
    ~AdminWindow();

private slots:
    void onLogoutClicked();
    void onAdminCancelClicked();    // 取消预约
    void onUserSelected();          // 选中用户显示详情
    void onVenueSelected();         // 选中场地
    void onSaveTimeSlotClicked();   // 保存时间段
    void onPublishClicked();        // 发布公告
    void refreshIncome();           // 刷新收入统计

private:
    Ui::AdminWindow ui;

    void refreshBookings();
    void refreshUsers();
    void refreshVenues();
    void refreshAnnouncement();
};

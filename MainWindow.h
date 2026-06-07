#pragma once
#include <QMainWindow>
#include "ui_MainWindow.h"
#include "DataManager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onLogoutClicked();
    void onVenueTypeClicked();   // 场地分类按钮
    void onVenueSelected();      // 选中场地列表项
    void onTimeChanged();        // 时间改变时更新费用
    void onBookClicked();        // 预约按钮
    void onCancelClicked(); // 取消预约按钮
    void onDeleteClicked();//注销账号
private:
    Ui::MainWindow ui;

    QString m_currentType = "pingpong"; // 当前选中的场地类型

    void refreshVenueList();     // 刷新场地列表
    void refreshMyBookings();    // 刷新我的预约列表
    void updatePrice();          // 更新费用显示
};

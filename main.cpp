#pragma warning(disable:4996)
#include <QtWidgets/QApplication>
#include<QFile>
#include "LoginDialog.h"
#include"Datamanager.h"


int main(int argc, char *argv[])
{   
    QApplication a(argc, argv);
    
    // 加载 QSS 样式表
    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = styleFile.readAll();
        a.setStyleSheet(style);
        styleFile.close();
    }
    
    
    DataManager::instance().init(); // 初始化默认数据
    
    LoginDialog window;
    window.show();
    return a.exec();
	
}
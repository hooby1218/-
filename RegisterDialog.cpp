#pragma execution_character_set("utf-8")
#include "RegisterDialog.h"
#include"LoginDialog.h"
#include<QMessageBox>//引入提示栏
#include"Datamanager.h"
//用户注册界面，提供学生、教职工和校外人员三种角色的注册选项。根据用户选择的角色，界面会动态调
// 整显示相应的输入字段，例如学生需要填写学号，而校外人员则不需要。注册过程中会进行输入验证，
// 确保必填项不为空，并且用户名唯一。注册成功后，用户信息将被保存到数据管理器中，并提示
// 用户返回登录界面登录。
RegisterDialog::RegisterDialog(QWidget* parent)
    : QDialog(parent)
{
    ui.setupUi(this);
	setWindowTitle("用户注册");
	ui.radioStudent->setChecked(true);// 默认选择学生角色,true表示选中，false表示不选中
	connect(ui.btnRegister, &QPushButton::clicked,
		this, &RegisterDialog::onRegisterClicked);
	connect(ui.btnCancel, &QPushButton::clicked,
		this, &RegisterDialog::onCancelClicked);
	connect(ui.radioStudent, &QRadioButton::toggled,
		this, &RegisterDialog::onRoleChanged);
	connect(ui.radioStaff, &QRadioButton::toggled,
		this, &RegisterDialog::onRoleChanged);
	connect(ui.radioOutside, &QRadioButton::toggled,
		this, &RegisterDialog::onRoleChanged);// 管理员角色不允许注册，所以不连接管理员单选按钮的信号；
	//三个角色的单选按钮都连接到同一个槽函数onRoleChanged，这样当用户切换角色时，可以在该函数中根据当前选中的角色来调整界面显示，例如显示或隐藏特定的输入字段（如学号、学院等），以适应不同角色的注册需求。
}

//根据用户选择的角色调整界面显示的槽函数
void RegisterDialog::onRoleChanged()
{
	bool isStudent=ui.radioStudent->isChecked();//为了判断身份，表示为bool
	bool isOutside=ui.radioOutside->isChecked();

	//学号只对学生显示
	ui.labelStudentId->setVisible(isStudent);//setVisible()控制界面元素的可见性，参数为true表示显示，false表示隐藏。
	ui.lineEditStudentId->setVisible(isStudent);
	//学院只对校外隐藏
	ui.labelCollege->setVisible(!isOutside);
	ui.lineEditCollege->setVisible(!isOutside);
}

//注册按钮的槽函数，负责处理用户点击注册按钮后的逻辑
void RegisterDialog::onRegisterClicked()
{//获得输入
	QString username = ui.lineEditUsername->text().trimmed();//trimmed()去除字符串首尾的空格
	QString password = ui.lineEditPassword->text().trimmed();
	QString name = ui.lineEditName->text().trimmed();
	QString idCard = ui.lineEditIdcard->text().trimmed();
	QString phone = ui.lineEditPhone->text().trimmed();

	// 第一关：检查必填项不能为空
	if (username.isEmpty() || password.isEmpty() ||name.isEmpty() || idCard.isEmpty() || phone.isEmpty()) 
	{
		QMessageBox::warning(this, "提示", "请填写所有必填项！");
		return;  // 直接返回，不继续执行
	}
	// 第二关：检查用户名是否已存在
	if (DataManager::instance().findUserIndex(username) != -1)
	{
		QMessageBox::warning(this, "错误", "用户名已存在，请选择其他用户名！");
		return;
	}
	QString role;
	if (ui.radioStudent->isChecked())  role = "student";
	if (ui.radioStaff->isChecked())    role = "staff";
	if (ui.radioOutside->isChecked())  role = "outside";
	// 构建用户对象
	User newUser;
	newUser.id = DataManager::instance().nextUserId();
	newUser.username = username;
	newUser.password = password;
	newUser.role = role;
	newUser.name = name;
	newUser.idCard = idCard;
	newUser.phone = phone;
	newUser.balance = 1000.0; // 用一个结构体储存用户信息
	if (role == "student") {
		QString studentId = ui.lineEditStudentId->text().trimmed();
		if (studentId.isEmpty())
		{
			QMessageBox::warning(this, "提示", "学生请填写学号！");
			return;
		}
		else
		{
			newUser.studentId = studentId;
		}
		newUser.college = ui.lineEditCollege->text().trimmed();
	}
	else if (role == "staff") {
		newUser.college = ui.lineEditCollege->text().trimmed();
	}
	DataManager::instance().users.append(newUser);
	QMessageBox::information(this, "成功", "注册成功！请返回登录界面登录。");
	->show();
	this->close();


}
//取消按钮的槽函数，负责处理用户点击取消按钮后的逻辑，直接关闭注册界面
void RegisterDialog::onCancelClicked()
{
	this->close();
}
RegisterDialog::~RegisterDialog() {}
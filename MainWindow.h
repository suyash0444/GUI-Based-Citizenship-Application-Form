#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QTextEdit>
#include "User.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void showMainMenu();
    void showUserRegistration();
    void showAdminRegistration();
    void showUserLogin();
    void showAdminLogin();
    void showPostLoginUser();
    void showAdminDashboard();
    void updateUserDashboardUI();

  
    void performUserRegistration();
    void performAdminLogin();
    void performUserLogin();
    void performAdminRegistration();
    void viewApplicationStatus();
    void applyForCitizenship();
    void viewApplicationsAdmin();
    void approveOrReject();

private:
    QStackedWidget *stack;

    QLineEdit *reg_firstName, *reg_lastName, *reg_dob, *reg_tempAddr, *reg_permAddr,
        *reg_gender, *reg_fatherFirst, *reg_fatherLast, *reg_motherFirst,
        *reg_motherLast, *reg_userId, *reg_password;
    QComboBox *reg_citizenshipType;

    QLineEdit *admin_reg_name, *admin_reg_dob, *admin_reg_education,
        *admin_reg_userId, *admin_reg_password, *admin_reg_mobile;

    QLineEdit *login_userId, *login_password;
    QLineEdit *adminLogin_userId, *adminLogin_password;
    QLineEdit *admin_approvalId;

    QWidget* createMainMenuScreen();
    QWidget* createUserRegistrationScreen();
    QWidget* createAdminRegistrationScreen();
    QWidget* createUserLoginScreen();
    QWidget* createAdminLoginScreen();
    QWidget* createPostLoginUserScreen();
    QWidget* createAdminDashboardScreen();
    QWidget* createApplicationFormScreen();
};

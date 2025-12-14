#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QCoreApplication>
#include <cstdio>
#include <QLabel>
#include <QPushButton>
#include <sstream>
#include <QGroupBox>
#include <QFrame>
#include <QTabWidget>
#include <QScrollArea>
const QString mainStylesheet = R"(
    QMainWindow, QWidget#MainContent { background-color: #f4f6f9; }
    QLabel#Title {
        font-size: 30pt;
        font-weight: 700;
        color: #007bff;
        padding: 10px 0;
    }
    QLabel { font-size: 11pt; color: #34495e; }
    QPushButton {
        background-color: #28a745;
        color: white;
        border: none;
        padding: 12px;
        font-size: 13pt;
        border-radius: 8px;
        min-height: 40px;
        box-shadow: 2px 2px 5px rgba(0, 0, 0, 0.2);
    }
    QPushButton:hover { background-color: #218838; }
    QLineEdit, QComboBox, QTextEdit {
        padding: 10px;
        border: 1px solid #ced4da;
        border-radius: 6px;
        min-height: 28px;
        background: white;
        font-size: 11pt;
    }
    QGroupBox {
        font-weight: bold;
        font-size: 12pt;
        padding-top: 20px;
        border: 1px solid #dee2e6;
        border-radius: 8px;
        margin-top: 10px;
        background-color: white;
    }
    QFrame#Sidebar {
        background-color: #2c3e50;
        border: none;
        padding: 15px;
    }
    QFrame#Sidebar QPushButton {
        background-color: transparent;
        color: #f8f9fa;
        text-align: left;
        border-bottom: 1px solid #495057;
        border-radius: 0;
        padding: 15px 10px;
        font-size: 13pt;
        box-shadow: none;
    }
    QFrame#Sidebar QPushButton:hover { background-color: #495057; }
    #DangerButton { background-color: #dc3545; }
    #DangerButton:hover { background-color: #c82333; }
    #SecondaryButton { background-color: #6c757d; color: white; }
    #SecondaryButton:hover { background-color: #5a6268; }
    QTabWidget::pane { border: 1px solid #dee2e6; background: white; padding: 15px; border-radius: 8px; }
    QTabBar::tab:selected { background: white; color: #007bff; border-top: 2px solid #007bff; border-bottom: 1px solid white; }
    QScrollArea { border: none; background-color: #f4f6f9; }
)";


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Citizenship Application System");
    stack = new QStackedWidget;
    setCentralWidget(stack);
    setStyleSheet(mainStylesheet);

    stack->addWidget(createMainMenuScreen());
    stack->addWidget(createUserRegistrationScreen());
    stack->addWidget(createAdminRegistrationScreen());
    stack->addWidget(createUserLoginScreen());
    stack->addWidget(createAdminLoginScreen());
    stack->addWidget(createPostLoginUserScreen());
    stack->addWidget(createAdminDashboardScreen());
    stack->addWidget(createApplicationFormScreen());

    showMainMenu();
    resize(1000, 700);
}


QWidget* MainWindow::createMainMenuScreen() {
    QWidget *widget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setContentsMargins(100, 80, 100, 80);

    QLabel *title = new QLabel("CITIZENSHIP MANAGEMENT SYSTEM");
    title->setObjectName("Title");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel *subtitle = new QLabel("Secure Portal for Applicant and Administrator Access");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet("font-size: 15pt; color: #6c757d; margin-bottom: 30px;");
    layout->addWidget(subtitle);

    QGroupBox *applicantGroup = new QGroupBox("Applicant/User Access");
    QVBoxLayout *applicantLayout = new QVBoxLayout(applicantGroup);
    QPushButton *regButton = new QPushButton("👤 New Applicant Registration");
    regButton->setStyleSheet("text-align: left; padding-left: 30px; background-color: #28a745;");
    connect(regButton, &QPushButton::clicked, this, &MainWindow::showUserRegistration);
    QPushButton *userLoginButton = new QPushButton("🔒 Applicant Login");
    userLoginButton->setStyleSheet("text-align: left; padding-left: 30px; background-color: #218838;");
    connect(userLoginButton, &QPushButton::clicked, this, &MainWindow::showUserLogin);
    applicantLayout->addWidget(regButton);
    applicantLayout->addWidget(userLoginButton);

    QGroupBox *adminGroup = new QGroupBox("Administrator Access");
    QVBoxLayout *adminLayout = new QVBoxLayout(adminGroup);
    QPushButton *adminRegButton = new QPushButton("➕ Admin Setup (Initial)");
    adminRegButton->setObjectName("SecondaryButton");
    adminRegButton->setStyleSheet("text-align: left; padding-left: 30px;");
    connect(adminRegButton, &QPushButton::clicked, this, &MainWindow::showAdminRegistration);
    QPushButton *adminLoginButton = new QPushButton("🔑 Admin Login");
    adminLoginButton->setObjectName("SecondaryButton");
    adminLoginButton->setStyleSheet("text-align: left; padding-left: 30px; background-color: #5a6268;");
    connect(adminLoginButton, &QPushButton::clicked, this, &MainWindow::showAdminLogin);
    adminLayout->addWidget(adminRegButton);
    adminLayout->addWidget(adminLoginButton);

    layout->addWidget(applicantGroup);
    layout->addWidget(adminGroup);
    layout->addSpacing(40);

    QPushButton *exitBtn = new QPushButton("✖️ Exit Application");
    exitBtn->setObjectName("DangerButton");
    connect(exitBtn, &QPushButton::clicked, this, [](){ QCoreApplication::quit(); });
    layout->addWidget(exitBtn);

    layout->addStretch();
    return widget;
}

QWidget* MainWindow::createUserRegistrationScreen() {
    QWidget *contentContainer = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(contentContainer);
    mainLayout->setContentsMargins(80, 40, 80, 40);

    QLabel *title = new QLabel("New Applicant Registration");
    title->setObjectName("Title");
    title->setStyleSheet("color: #28a745;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);
    mainLayout->addSpacing(10);

    reg_firstName = new QLineEdit(); reg_lastName = new QLineEdit(); reg_dob = new QLineEdit(); reg_dob->setPlaceholderText("DD-MM-YYYY");
    reg_tempAddr = new QLineEdit(); reg_permAddr = new QLineEdit(); reg_gender = new QLineEdit();
    reg_fatherFirst = new QLineEdit(); reg_fatherLast = new QLineEdit(); reg_motherFirst = new QLineEdit(); reg_motherLast = new QLineEdit();
    reg_userId = new QLineEdit(); reg_password = new QLineEdit(); reg_password->setEchoMode(QLineEdit::Password);
    reg_citizenshipType = new QComboBox(); reg_citizenshipType->addItems({"Birth", "Descent", "Naturalization"});


    QGroupBox *personalGroup = new QGroupBox("1. Personal Information");
    QFormLayout *pLayout = new QFormLayout(personalGroup);
    pLayout->addRow("First Name:", reg_firstName);
    pLayout->addRow("Last Name:", reg_lastName);
    pLayout->addRow("Date of Birth:", reg_dob);
    pLayout->addRow("Gender:", reg_gender);

    QGroupBox *addressGroup = new QGroupBox("2. Contact & Address");
    QFormLayout *aLayout = new QFormLayout(addressGroup);
    aLayout->addRow("Temp. Address:", reg_tempAddr);
    aLayout->addRow("Perm. Address:", reg_permAddr);

    QGroupBox *parentGroup = new QGroupBox("3. Parental Information");
    QFormLayout *parLayout = new QFormLayout(parentGroup);
    parLayout->addRow("Father's First Name:", reg_fatherFirst);
    parLayout->addRow("Father's Last Name:", reg_fatherLast);
    parLayout->addRow("Mother's First Name:", reg_motherFirst);
    parLayout->addRow("Mother's Last Name:", reg_motherLast);

    QGroupBox *accountGroup = new QGroupBox("4. Account & Type");
    QFormLayout *accLayout = new QFormLayout(accountGroup);
    accLayout->addRow("Desired User ID:", reg_userId);
    accLayout->addRow("Password:", reg_password);
    accLayout->addRow("Citizenship Type:", reg_citizenshipType);

    mainLayout->addWidget(personalGroup);
    mainLayout->addWidget(addressGroup);
    mainLayout->addWidget(parentGroup);
    mainLayout->addWidget(accountGroup);

    QPushButton *regButton = new QPushButton("✅ Submit Registration");
    QPushButton *backButton = new QPushButton("⬅️ Back to Main Menu");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(backButton);
    buttonLayout->addWidget(regButton);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    connect(regButton, &QPushButton::clicked, this, &MainWindow::performUserRegistration);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(contentContainer);

    QWidget *finalWidget = new QWidget();
    QVBoxLayout *finalLayout = new QVBoxLayout(finalWidget);
    finalLayout->addWidget(scrollArea);
    finalLayout->setContentsMargins(0, 0, 0, 0);

    return finalWidget;
}

QWidget* MainWindow::createAdminRegistrationScreen() {
    QWidget *contentContainer = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(contentContainer);
    mainLayout->setContentsMargins(80, 50, 80, 50);

    QLabel *title = new QLabel("Administrator Setup");
    title->setObjectName("Title");
    title->setStyleSheet("color: #dc3545;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);
    mainLayout->addSpacing(10);

    admin_reg_name = new QLineEdit(); admin_reg_name->setPlaceholderText("Full Name");
    admin_reg_dob = new QLineEdit(); admin_reg_dob->setPlaceholderText("DD-MM-YYYY");
    admin_reg_education = new QLineEdit(); admin_reg_education->setPlaceholderText("Highest Degree");
    admin_reg_userId = new QLineEdit();
    admin_reg_password = new QLineEdit(); admin_reg_password->setEchoMode(QLineEdit::Password);
    admin_reg_mobile = new QLineEdit();
    QGroupBox *adminGroup = new QGroupBox("Admin Details");
    QFormLayout *aLayout = new QFormLayout(adminGroup);
    aLayout->addRow("Full Name:", admin_reg_name);
    aLayout->addRow("Date of Birth:", admin_reg_dob);
    aLayout->addRow("Education Level:", admin_reg_education);
    aLayout->addRow("Admin ID:", admin_reg_userId);
    aLayout->addRow("Password:", admin_reg_password);
    aLayout->addRow("Mobile Number:", admin_reg_mobile);
    mainLayout->addWidget(adminGroup);
    mainLayout->addSpacing(20);

    QPushButton *regButton = new QPushButton("🔑 Register Admin Account");
    regButton->setObjectName("SecondaryButton");
    QPushButton *backButton = new QPushButton("⬅️ Back to Main Menu");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(backButton);
    buttonLayout->addWidget(regButton);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    connect(regButton, &QPushButton::clicked, this, &MainWindow::performAdminRegistration);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(contentContainer);

    QWidget *finalWidget = new QWidget();
    QVBoxLayout *finalLayout = new QVBoxLayout(finalWidget);
    finalLayout->addWidget(scrollArea);
    finalLayout->setContentsMargins(0, 0, 0, 0);

    return finalWidget;
}


QWidget* MainWindow::createUserLoginScreen() {
    QWidget *widget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(widget);
    mainLayout->setContentsMargins(100, 100, 100, 100);

    QLabel *title = new QLabel("Applicant Login");
    title->setObjectName("Title");
    title->setStyleSheet("color: #28a745;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    login_userId = new QLineEdit();
    login_password = new QLineEdit();
    login_password->setEchoMode(QLineEdit::Password);

    QGroupBox *loginGroup = new QGroupBox("Enter Credentials");
    QFormLayout *lLayout = new QFormLayout(loginGroup);
    lLayout->addRow("User ID:", login_userId);
    lLayout->addRow("Password:", login_password);
    mainLayout->addWidget(loginGroup);
    mainLayout->addSpacing(20);
    QPushButton *loginButton = new QPushButton("➡️ Login to Portal");
    QPushButton *backButton = new QPushButton("⬅️ Back to Main Menu");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(backButton);
    buttonLayout->addWidget(loginButton);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, &MainWindow::performUserLogin);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);

    return widget;
}

QWidget* MainWindow::createAdminLoginScreen() {
    QWidget *widget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(widget);
    mainLayout->setContentsMargins(100, 100, 100, 100);

    QLabel *title = new QLabel("Administrator Login");
    title->setObjectName("Title");
    title->setStyleSheet("color: #dc3545;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    adminLogin_userId = new QLineEdit();
    adminLogin_password = new QLineEdit();
    adminLogin_password->setEchoMode(QLineEdit::Password);

    QGroupBox *loginGroup = new QGroupBox("Enter Admin Credentials");
    QFormLayout *lLayout = new QFormLayout(loginGroup);
    lLayout->addRow("Admin ID:", adminLogin_userId);
    lLayout->addRow("Password:", adminLogin_password);

    mainLayout->addWidget(loginGroup);
    mainLayout->addSpacing(20);

    QPushButton *loginButton = new QPushButton("➡️ Login to Admin Portal");
    loginButton->setObjectName("SecondaryButton");
    QPushButton *backButton = new QPushButton("⬅️ Back to Main Menu");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(backButton);
    buttonLayout->addWidget(loginButton);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();

    connect(loginButton, &QPushButton::clicked, this, &MainWindow::performAdminLogin);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);

    return widget;
}

QWidget* MainWindow::createPostLoginUserScreen() {
    QWidget *widget = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(widget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    QFrame *sidebar = new QFrame();
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(280);
    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

    QLabel *header = new QLabel("Applicant Portal");
    header->setStyleSheet("color: #007bff; font-size: 18pt; font-weight: bold; margin-bottom: 25px;");
    sidebarLayout->addWidget(header);
    auto navButton = [&](const QString &text, void (MainWindow::*slot)(), const QString& icon) {
        QPushButton *btn = new QPushButton(icon + "  " + text);
        connect(btn, &QPushButton::clicked, this, slot);
        sidebarLayout->addWidget(btn);
    };

    navButton("Apply for Citizenship", &MainWindow::applyForCitizenship, "📝");
    navButton("Application Status", &MainWindow::viewApplicationStatus, "🔎");

    sidebarLayout->addStretch();

    QPushButton *logoutButton = new QPushButton("🚪 Log Out");
    logoutButton->setObjectName("DangerButton");
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);
    sidebarLayout->addWidget(logoutButton);

// for the seperataion between sidebar and main part//
    QFrame *contentFrame = new QFrame();
    contentFrame->setObjectName("MainContent");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentFrame);
    contentLayout->setContentsMargins(40, 30, 40, 30);

    QLabel *title = new QLabel("Dashboard Overview");
    title->setObjectName("Title");
    title->setStyleSheet("font-size: 24pt; color: #34495e;");
    contentLayout->addWidget(title);

    QLabel *welcome = new QLabel("Hello, User.");
    welcome->setStyleSheet("font-size: 14pt; color: #6c757d; margin-bottom: 30px;");
    contentLayout->addWidget(welcome);

    QGroupBox *statusGroup = new QGroupBox("Current Application Status");
    statusGroup->setObjectName("Current Application Status");
    QVBoxLayout *statusLayout = new QVBoxLayout(statusGroup);

    QLabel *statusLabel = new QLabel("<span style='color:#ffc107; font-weight:bold;'>Status: Loading...</span>");
    statusLabel->setTextFormat(Qt::RichText);
    statusLayout->addWidget(statusLabel);
    statusGroup->setMinimumHeight(150);
    contentLayout->addWidget(statusGroup);

    contentLayout->addStretch();

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(contentFrame);

    return widget;
}

QWidget* MainWindow::createAdminDashboardScreen() {
    QWidget *widget = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(widget);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // --- LEFT SIDEBAR (Navigation) ---
    QFrame *sidebar = new QFrame();
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(280);
    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

    QLabel *header = new QLabel("Admin Portal");
    header->setStyleSheet("color: #dc3545; font-size: 18pt; font-weight: bold; margin-bottom: 25px;");
    sidebarLayout->addWidget(header);

    QPushButton *dashboardBtn = new QPushButton("📊 Dashboard Overview");
    dashboardBtn->setStyleSheet("background-color: #495057;");
    sidebarLayout->addWidget(dashboardBtn);

    sidebarLayout->addStretch();

    QPushButton *logoutButton = new QPushButton("🚪 Log Out");
    logoutButton->setObjectName("DangerButton");
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::showMainMenu);
    sidebarLayout->addWidget(logoutButton);


    QFrame *contentFrame = new QFrame();
    contentFrame->setObjectName("MainContent");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentFrame);

    QLabel *title = new QLabel("Application Review Center");
    title->setObjectName("Title");
    title->setStyleSheet("font-size: 24pt; color: #dc3545;");
    contentLayout->addWidget(title);

    QTabWidget *tabWidget = new QTabWidget();

    QWidget *viewTab = new QWidget();
    QVBoxLayout *viewLayout = new QVBoxLayout(viewTab);
    QPushButton *viewAppsButton = new QPushButton("📋 View Full Application Summary");
    viewAppsButton->setObjectName("SecondaryButton");
    viewLayout->addWidget(new QLabel("Review applicants based on their submission status."));
    viewLayout->addWidget(viewAppsButton);
    viewLayout->addStretch();
    connect(viewAppsButton, &QPushButton::clicked, this, &MainWindow::viewApplicationsAdmin);
    tabWidget->addTab(viewTab, "1. Review Summary");

    QWidget *actionTab = new QWidget();
    QVBoxLayout *actionLayout = new QVBoxLayout(actionTab);

    QGroupBox *approvalGroup = new QGroupBox("Application Action");
    QFormLayout *approvalForm = new QFormLayout(approvalGroup);

    admin_approvalId = new QLineEdit();
    admin_approvalId->setPlaceholderText("Enter User ID...");

    QPushButton *loadBtn = new QPushButton("🔎 Load & Process Application");
    loadBtn->setObjectName("SecondaryButton");

    approvalForm->addRow("User ID:", admin_approvalId);
    approvalForm->addRow("", loadBtn);

    actionLayout->addWidget(approvalGroup);
    actionLayout->addStretch();
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::approveOrReject);
    tabWidget->addTab(actionTab, "2. Approve/Reject");

    contentLayout->addWidget(tabWidget);
    contentLayout->addStretch();

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(contentFrame);

    return widget;
}

QWidget* MainWindow::createApplicationFormScreen() {
    QWidget *contentContainer = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(contentContainer);

    QLabel *title = new QLabel("Citizenship Application Form");
    title->setObjectName("Title");
    title->setStyleSheet("color: #28a745;");
    layout->addWidget(title);

    QGroupBox *infoGroup = new QGroupBox("Final Submission Confirmation");
    QVBoxLayout *infoLayout = new QVBoxLayout(infoGroup);

    QLabel *instruction = new QLabel("Your registration data is being used for this application. Please confirm your readiness to submit.");
    infoLayout->addWidget(instruction);

    QTextEdit *declaration = new QTextEdit();
    declaration->setPlainText("I hereby declare that all information provided during registration is true and accurate. Submitting this form finalizes my application for review.");
    declaration->setReadOnly(true);
    declaration->setMaximumHeight(100);
    infoLayout->addWidget(declaration);

    layout->addWidget(infoGroup);
    layout->addStretch();

    QPushButton *submitButton = new QPushButton("✅ Submit Final Application");
    QPushButton *backButton = new QPushButton("⬅️ Back to Dashboard");
    backButton->setObjectName("SecondaryButton");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(backButton);
    buttonLayout->addWidget(submitButton);

    layout->addLayout(buttonLayout);

    connect(submitButton, &QPushButton::clicked, this, &MainWindow::showPostLoginUser);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::showPostLoginUser);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(contentContainer);

    QWidget *finalWidget = new QWidget();
    QVBoxLayout *finalLayout = new QVBoxLayout(finalWidget);
    finalLayout->addWidget(scrollArea);

    return finalWidget;
}


void MainWindow::showMainMenu() { stack->setCurrentIndex(0); setWindowTitle("Main Menu"); }
void MainWindow::showUserRegistration() { stack->setCurrentIndex(1); setWindowTitle("User Registration"); }
void MainWindow::showAdminRegistration() { stack->setCurrentIndex(2); setWindowTitle("Admin Registration"); }
void MainWindow::showUserLogin() { stack->setCurrentIndex(3); setWindowTitle("User Login"); }
void MainWindow::showAdminLogin() { stack->setCurrentIndex(4); setWindowTitle("Admin Login"); }

void MainWindow::updateUserDashboardUI() {
    std::ifstream userFile("users.txt");
    User user_record;

    if (userFile.is_open()) {
        while (read_user_record(userFile, user_record)) {
            if (currentUser.user_id == user_record.user_id) {
                currentUser = user_record;
                break;
            }
        }
        userFile.close();
    }

    QWidget* dashboard = stack->widget(5);
    if (!dashboard) return;

    QGroupBox* statusGroup = dashboard->findChild<QGroupBox*>("Current Application Status");
    if (statusGroup) {
        QLabel* statusLabel = statusGroup->findChild<QLabel*>();
        if (statusLabel) {
            QString currentStatus = QString::fromStdString(currentUser.status);
            QString color = (currentStatus == "Approved") ? "#28a745" :
                                (currentStatus == "Rejected") ? "#dc3545" : "#ffc107";

            statusLabel->setText(QString("<span style='color:%1; font-weight:bold;'>Status: %2</span>. Use the sidebar to interact.")
                                     .arg(color).arg(currentStatus));
        }
    }

    QList<QLabel*> labels = dashboard->findChildren<QLabel*>();
    if (labels.size() > 1) {
        labels[1]->setText(QString("Hello, %1. Your unique User ID is %2.")
                               .arg(QString::fromStdString(currentUser.first_name))
                               .arg(QString::fromStdString(currentUser.user_id)));
    }
}

void MainWindow::showPostLoginUser() {
    updateUserDashboardUI();
    stack->setCurrentIndex(5);
    setWindowTitle("User Dashboard");
}
void MainWindow::showAdminDashboard() { stack->setCurrentIndex(6); setWindowTitle("Admin Dashboard"); }
void MainWindow::applyForCitizenship() { stack->setCurrentIndex(7); setWindowTitle("Apply for Citizenship"); }


void MainWindow::performUserRegistration() {
    User newUser;
    newUser.first_name = reg_firstName->text().trimmed().toStdString();
    newUser.last_name = reg_lastName->text().trimmed().toStdString();
    newUser.dob = reg_dob->text().trimmed().toStdString();
    newUser.temp_address = reg_tempAddr->text().trimmed().toStdString();
    newUser.perm_address = reg_permAddr->text().trimmed().toStdString();
    newUser.gender = reg_gender->text().trimmed().toStdString();
    newUser.father_first_name = reg_fatherFirst->text().trimmed().toStdString();
    newUser.father_last_name = reg_fatherLast->text().trimmed().toStdString();
    newUser.mother_first_name = reg_motherFirst->text().trimmed().toStdString();
    newUser.mother_last_name = reg_motherLast->text().trimmed().toStdString();
    newUser.user_id = reg_userId->text().trimmed().toStdString();
    newUser.password = reg_password->text().toStdString();
    newUser.citizenship_type = reg_citizenshipType->currentText().toStdString();
    newUser.status = "Pending";

    if (newUser.user_id.empty() || newUser.password.empty() || newUser.dob.empty()) {
        QMessageBox::critical(this, "Error", "User ID, Password, and DOB cannot be empty.");
        return;
    }
    if (!validate_age(newUser.dob)) {
        QMessageBox::critical(this, "Error", "You must be 16 years or older to register.");
        return;
    }

    std::ofstream userFile("users.txt", std::ios::app);
    if (!userFile.is_open()) {
        QMessageBox::critical(this, "File Error", "Error opening users.txt for writing.");
        return;
    }

    newUser.write(userFile);
    userFile.close();

    QMessageBox::information(this, "Success", "Registration Successful! Your application is Pending.");
    showMainMenu();
}

void MainWindow::performAdminRegistration() {
    Admin newAdmin;
    newAdmin.name = admin_reg_name->text().toStdString();
    newAdmin.dob = admin_reg_dob->text().toStdString();
    newAdmin.education_level = admin_reg_education->text().toStdString();
    newAdmin.user_id = admin_reg_userId->text().trimmed().toStdString();
    newAdmin.password = admin_reg_password->text().toStdString();
    newAdmin.mobile_number = admin_reg_mobile->text().toStdString();

    if (newAdmin.user_id.empty() || newAdmin.password.empty() || newAdmin.name.empty()) {
        QMessageBox::critical(this, "Error", "Name, Admin ID, and Password cannot be empty.");
        return;
    }

    std::ofstream adminFile("admins.txt", std::ios::app);
    if (!adminFile.is_open()) {
        QMessageBox::critical(this, "File Error", "Error opening admins.txt for writing.");
        return;
    }
    newAdmin.write(adminFile);
    adminFile.close();

    QMessageBox::information(this, "Success", "Admin Registration Successful! You can now log in.");

    admin_reg_name->clear();
    admin_reg_dob->clear();
    admin_reg_education->clear();
    admin_reg_userId->clear();
    admin_reg_password->clear();
    admin_reg_mobile->clear();

    showMainMenu();
}


void MainWindow::performUserLogin() {
    std::string id = login_userId->text().trimmed().toStdString();
    std::string password = login_password->text().toStdString();
    bool found = false;

    std::ifstream userFile("users.txt");
    User user_record;

    login_userId->clear();
    login_password->clear();

    if (!userFile.is_open()) {
        QMessageBox::critical(this, "File Error", "User database file not found. Please register first.");
        return;
    }

    while (read_user_record(userFile, user_record)) {
        if (id == user_record.user_id && password == user_record.password) {
            currentUser = user_record;
            found = true;
            break;
        }
    }
    userFile.close();

    if (found) {
        showPostLoginUser();
    } else {
        QMessageBox::critical(this, "Login Failed", "Invalid User ID or Password.");
    }
}

void MainWindow::performAdminLogin() {
    std::string id = adminLogin_userId->text().trimmed().toStdString();
    std::string password = adminLogin_password->text().toStdString();
    bool found = false;

    std::ifstream adminFile("admins.txt");
    Admin admin_record;

    adminLogin_userId->clear();
    adminLogin_password->clear();

    if (!adminFile.is_open()) {
        QMessageBox::critical(this, "File Error", "Admin database file not found. Please register an admin first.");
        return;
    }

    while (read_admin_record(adminFile, admin_record)) {
        if (id == admin_record.user_id && password == admin_record.password) {
            currentAdmin = admin_record;
            found = true;
            break;
        }
    }
    adminFile.close();

    if (found) {
        showAdminDashboard();
    } else {
        QMessageBox::critical(this, "Login Failed", "Invalid Admin ID or Password.");
    }
}

void MainWindow::viewApplicationStatus()
{
    QString currentStatus = QString::fromStdString(currentUser.status);
    QMessageBox::information(this, "Application Status",
                             QString("User ID: %1\nStatus: %2")
                                 .arg(QString::fromStdString(currentUser.user_id))
                                 .arg(currentStatus));
}

void MainWindow::viewApplicationsAdmin()
{
    std::ifstream userFile("users.txt");
    if (!userFile.is_open()) {
        QMessageBox::critical(this, "File Error", "User file not found.");
        return;
    }

    QString display = "User Applications (Name, ID, Status):\n";
    display += "------------------------------------------------------------------\n";
    User user_record;

    while (read_user_record(userFile, user_record))
    {
        display += QString("%1 %2 (ID: %3, Status: %4)\n")
                       .arg(QString::fromStdString(user_record.first_name))
                       .arg(QString::fromStdString(user_record.last_name))
                       .arg(QString::fromStdString(user_record.user_id))
                       .arg(QString::fromStdString(user_record.status));
    }

    QMessageBox::information(this, "All Applications", display);
    userFile.close();
}

void MainWindow::approveOrReject()
{
    std::string id_to_update = admin_approvalId->text().trimmed().toStdString();
    admin_approvalId->clear();

    if (id_to_update.empty())
    {
        QMessageBox::warning(this, "Input Required", "Please enter a User ID in the field.");
        return;
    }

    std::ifstream userFile("users.txt");
    std::ofstream tempFile("temp_users.txt");

    if (!userFile.is_open() || !tempFile.is_open())
    {
        QMessageBox::critical(this, "File Error", "Error opening files for update.");
        return;
    }

    User user_record;
    bool found = false;

    while (read_user_record(userFile, user_record)) {
        if (user_record.user_id == id_to_update) {
            found = true;

            QString details = QString("User ID: %1\nName: %2 %3\nStatus: %4\n\nChoose Action:")
                                  .arg(QString::fromStdString(user_record.user_id))
                                  .arg(QString::fromStdString(user_record.first_name))
                                  .arg(QString::fromStdString(user_record.last_name))
                                  .arg(QString::fromStdString(user_record.status));

            QMessageBox msgBox(this);
            msgBox.setWindowTitle("Approve/Reject Application");
            msgBox.setText(details);
            QPushButton *approveBtn = msgBox.addButton("Approve", QMessageBox::YesRole);
            QPushButton *rejectBtn = msgBox.addButton("Reject", QMessageBox::NoRole);
            msgBox.addButton("Cancel", QMessageBox::RejectRole);
            msgBox.exec();

            if (msgBox.clickedButton() == approveBtn)
            {
                user_record.status = "Approved";
                QMessageBox::information(this, "Success", "Application Approved!");
            } else if (msgBox.clickedButton() == rejectBtn) {
                user_record.status = "Rejected";
                QMessageBox::information(this, "Success", "Application Rejected.");
            } else
            {
                QMessageBox::warning(this, "Action Canceled", "No change was made to the record.");
            }
        }

        user_record.write(tempFile);
    }

    userFile.close();
    tempFile.close();

    if (found) {
        std::remove("users.txt");
        std::rename("temp_users.txt", "users.txt");
    } else
    {
        QMessageBox::critical(this, "Error", "User ID not found!");
        std::remove("temp_users.txt");
    }
}

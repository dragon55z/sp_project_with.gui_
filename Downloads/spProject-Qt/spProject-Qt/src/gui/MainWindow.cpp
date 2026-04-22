#include "MainWindow.h"
#include "LoginDialog.h"
#include "DashboardWidget.h"
#include "TeamsWidget.h"
#include "JudgesWidget.h"
#include "EvaluationsWidget.h"
#include "RegisterTeamWidget.h"
#include "AddEvaluationWidget.h"

#include <QFrame>
#include <QSpacerItem>
#include <QMessageBox>
#include <QPropertyAnimation>

static const QString STYLE_MAIN = R"(
QMainWindow, QWidget#central {
    background: #0f1117;
    color: #e2e8f0;
}
QWidget#sidebar {
    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
        stop:0 #1a1f2e, stop:1 #141824);
    border-right: 1px solid #1e2d40;
    min-width: 220px;
    max-width: 220px;
}
QPushButton#navBtn {
    background: transparent;
    color: #94a3b8;
    border: none;
    border-right: 3px solid transparent;
    text-align: right;
    padding: 10px 14px;
    font-size: 13px;
    font-family: 'Segoe UI', Arial;
    border-radius: 0px;
}
QPushButton#navBtn:hover {
    background: rgba(245,158,11,0.08);
    color: #e2e8f0;
}
QPushButton#navBtn[active="true"] {
    background: rgba(245,158,11,0.15);
    color: #f59e0b;
    border-right: 3px solid #f59e0b;
    font-weight: bold;
}
QPushButton#loginBtn {
    background: rgba(245,158,11,0.1);
    color: #f59e0b;
    border: 1px solid rgba(245,158,11,0.3);
    border-radius: 8px;
    padding: 9px 14px;
    font-size: 13px;
    text-align: right;
}
QPushButton#loginBtn:hover { background: rgba(245,158,11,0.2); }
QPushButton#logoutBtn {
    background: transparent;
    color: #ef4444;
    border: none;
    font-size: 11px;
    padding: 2px 0px;
    text-align: right;
}
QPushButton#logoutBtn:hover { color: #fca5a5; }
QLabel#logoTitle {
    color: #f1f5f9;
    font-size: 14px;
    font-weight: bold;
}
QLabel#logoSub {
    color: #64748b;
    font-size: 11px;
}
QLabel#userLabel {
    color: #e2e8f0;
    font-size: 12px;
    font-weight: bold;
}
QLabel#toast {
    background: #10b981;
    color: white;
    border-radius: 10px;
    padding: 10px 20px;
    font-size: 13px;
    font-weight: bold;
}
QLabel#toastError {
    background: #ef4444;
    color: white;
    border-radius: 10px;
    padding: 10px 20px;
    font-size: 13px;
    font-weight: bold;
}
)";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("🎯 Virtual Hackathon Manager");
    setMinimumSize(1100, 700);
    resize(1200, 750);
    setStyleSheet(STYLE_MAIN);
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget(this);
    m_centralWidget->setObjectName("central");
    setCentralWidget(m_centralWidget);

    m_mainLayout = new QHBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(0,0,0,0);
    m_mainLayout->setSpacing(0);

    setupSidebar();
    setupPages();

    // Toast (floating label at bottom center)
    m_toast = new QLabel(this);
    m_toast->setObjectName("toast");
    m_toast->setAlignment(Qt::AlignCenter);
    m_toast->hide();

    m_toastTimer = new QTimer(this);
    m_toastTimer->setSingleShot(true);
    connect(m_toastTimer, &QTimer::timeout, m_toast, &QLabel::hide);
}

void MainWindow::setupSidebar()
{
    m_sidebar = new QWidget(m_centralWidget);
    m_sidebar->setObjectName("sidebar");

    m_sidebarLayout = new QVBoxLayout(m_sidebar);
    m_sidebarLayout->setContentsMargins(0, 0, 0, 0);
    m_sidebarLayout->setSpacing(0);

    // ── Logo section ──────────────────────────────────────
    QWidget *logoSection = new QWidget;
    logoSection->setStyleSheet("border-bottom: 1px solid #1e2d40; padding: 0;");
    QHBoxLayout *logoLayout = new QHBoxLayout(logoSection);
    logoLayout->setContentsMargins(14, 18, 14, 18);
    logoLayout->setSpacing(10);

    QLabel *logoIcon = new QLabel("🎯");
    logoIcon->setStyleSheet(
        "font-size: 22px; background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "stop:0 #f59e0b, stop:1 #ef4444); border-radius: 8px; padding: 4px 6px;"
        "color: white; border: none;");
    logoIcon->setFixedSize(38, 38);
    logoIcon->setAlignment(Qt::AlignCenter);

    QWidget *logoText = new QWidget;
    QVBoxLayout *logoTextLayout = new QVBoxLayout(logoText);
    logoTextLayout->setContentsMargins(0,0,0,0);
    logoTextLayout->setSpacing(1);
    m_logoLabel = new QLabel("Hackathon Mgr");
    m_logoLabel->setObjectName("logoTitle");
    m_logoSubLabel = new QLabel("نظام الهاكاثون");
    m_logoSubLabel->setObjectName("logoSub");
    logoTextLayout->addWidget(m_logoLabel);
    logoTextLayout->addWidget(m_logoSubLabel);

    logoLayout->addWidget(logoIcon);
    logoLayout->addWidget(logoText);
    m_sidebarLayout->addWidget(logoSection);

    // ── Nav buttons ───────────────────────────────────────
    QWidget *navWidget = new QWidget;
    QVBoxLayout *navLayout = new QVBoxLayout(navWidget);
    navLayout->setContentsMargins(8, 12, 8, 12);
    navLayout->setSpacing(2);

    QStringList navItems = {
        "📊  Dashboard",
        "👥  Teams",
        "⚖️  Judges",
        "📋  Evaluations",
        "➕  Register Team",
        "✍️  Add Evaluation  🔒"
    };

    for (int i = 0; i < navItems.size(); ++i) {
        QPushButton *btn = new QPushButton(navItems[i], navWidget);
        btn->setObjectName("navBtn");
        btn->setProperty("active", i == 0);
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, [this, i]{ onNavClicked(i); });
        m_navBtns.append(btn);
        navLayout->addWidget(btn);
    }
    navLayout->addStretch();
    m_sidebarLayout->addWidget(navWidget, 1);

    // ── Login / User section ──────────────────────────────
    QWidget *bottomSection = new QWidget;
    bottomSection->setStyleSheet("border-top: 1px solid #1e2d40;");
    QVBoxLayout *bottomLayout = new QVBoxLayout(bottomSection);
    bottomLayout->setContentsMargins(8, 10, 8, 10);

    // Login button
    m_loginBtn = new QPushButton("🔑  تسجيل دخول أدمن", bottomSection);
    m_loginBtn->setObjectName("loginBtn");
    m_loginBtn->setCursor(Qt::PointingHandCursor);
    connect(m_loginBtn, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    bottomLayout->addWidget(m_loginBtn);

    // User widget (shown when logged in)
    m_userWidget = new QWidget(bottomSection);
    QHBoxLayout *userLayout = new QHBoxLayout(m_userWidget);
    userLayout->setContentsMargins(6, 4, 6, 4);
    QLabel *avatar = new QLabel("A");
    avatar->setStyleSheet(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #10b981,stop:1 #3b82f6);"
        "color:white; border-radius:14px; font-weight:bold; font-size:14px;");
    avatar->setFixedSize(28, 28);
    avatar->setAlignment(Qt::AlignCenter);
    QWidget *userInfo = new QWidget;
    QVBoxLayout *infoL = new QVBoxLayout(userInfo);
    infoL->setContentsMargins(0,0,0,0); infoL->setSpacing(0);
    m_userLabel = new QLabel("Admin");
    m_userLabel->setObjectName("userLabel");
    m_logoutBtn = new QPushButton("تسجيل خروج");
    m_logoutBtn->setObjectName("logoutBtn");
    m_logoutBtn->setCursor(Qt::PointingHandCursor);
    connect(m_logoutBtn, &QPushButton::clicked, this, [this]{ setLoggedIn(false); });
    infoL->addWidget(m_userLabel);
    infoL->addWidget(m_logoutBtn);
    userLayout->addWidget(avatar);
    userLayout->addWidget(userInfo);
    m_userWidget->hide();
    bottomLayout->addWidget(m_userWidget);

    m_sidebarLayout->addWidget(bottomSection);
    m_mainLayout->addWidget(m_sidebar);
}

void MainWindow::setupPages()
{
    // Right side: header + stacked pages
    QWidget *rightSide = new QWidget(m_centralWidget);
    rightSide->setStyleSheet("background: #0f1117;");
    QVBoxLayout *rightLayout = new QVBoxLayout(rightSide);
    rightLayout->setContentsMargins(0,0,0,0);
    rightLayout->setSpacing(0);

    // Header bar
    QWidget *header = new QWidget;
    header->setFixedHeight(56);
    header->setStyleSheet("background:#12151f; border-bottom:1px solid #1e2d40;");
    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24,0,24,0);
    QLabel *pageTitle = new QLabel("Dashboard");
    pageTitle->setObjectName("pageTitle");
    pageTitle->setStyleSheet("color:#f1f5f9; font-size:18px; font-weight:bold;");
    headerLayout->addWidget(pageTitle);
    headerLayout->addStretch();

    // Connect nav to update header title
    QStringList titles = {"Dashboard","Teams","Judges","Evaluations","Register Team","Add Evaluation"};
    for (int i = 0; i < m_navBtns.size(); ++i) {
        connect(m_navBtns[i], &QPushButton::clicked, this, [pageTitle, titles, i]{
            pageTitle->setText(titles[i]);
        });
    }

    rightLayout->addWidget(header);

    // Stacked widget
    m_stack = new QStackedWidget(rightSide);
    m_stack->setStyleSheet("background:#0f1117;");

    m_dashboard    = new DashboardWidget(this);
    m_teams        = new TeamsWidget(this);
    m_judges       = new JudgesWidget(this);
    m_evaluations  = new EvaluationsWidget(this);
    m_registerTeam = new RegisterTeamWidget(this);
    m_addEval      = new AddEvaluationWidget(this);

    m_stack->addWidget(m_dashboard);
    m_stack->addWidget(m_teams);
    m_stack->addWidget(m_judges);
    m_stack->addWidget(m_evaluations);
    m_stack->addWidget(m_registerTeam);
    m_stack->addWidget(m_addEval);

    rightLayout->addWidget(m_stack, 1);
    m_mainLayout->addWidget(rightSide, 1);

    // Wire child signals
    connect(m_registerTeam, &RegisterTeamWidget::teamRegistered, this, [this](const QString &msg){
        m_teams->refresh();
        m_dashboard->refresh();
        showToast(msg, true);
        onNavClicked(1);
    });
    connect(m_addEval, &AddEvaluationWidget::evalAdded, this, [this](const QString &msg){
        m_evaluations->refresh();
        m_dashboard->refresh();
        showToast(msg, true);
        onNavClicked(3);
    });
}

void MainWindow::onNavClicked(int index)
{
    // Add Evaluation requires login
    if (index == 5 && !m_isLoggedIn) {
        showToast("🔒 يجب تسجيل الدخول كأدمن أولاً", false);
        onLoginClicked();
        return;
    }
    m_stack->setCurrentIndex(index);
    m_currentPage = index;
    updateNavStyles(index);

    // Refresh page data
    if (index == 0) m_dashboard->refresh();
    else if (index == 1) m_teams->refresh();
    else if (index == 2) m_judges->refresh();
    else if (index == 3) m_evaluations->refresh();
    else if (index == 5) m_addEval->refresh();
}

void MainWindow::onLoginClicked()
{
    LoginDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        setLoggedIn(true);
        showToast("✅ تم تسجيل الدخول بنجاح!");
    }
}

void MainWindow::setLoggedIn(bool state)
{
    m_isLoggedIn = state;
    m_loginBtn->setVisible(!state);
    m_userWidget->setVisible(state);

    // Update lock icon on Add Evaluation button
    m_navBtns[5]->setText(state ? "✍️  Add Evaluation" : "✍️  Add Evaluation  🔒");
    m_addEval->setAdminMode(state);
}

void MainWindow::updateNavStyles(int active)
{
    for (int i = 0; i < m_navBtns.size(); ++i) {
        m_navBtns[i]->setProperty("active", i == active);
        m_navBtns[i]->style()->unpolish(m_navBtns[i]);
        m_navBtns[i]->style()->polish(m_navBtns[i]);
    }
}

void MainWindow::showToast(const QString &msg, bool success)
{
    m_toast->setText(msg);
    m_toast->setObjectName(success ? "toast" : "toastError");
    m_toast->setStyleSheet(success
        ? "background:#10b981;color:white;border-radius:10px;padding:10px 20px;font-size:13px;font-weight:bold;"
        : "background:#ef4444;color:white;border-radius:10px;padding:10px 20px;font-size:13px;font-weight:bold;");
    m_toast->adjustSize();
    int x = (width() - m_toast->width()) / 2;
    int y = height() - m_toast->height() - 30;
    m_toast->move(x, y);
    m_toast->show();
    m_toast->raise();
    m_toastTimer->start(3000);
}
void MainWindow::onLogoutClicked()
{
    setLoggedIn(false);

}

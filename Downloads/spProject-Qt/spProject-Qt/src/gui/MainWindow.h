#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QTimer>

class DashboardWidget;
class TeamsWidget;
class JudgesWidget;
class EvaluationsWidget;
class RegisterTeamWidget;
class AddEvaluationWidget;
class LoginDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    bool isAdminLoggedIn() const { return m_isLoggedIn; }

private slots:
    void onNavClicked(int index);
    void onLoginClicked();
    void onLogoutClicked();
    void setLoggedIn(bool state);
    void showToast(const QString &msg, bool success = true);

private:
    void setupUI();
    void setupSidebar();
    void setupPages();
    void updateNavStyles(int active);

    // Layout
    QWidget        *m_centralWidget;
    QHBoxLayout    *m_mainLayout;

    // Sidebar
    QWidget        *m_sidebar;
    QVBoxLayout    *m_sidebarLayout;
    QLabel         *m_logoLabel;
    QLabel         *m_logoSubLabel;
    QList<QPushButton*> m_navBtns;
    QPushButton    *m_loginBtn;
    QLabel         *m_userLabel;
    QPushButton    *m_logoutBtn;
    QWidget        *m_userWidget;

    // Pages
    QStackedWidget    *m_stack;
    DashboardWidget   *m_dashboard;
    TeamsWidget       *m_teams;
    JudgesWidget      *m_judges;
    EvaluationsWidget *m_evaluations;
    RegisterTeamWidget   *m_registerTeam;
    AddEvaluationWidget  *m_addEval;

    // Toast
    QLabel  *m_toast;
    QTimer  *m_toastTimer;

    bool m_isLoggedIn = false;
    int  m_currentPage = 0;
};

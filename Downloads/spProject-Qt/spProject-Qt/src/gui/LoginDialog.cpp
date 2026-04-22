#include "LoginDialog.h"
#include "../../src/projectLogic/auth.hpp"
#include "../../src/config/config.hpp"
#include <QGraphicsDropShadowEffect>

static const QString DIALOG_STYLE = R"(
QDialog {
    background: #1a1f2e;
    border-radius: 16px;
}
QLabel#titleLabel {
    color: #f1f5f9;
    font-size: 20px;
    font-weight: bold;
    font-family: 'Segoe UI';
}
QLabel#subLabel {
    color: #64748b;
    font-size: 12px;
}
QLabel#fieldLabel {
    color: #94a3b8;
    font-size: 12px;
    font-weight: bold;
}
QLabel#errorLabel {
    color: #ef4444;
    font-size: 12px;
}
QLineEdit {
    background: #12151f;
    color: #e2e8f0;
    border: 1px solid #2d3748;
    border-radius: 8px;
    padding: 10px 14px;
    font-size: 13px;
    font-family: 'Segoe UI';
}
QLineEdit:focus {
    border: 1px solid #f59e0b;
}
QPushButton#loginBtn {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #f59e0b, stop:1 #ef4444);
    color: white;
    border: none;
    border-radius: 10px;
    padding: 12px;
    font-size: 14px;
    font-weight: bold;
    font-family: 'Segoe UI';
}
QPushButton#loginBtn:hover { opacity: 0.9; }
QPushButton#cancelBtn {
    background: transparent;
    color: #94a3b8;
    border: 1px solid #2d3748;
    border-radius: 10px;
    padding: 10px;
    font-size: 13px;
    font-family: 'Segoe UI';
}
QPushButton#cancelBtn:hover { background: #1e2d40; }
)";

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("تسجيل دخول الأدمن");
    setFixedSize(380, 420);
    setStyleSheet(DIALOG_STYLE);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(14);

    // Icon + title
    QLabel *icon = new QLabel("🔑");
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet("font-size: 42px; background: transparent;");
    layout->addWidget(icon);

    QLabel *title = new QLabel("تسجيل دخول الأدمن");
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel *sub = new QLabel("أدخل بيانات الدخول للمتابعة");
    sub->setObjectName("subLabel");
    sub->setAlignment(Qt::AlignCenter);
    layout->addWidget(sub);

    layout->addSpacing(6);

    // Username
    QLabel *userLbl = new QLabel("اسم المستخدم");
    userLbl->setObjectName("fieldLabel");
    layout->addWidget(userLbl);
    m_usernameEdit = new QLineEdit;
    m_usernameEdit->setPlaceholderText("username");
    layout->addWidget(m_usernameEdit);

    // Password
    QLabel *passLbl = new QLabel("كلمة المرور");
    passLbl->setObjectName("fieldLabel");
    layout->addWidget(passLbl);
    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setPlaceholderText("password");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::attemptLogin);
    layout->addWidget(m_passwordEdit);

    // Error label
    m_errorLabel = new QLabel("");
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_errorLabel);

    // Buttons
    m_loginBtn = new QPushButton("دخول");
    m_loginBtn->setObjectName("loginBtn");
    m_loginBtn->setCursor(Qt::PointingHandCursor);
    connect(m_loginBtn, &QPushButton::clicked, this, &LoginDialog::attemptLogin);
    layout->addWidget(m_loginBtn);

    m_cancelBtn = new QPushButton("إلغاء");
    m_cancelBtn->setObjectName("cancelBtn");
    m_cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    layout->addWidget(m_cancelBtn);
}

void LoginDialog::attemptLogin()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_errorLabel->setText("⚠️ يرجى ملء جميع الحقول");
        return;
    }

    Response res = loginAdmin(username.toStdString(), password.toStdString());

    switch (res.status_) {
    case Status::STATUS_200_OK:
        accept();
        break;
    case Status::STATUS_401_UNAUTHORIZED:
        m_errorLabel->setText("❌ كلمة المرور خاطئة");
        m_passwordEdit->clear();
        break;
    case Status::STATUS_404_NOT_FOUND:
        m_errorLabel->setText("❌ اسم المستخدم غير موجود");
        break;
    default:
        m_errorLabel->setText("❌ خطأ في تسجيل الدخول");
        break;
    }
}

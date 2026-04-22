#include "RegisterTeamWidget.h"
#include "../../src/projectLogic/crud.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFormLayout>

static const QString FORM_STYLE = R"(
QWidget#formCard {
    background: #1a1f2e;
    border-radius: 16px;
    border: 1px solid #1e2d40;
}
QLabel#formTitle {
    color: #f1f5f9;
    font-size: 20px;
    font-weight: 800;
    font-family: 'Segoe UI';
}
QLabel#formSub {
    color: #64748b;
    font-size: 13px;
}
QLabel#fieldLabel {
    color: #94a3b8;
    font-size: 12px;
    font-weight: 600;
    font-family: 'Segoe UI';
}
QLabel#errorLabel { color: #ef4444; font-size: 12px; }
QLineEdit, QSpinBox {
    background: #12151f;
    color: #e2e8f0;
    border: 1px solid #2d3748;
    border-radius: 8px;
    padding: 10px 14px;
    font-size: 13px;
    font-family: 'Segoe UI';
}
QLineEdit:focus, QSpinBox:focus { border: 1px solid #f59e0b; }
QSpinBox::up-button, QSpinBox::down-button {
    background: #1e2d40;
    border: none;
    width: 18px;
}
QPushButton#submitBtn {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #f59e0b, stop:1 #ef4444);
    color: white;
    border: none;
    border-radius: 10px;
    padding: 13px;
    font-size: 14px;
    font-weight: bold;
    font-family: 'Segoe UI';
}
QPushButton#submitBtn:hover { opacity: 0.9; }
QPushButton#submitBtn:pressed { padding: 14px 12px; }
)";

RegisterTeamWidget::RegisterTeamWidget(QWidget *parent) : QWidget(parent)
{
    setStyleSheet("background:#0f1117;");

    QVBoxLayout *outerL = new QVBoxLayout(this);
    outerL->setContentsMargins(0,0,0,0);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea{border:none;background:#0f1117;}");

    QWidget *inner = new QWidget;
    inner->setStyleSheet("background:#0f1117;");
    QVBoxLayout *innerL = new QVBoxLayout(inner);
    innerL->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    innerL->setContentsMargins(24,24,24,24);

    // Card
    QWidget *card = new QWidget;
    card->setObjectName("formCard");
    card->setStyleSheet(FORM_STYLE);
    card->setMaximumWidth(540);
    card->setMinimumWidth(400);

    QVBoxLayout *cardL = new QVBoxLayout(card);
    cardL->setContentsMargins(36,32,36,36);
    cardL->setSpacing(14);

    // Icon + Title
    QLabel *icon = new QLabel("👥");
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet("font-size:44px; background:transparent;");
    cardL->addWidget(icon);

    QLabel *title = new QLabel("تسجيل فريق جديد");
    title->setObjectName("formTitle");
    title->setAlignment(Qt::AlignCenter);
    cardL->addWidget(title);

    QLabel *sub = new QLabel("أدخل بيانات الفريق للمشاركة في الهاكاثون");
    sub->setObjectName("formSub");
    sub->setAlignment(Qt::AlignCenter);
    cardL->addWidget(sub);
    cardL->addSpacing(8);

    // Fields
    struct Field { QString label, placeholder; };
    auto addField = [&](const QString &label, QLineEdit *&edit, const QString &ph){
        QLabel *lbl = new QLabel(label); lbl->setObjectName("fieldLabel");
        cardL->addWidget(lbl);
        edit = new QLineEdit; edit->setPlaceholderText(ph);
        cardL->addWidget(edit);
    };

    addField("🏷️  اسم الفريق",        m_nameEdit,    "مثال: ByteMasters");
    addField("🏛️  الجامعة",            m_uniEdit,     "مثال: جامعة القاهرة");

    QLabel *membLbl = new QLabel("👤  عدد الأعضاء");
    membLbl->setObjectName("fieldLabel");
    cardL->addWidget(membLbl);
    m_membersSpin = new QSpinBox;
    m_membersSpin->setRange(1, 20);
    m_membersSpin->setValue(1);
    m_membersSpin->setStyleSheet(
        "QSpinBox{background:#12151f;color:#e2e8f0;border:1px solid #2d3748;"
        "border-radius:8px;padding:10px 14px;font-size:13px;}"
        "QSpinBox:focus{border:1px solid #f59e0b;}"
        "QSpinBox::up-button,QSpinBox::down-button{background:#1e2d40;border:none;width:20px;}");
    cardL->addWidget(m_membersSpin);

    addField("💻  عنوان المشروع",       m_projectEdit, "وصف موجز للمشروع");

    // Error
    m_errorLabel = new QLabel("");
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    cardL->addWidget(m_errorLabel);

    // Submit
    m_submitBtn = new QPushButton("✅  تسجيل الفريق");
    m_submitBtn->setObjectName("submitBtn");
    m_submitBtn->setCursor(Qt::PointingHandCursor);
    connect(m_submitBtn, &QPushButton::clicked, this, &RegisterTeamWidget::onSubmit);
    cardL->addWidget(m_submitBtn);

    innerL->addWidget(card, 0, Qt::AlignHCenter);
    scroll->setWidget(inner);
    outerL->addWidget(scroll);
}

void RegisterTeamWidget::onSubmit()
{
    QString name    = m_nameEdit->text().trimmed();
    QString uni     = m_uniEdit->text().trimmed();
    int     members = m_membersSpin->value();
    QString project = m_projectEdit->text().trimmed();

    if (name.isEmpty() || uni.isEmpty() || project.isEmpty()) {
        m_errorLabel->setText("⚠️ يرجى ملء جميع الحقول");
        return;
    }

    registerNewTeam(
        name.toStdString(),
        uni.toStdString(),
        static_cast<unsigned short>(members),
        project.toStdString()
    );

    // Clear form
    m_nameEdit->clear();
    m_uniEdit->clear();
    m_membersSpin->setValue(1);
    m_projectEdit->clear();
    m_errorLabel->clear();

    emit teamRegistered("✅ تم تسجيل الفريق بنجاح!");
}

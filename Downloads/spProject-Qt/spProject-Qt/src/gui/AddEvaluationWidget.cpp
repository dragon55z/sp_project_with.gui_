#include "AddEvaluationWidget.h"
#include "../../src/projectLogic/crud.hpp"
#include "../../src/dataStore/dataStore.hpp"
#include "../../src/config/config.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QStackedWidget>

static const QString EVAL_STYLE = R"(
QWidget#evalCard {
    background: #1a1f2e;
    border-radius: 16px;
    border: 1px solid #1e2d40;
}
QWidget#lockedCard {
    background: #1a1f2e;
    border-radius: 16px;
    border: 1px solid rgba(239,68,68,0.3);
}
QLabel#formTitle { color:#f1f5f9; font-size:20px; font-weight:800; }
QLabel#fieldLabel { color:#94a3b8; font-size:12px; font-weight:600; }
QLabel#lockTitle  { color:#ef4444; font-size:18px; font-weight:700; }
QLabel#lockSub    { color:#64748b; font-size:13px; }
QLabel#errorLabel { color:#ef4444; font-size:12px; }
QLabel#scoreVal   { color:#f59e0b; font-size:16px; font-weight:800; }
QLabel#totalVal   { color:#f59e0b; font-size:28px; font-weight:900; }
QComboBox {
    background: #12151f;
    color: #e2e8f0;
    border: 1px solid #2d3748;
    border-radius: 8px;
    padding: 9px 14px;
    font-size: 13px;
    font-family: 'Segoe UI';
}
QComboBox:focus { border: 1px solid #f59e0b; }
QComboBox::drop-down { border: none; width: 20px; }
QComboBox QAbstractItemView {
    background: #1a1f2e;
    color: #e2e8f0;
    border: 1px solid #2d3748;
    selection-background-color: rgba(245,158,11,0.2);
}
QSlider::groove:horizontal {
    height: 4px;
    background: #1e2d40;
    border-radius: 2px;
}
QSlider::handle:horizontal {
    background: #f59e0b;
    width: 16px; height: 16px;
    border-radius: 8px;
    margin: -6px 0;
}
QSlider::sub-page:horizontal {
    background: #f59e0b;
    border-radius: 2px;
}
QPushButton#submitEvalBtn {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #10b981, stop:1 #3b82f6);
    color: white;
    border: none;
    border-radius: 10px;
    padding: 13px;
    font-size: 14px;
    font-weight: bold;
    font-family: 'Segoe UI';
}
QPushButton#submitEvalBtn:hover { opacity: 0.9; }
QPushButton#loginPromptBtn {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #f59e0b, stop:1 #ef4444);
    color: white;
    border: none;
    border-radius: 10px;
    padding: 11px 24px;
    font-size: 13px;
    font-weight: bold;
}
)";

AddEvaluationWidget::AddEvaluationWidget(QWidget *parent) : QWidget(parent)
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

    m_lockedWidget = new QWidget; buildLockedUI();
    m_formWidget   = new QWidget; buildFormUI();

    innerL->addWidget(m_lockedWidget, 0, Qt::AlignHCenter);
    innerL->addWidget(m_formWidget,   0, Qt::AlignHCenter);

    scroll->setWidget(inner);
    outerL->addWidget(scroll);

    setAdminMode(false);
}

void AddEvaluationWidget::buildLockedUI()
{
    m_lockedWidget->setObjectName("lockedCard");
    m_lockedWidget->setStyleSheet(EVAL_STYLE);
    m_lockedWidget->setMaximumWidth(480);
    m_lockedWidget->setMinimumWidth(380);

    QVBoxLayout *l = new QVBoxLayout(m_lockedWidget);
    l->setContentsMargins(36,40,36,40);
    l->setSpacing(12);
    l->setAlignment(Qt::AlignCenter);

    QLabel *ic = new QLabel("🔒"); ic->setAlignment(Qt::AlignCenter);
    ic->setStyleSheet("font-size:48px;background:transparent;");
    QLabel *title = new QLabel("يتطلب صلاحيات أدمن");
    title->setObjectName("lockTitle"); title->setAlignment(Qt::AlignCenter);
    QLabel *sub = new QLabel("يجب تسجيل الدخول كأدمن لإضافة تقييمات");
    sub->setObjectName("lockSub"); sub->setAlignment(Qt::AlignCenter);
    sub->setWordWrap(true);

    l->addWidget(ic);
    l->addWidget(title);
    l->addSpacing(4);
    l->addWidget(sub);
}

void AddEvaluationWidget::buildFormUI()
{
    m_formWidget->setObjectName("evalCard");
    m_formWidget->setStyleSheet(EVAL_STYLE);
    m_formWidget->setMaximumWidth(540);
    m_formWidget->setMinimumWidth(420);

    QVBoxLayout *cardL = new QVBoxLayout(m_formWidget);
    cardL->setContentsMargins(36,32,36,36);
    cardL->setSpacing(14);

    QLabel *icon = new QLabel("✍️");
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet("font-size:44px;background:transparent;");
    cardL->addWidget(icon);

    QLabel *title = new QLabel("إضافة تقييم");
    title->setObjectName("formTitle"); title->setAlignment(Qt::AlignCenter);
    cardL->addWidget(title);
    cardL->addSpacing(6);

    // Team combo
    QLabel *teamLbl = new QLabel("👥  الفريق"); teamLbl->setObjectName("fieldLabel");
    cardL->addWidget(teamLbl);
    m_teamCombo = new QComboBox;
    cardL->addWidget(m_teamCombo);

    // Judge combo
    QLabel *judgeLbl = new QLabel("⚖️  الحكم"); judgeLbl->setObjectName("fieldLabel");
    cardL->addWidget(judgeLbl);
    m_judgeCombo = new QComboBox;
    cardL->addWidget(m_judgeCombo);

    cardL->addSpacing(4);

    // Sliders helper
    auto addSlider = [&](const QString &label, QSlider *&slider, QLabel *&valLbl){
        QHBoxLayout *hl = new QHBoxLayout;
        QLabel *lbl = new QLabel(label); lbl->setObjectName("fieldLabel");
        valLbl = new QLabel("5 / 10"); valLbl->setObjectName("scoreVal");
        hl->addWidget(lbl,1);
        hl->addWidget(valLbl);
        cardL->addLayout(hl);

        slider = new QSlider(Qt::Horizontal);
        slider->setRange(0,10);
        slider->setValue(5);
        slider->setTickInterval(1);
        connect(slider, &QSlider::valueChanged, this, &AddEvaluationWidget::updateTotal);
        connect(slider, &QSlider::valueChanged, this, [valLbl](int v){
            valLbl->setText(QString("%1 / 10").arg(v));
        });
        cardL->addWidget(slider);
        cardL->addSpacing(4);
    };

    addSlider("🧠  الإبداع والابتكار", m_innovSlider, m_innovVal);
    addSlider("⚙️  الجودة التقنية",    m_techSlider,  m_techVal);
    addSlider("🎤  جودة العرض",        m_presSlider,  m_presVal);

    // Total box
    QWidget *totalBox = new QWidget;
    totalBox->setStyleSheet("background:#12151f;border-radius:8px;border:1px solid #1e2d40;");
    QHBoxLayout *tl = new QHBoxLayout(totalBox);
    tl->setContentsMargins(16,10,16,10);
    QLabel *totLbl = new QLabel("المجموع:");
    totLbl->setStyleSheet("color:#64748b;font-size:13px;");
    m_totalLabel = new QLabel("15 / 30");
    m_totalLabel->setObjectName("totalVal");
    QLabel *outOf = new QLabel("");
    outOf->setStyleSheet("color:#64748b;font-size:13px;");
    tl->addWidget(totLbl); tl->addStretch(); tl->addWidget(m_totalLabel);
    cardL->addWidget(totalBox);

    // Error
    m_errorLabel = new QLabel("");
    m_errorLabel->setObjectName("errorLabel");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    cardL->addWidget(m_errorLabel);

    // Submit
    m_submitBtn = new QPushButton("✅  حفظ التقييم");
    m_submitBtn->setObjectName("submitEvalBtn");
    m_submitBtn->setCursor(Qt::PointingHandCursor);
    connect(m_submitBtn, &QPushButton::clicked, this, &AddEvaluationWidget::onSubmit);
    cardL->addWidget(m_submitBtn);
}

void AddEvaluationWidget::refresh()
{
    if (!m_teamCombo || !m_judgeCombo) return;

    m_teamCombo->clear();
    m_judgeCombo->clear();

    m_teamCombo->addItem("-- اختر الفريق --", "");
    for (int i = 0; i < getNumberOfTeams(); ++i) {
        const Team &t = getTeamAt(i);
        m_teamCombo->addItem(
            QString::fromStdString(t.team_name_) + " (" + QString::fromStdString(t.team_id_) + ")",
            QString::fromStdString(t.team_id_));
    }

    m_judgeCombo->addItem("-- اختر الحكم --", "");
    for (int i = 0; i < getNumberOfJudges(); ++i) {
        const Judge &j = getJudgeAt(i);
        m_judgeCombo->addItem(
            QString::fromStdString(j.name_) + " - " + QString::fromStdString(j.specialty_),
            QString::fromStdString(j.judge_id_));
    }
}

void AddEvaluationWidget::setAdminMode(bool isAdmin)
{
    m_isAdmin = isAdmin;
    m_lockedWidget->setVisible(!isAdmin);
    m_formWidget->setVisible(isAdmin);
    if (isAdmin) refresh();
}

void AddEvaluationWidget::updateTotal()
{
    if (!m_innovSlider) return;
    int total = m_innovSlider->value() + m_techSlider->value() + m_presSlider->value();
    m_totalLabel->setText(QString("%1 / 30").arg(total));

    QString color = total >= 25 ? "#10b981" : total >= 20 ? "#f59e0b" : "#ef4444";
    m_totalLabel->setStyleSheet(QString("color:%1;font-size:28px;font-weight:900;").arg(color));
}

void AddEvaluationWidget::onSubmit()
{
    QString teamId  = m_teamCombo->currentData().toString();
    QString judgeId = m_judgeCombo->currentData().toString();

    if (teamId.isEmpty() || judgeId.isEmpty()) {
        m_errorLabel->setText("⚠️ يرجى اختيار الفريق والحكم");
        return;
    }

    AddEvaluation(
        teamId.toStdString(),
        judgeId.toStdString(),
        static_cast<unsigned short>(m_innovSlider->value()),
        static_cast<unsigned short>(m_techSlider->value()),
        static_cast<unsigned short>(m_presSlider->value())
    );

    // Reset
    m_innovSlider->setValue(5);
    m_techSlider->setValue(5);
    m_presSlider->setValue(5);
    m_teamCombo->setCurrentIndex(0);
    m_judgeCombo->setCurrentIndex(0);
    m_errorLabel->clear();

    emit evalAdded("✅ تم إضافة التقييم بنجاح!");
}

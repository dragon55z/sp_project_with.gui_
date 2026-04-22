#include "JudgesWidget.h"
#include "../../src/dataStore/dataStore.hpp"
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QMap>

static QMap<QString,QString> specialtyColor = {
    {"AI",                   "#f59e0b"},
    {"Cybersecurity",        "#ef4444"},
    {"Robotics",             "#3b82f6"},
    {"Software Engineering", "#10b981"},
    {"Data Science",         "#8b5cf6"},
};

JudgesWidget::JudgesWidget(QWidget *parent) : QWidget(parent)
{
    setStyleSheet("background:#0f1117;");
    QVBoxLayout *mainL = new QVBoxLayout(this);
    mainL->setContentsMargins(24,24,24,24);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea{border:none;background:#0f1117;}");

    m_gridWidget = new QWidget;
    m_gridWidget->setStyleSheet("background:#0f1117;");
    m_grid = new QGridLayout(m_gridWidget);
    m_grid->setSpacing(16);
    m_grid->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    scroll->setWidget(m_gridWidget);
    mainL->addWidget(scroll);
    refresh();
}

void JudgesWidget::refresh()
{
    QLayoutItem *item;
    while ((item = m_grid->takeAt(0))) { delete item->widget(); delete item; }

    int n = getNumberOfJudges();
    int col = 0, row = 0;
    for (int i = 0; i < n; ++i) {
        const Judge &j = getJudgeAt(i);
        QString spec = QString::fromStdString(j.specialty_);
        QString color = specialtyColor.value(spec, "#8b5cf6");

        QWidget *card = new QWidget;
        card->setObjectName("judgeCard");
        card->setStyleSheet(QString(
            "QWidget#judgeCard{background:#1a1f2e;border-radius:12px;"
            "border:1px solid #1e2d40;}"
            "QWidget#judgeCard:hover{border:1px solid %1;}").arg(color + "66"));
        card->setMinimumWidth(260);

        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(18,18,18,18); cl->setSpacing(10);

        // Avatar row
        QHBoxLayout *ar = new QHBoxLayout;
        QLabel *av = new QLabel("⚖️");
        av->setFixedSize(48,48);
        av->setAlignment(Qt::AlignCenter);
        av->setStyleSheet(QString(
            "font-size:22px; background:rgba(%1,0.1); "
            "border:1px solid rgba(%1,0.3); border-radius:12px;")
            .arg(color.mid(1)));

        QWidget *info = new QWidget;
        QVBoxLayout *il = new QVBoxLayout(info);
        il->setContentsMargins(0,0,0,0); il->setSpacing(2);
        QLabel *nm = new QLabel(QString::fromStdString(j.name_));
        nm->setStyleSheet("color:#f1f5f9; font-size:14px; font-weight:700;");
        QLabel *un = new QLabel("@" + QString::fromStdString(j.username_));
        un->setStyleSheet("color:#64748b; font-size:11px;");
        il->addWidget(nm); il->addWidget(un);

        ar->addWidget(av);
        ar->addWidget(info, 1);
        cl->addLayout(ar);

        // Badge row
        QHBoxLayout *br = new QHBoxLayout;
        QLabel *badge = new QLabel(spec);
        badge->setStyleSheet(QString(
            "background:%1; color:white; border-radius:10px;"
            "padding:3px 10px; font-size:11px; font-weight:600;")
            .arg(color + "33").replace("33", ""));
        badge->setStyleSheet(QString(
            "color:%1; background:%2; border-radius:10px;"
            "padding:3px 10px; font-size:11px; font-weight:600;")
            .arg(color).arg(color + "22"));
        QLabel *jid = new QLabel(QString::fromStdString(j.judge_id_));
        jid->setStyleSheet("color:#64748b; font-size:11px;");
        br->addWidget(badge);
        br->addStretch();
        br->addWidget(jid);
        cl->addLayout(br);

        m_grid->addWidget(card, row, col);
        col++;
        if (col >= 3) { col = 0; row++; }
    }
}

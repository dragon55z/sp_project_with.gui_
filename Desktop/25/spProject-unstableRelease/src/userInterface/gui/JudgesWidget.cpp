#include "JudgesWidget.h"
#include "C:\Users\ateee\Desktop\25\spProject-unstableRelease/src/dataStore/dataStore.hpp"
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QMap>

static QMap<QString,QString> specialtyColor = {
    {"AI",                   "#38bdf8"},
    {"Cybersecurity",        "#f87171"},
    {"Robotics",             "#60a5fa"},
    {"Software Engineering", "#34d399"},
    {"Data Science",         "#a78bfa"},
};

JudgesWidget::JudgesWidget(QWidget *parent) : QWidget(parent)
{
    setStyleSheet("background:#070b18;");
    QVBoxLayout *mainL = new QVBoxLayout(this);
    mainL->setContentsMargins(28, 28, 28, 28);

    QScrollArea *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet(
        "QScrollArea{border:none;background:#070b18;}"
        "QScrollBar:vertical{background:#0a0f1e;width:5px;border-radius:3px;}"
        "QScrollBar::handle:vertical{background:rgba(99,102,241,0.35);border-radius:3px;}");

    m_gridWidget = new QWidget;
    m_gridWidget->setStyleSheet("background:#070b18;");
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
        QString spec  = QString::fromStdString(j.specialty_);
        QString color = specialtyColor.value(spec, "#818cf8");
        QString bgColor = color + "11";

        QWidget *card = new QWidget;
        card->setObjectName("judgeCard");
        card->setStyleSheet(
            "QWidget#judgeCard{"
            "background:rgba(13,20,38,0.85);border-radius:16px;"
            "border:1px solid rgba(255,255,255,0.08);}"
            "QWidget#judgeCard:hover{"
            "border:1px solid rgba(99,102,241,0.4);"
            "background:rgba(15,22,44,0.95);}");
        card->setMinimumWidth(260);

        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(20, 20, 20, 20);
        cl->setSpacing(12);

        // Avatar row
        QHBoxLayout *ar = new QHBoxLayout;
        QLabel *av = new QLabel("\xE2\x9A\x96\xEF\xB8\x8F");
        av->setFixedSize(50, 50);
        av->setAlignment(Qt::AlignCenter);
        av->setStyleSheet(QString(
            "font-size:22px;background:%1;border:1px solid %2;border-radius:12px;")
            .arg(bgColor).arg(color + "33"));

        QWidget *info = new QWidget;
        info->setStyleSheet("background:transparent;");
        QVBoxLayout *il = new QVBoxLayout(info);
        il->setContentsMargins(0, 0, 0, 0);
        il->setSpacing(3);
        QLabel *nm = new QLabel(QString::fromStdString(j.name_));
        nm->setStyleSheet("color:#f1f5f9;font-size:14px;font-weight:700;background:transparent;font-family:'Segoe UI',Arial;");
        QLabel *un = new QLabel("@" + QString::fromStdString(j.username_));
        un->setStyleSheet("color:#334155;font-size:11px;background:transparent;");
        il->addWidget(nm);
        il->addWidget(un);
        ar->addWidget(av);
        ar->addSpacing(10);
        ar->addWidget(info, 1);
        cl->addLayout(ar);

        // Badge row
        QHBoxLayout *br = new QHBoxLayout;
        QLabel *badge = new QLabel(spec);
        badge->setStyleSheet(QString(
            "color:%1;background:%2;border-radius:10px;border:1px solid %3;"
            "padding:3px 10px;font-size:11px;font-weight:700;letter-spacing:0.3px;"
            "font-family:'Segoe UI',Arial;")
            .arg(color).arg(bgColor).arg(color + "33"));
        QLabel *jid = new QLabel(QString::fromStdString(j.judge_id_));
        jid->setStyleSheet("color:#334155;font-size:11px;background:transparent;");
        br->addWidget(badge);
        br->addStretch();
        br->addWidget(jid);
        cl->addLayout(br);

        m_grid->addWidget(card, row, col);
        col++;
        if (col >= 3) { col = 0; row++; }
    }
}

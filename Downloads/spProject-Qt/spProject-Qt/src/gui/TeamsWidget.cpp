#include "TeamsWidget.h"
#include "../../src/dataStore/dataStore.hpp"
#include <QVBoxLayout>
#include <QScrollArea>
#include <QFrame>

TeamsWidget::TeamsWidget(QWidget *parent) : QWidget(parent)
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

void TeamsWidget::refresh()
{
    // Clear old cards
    QLayoutItem *item;
    while ((item = m_grid->takeAt(0))) {
        delete item->widget();
        delete item;
    }

    int n = getNumberOfTeams();
    int col = 0, row = 0;

    for (int i = 0; i < n; ++i) {
        const Team &t = getTeamAt(i);

        QWidget *card = new QWidget;
        card->setObjectName("teamCard");
        card->setStyleSheet(
            "QWidget#teamCard{"
            "  background:#1a1f2e; border-radius:12px;"
            "  border:1px solid #1e2d40;"
            "}"
            "QWidget#teamCard:hover{ border:1px solid rgba(245,158,11,0.4); }"
        );
        card->setMinimumWidth(300);

        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(18,18,18,18); cl->setSpacing(6);

        // Header: name + score
        QHBoxLayout *hl = new QHBoxLayout;
        QWidget *nameW = new QWidget;
        QVBoxLayout *nl = new QVBoxLayout(nameW);
        nl->setContentsMargins(0,0,0,0); nl->setSpacing(2);
        QLabel *name = new QLabel(QString::fromStdString(t.team_name_));
        name->setStyleSheet("color:#f1f5f9; font-size:16px; font-weight:700;");
        QLabel *tid = new QLabel(QString::fromStdString(t.team_id_));
        tid->setStyleSheet("color:#f59e0b; font-size:12px;");
        nl->addWidget(name); nl->addWidget(tid);
        hl->addWidget(nameW, 1);

        if (t.final_score_ > 0) {
            QWidget *scoreBox = new QWidget;
            scoreBox->setStyleSheet(
                "background:rgba(245,158,11,0.1); border:1px solid rgba(245,158,11,0.3);"
                "border-radius:8px;");
            QVBoxLayout *sl = new QVBoxLayout(scoreBox);
            sl->setContentsMargins(10,6,10,6); sl->setSpacing(0);
            QLabel *sv = new QLabel(QString::number(t.final_score_, 'f', 1));
            sv->setStyleSheet("color:#f59e0b; font-size:18px; font-weight:800;");
            sv->setAlignment(Qt::AlignCenter);
            QLabel *ss = new QLabel("score");
            ss->setStyleSheet("color:#94a3b8; font-size:10px;");
            ss->setAlignment(Qt::AlignCenter);
            sl->addWidget(sv); sl->addWidget(ss);
            hl->addWidget(scoreBox);
        }
        cl->addLayout(hl);

        QFrame *div = new QFrame; div->setFrameShape(QFrame::HLine);
        div->setStyleSheet("color:#1e2d40;"); cl->addWidget(div);

        // Details
        auto addRow = [&](const QString &ic, const QString &text){
            QLabel *row = new QLabel(ic + "  " + text);
            row->setStyleSheet("color:#94a3b8; font-size:12px;");
            cl->addWidget(row);
        };
        addRow("🏛️", QString::fromStdString(t.university_name_));
        addRow("💻", QString::fromStdString(t.project_title_));
        addRow("👤", QString::number(t.number_of_members_) + " أعضاء");
        if (t.rank_ > 0)
            addRow("🏅", "المرتبة #" + QString::number(t.rank_));

        m_grid->addWidget(card, row, col);
        col++;
        if (col >= 3) { col = 0; row++; }
    }

    if (n == 0) {
        QLabel *empty = new QLabel("لا توجد فرق مسجلة بعد");
        empty->setStyleSheet("color:#475569; font-size:14px;");
        empty->setAlignment(Qt::AlignCenter);
        m_grid->addWidget(empty, 0, 0);
    }
}

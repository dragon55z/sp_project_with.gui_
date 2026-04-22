#include "EvaluationsWidget.h"
#include "../../src/dataStore/dataStore.hpp"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QProgressBar>
#include <QLabel>

EvaluationsWidget::EvaluationsWidget(QWidget *parent) : QWidget(parent)
{
    setStyleSheet("background:#0f1117;");
    QVBoxLayout *mainL = new QVBoxLayout(this);
    mainL->setContentsMargins(24,24,24,24);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(7);
    m_table->setHorizontalHeaderLabels(
        {"ID", "الفريق", "الحكم", "الإبداع", "التقني", "العرض", "المجموع"});
    m_table->setStyleSheet(R"(
        QTableWidget {
            background: #1a1f2e;
            color: #e2e8f0;
            border: 1px solid #1e2d40;
            border-radius: 12px;
            gridline-color: #1e2d40;
            font-size: 13px;
        }
        QTableWidget::item { padding: 8px 12px; border: none; }
        QTableWidget::item:selected { background: rgba(245,158,11,0.1); color: #f1f5f9; }
        QHeaderView::section {
            background: #12151f;
            color: #64748b;
            font-size: 12px;
            font-weight: 600;
            padding: 10px 12px;
            border: none;
            border-bottom: 1px solid #1e2d40;
        }
        QScrollBar:vertical { background:#12151f; width:6px; border-radius:3px; }
        QScrollBar::handle:vertical { background:#2d3748; border-radius:3px; }
    )");
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->hide();
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);
    m_table->setShowGrid(false);

    mainL->addWidget(m_table);
    refresh();
}

void EvaluationsWidget::refresh()
{
    int n = getNumberOfEvaluations();
    m_table->setRowCount(n);

    for (int i = 0; i < n; ++i) {
        const Evaluation &ev = getEvalAt(i);

        QString teamName = QString::fromStdString(ev.team_id_);
        QString judgeName = QString::fromStdString(ev.judge_id_);
        for (int j = 0; j < getNumberOfTeams(); ++j)
            if (getTeamAt(j).team_id_ == ev.team_id_)
                teamName = QString::fromStdString(getTeamAt(j).team_name_);
        for (int j = 0; j < getNumberOfJudges(); ++j)
            if (getJudgeAt(j).judge_id_ == ev.judge_id_)
                judgeName = QString::fromStdString(getJudgeAt(j).name_);

        auto makeItem = [](const QString &text, const QString &color = "#e2e8f0") {
            QTableWidgetItem *item = new QTableWidgetItem(text);
            item->setForeground(QColor(color));
            return item;
        };

        m_table->setItem(i, 0, makeItem(QString::fromStdString(ev.evaluation_id_), "#f59e0b"));
        m_table->setItem(i, 1, makeItem(teamName));
        m_table->setItem(i, 2, makeItem(judgeName, "#94a3b8"));
        m_table->setItem(i, 3, makeItem(QString::number(ev.innovation_score_) + "/10"));
        m_table->setItem(i, 4, makeItem(QString::number(ev.technical_score_) + "/10"));
        m_table->setItem(i, 5, makeItem(QString::number(ev.presentation_score_) + "/10"));

        int total = ev.total_score_;
        QString color = total >= 25 ? "#10b981" : total >= 20 ? "#f59e0b" : "#ef4444";
        QTableWidgetItem *totalItem = makeItem(QString("%1/30").arg(total), color);
        QFont f = totalItem->font(); f.setBold(true); totalItem->setFont(f);
        m_table->setItem(i, 6, totalItem);

        m_table->setRowHeight(i, 44);
    }
}

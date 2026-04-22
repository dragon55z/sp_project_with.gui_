#include "DashboardWidget.h"
#include "../../src/dataStore/dataStore.hpp"
#include "../../src/config/config.hpp"
#include <QGridLayout>
#include <QScrollArea>
#include <algorithm>
#include <vector>

static const QString DASH_STYLE = R"(
QWidget#dashPage { background: #0f1117; }
QWidget#statCard {
    background: #1a1f2e;
    border-radius: 12px;
    border: 1px solid #1e2d40;
}
QWidget#panel {
    background: #1a1f2e;
    border-radius: 12px;
    border: 1px solid #1e2d40;
}
QLabel#statIcon  { font-size: 26px; background: transparent; }
QLabel#statValue { font-size: 28px; font-weight: 800; background: transparent; }
QLabel#statLabel { font-size: 12px; color: #64748b; background: transparent; }
QLabel#panelTitle { font-size: 13px; font-weight: 600; color: #94a3b8; background: transparent; }
QLabel#teamName   { font-size: 13px; font-weight: 600; color: #e2e8f0; background: transparent; }
QLabel#teamSub    { font-size: 11px; color: #64748b; background: transparent; }
QLabel#scoreLabel { font-size: 16px; font-weight: 800; color: #f59e0b; background: transparent; }
QLabel#evalTeam   { font-size: 12px; color: #e2e8f0; font-weight: 500; background: transparent; }
QLabel#evalJudge  { font-size: 11px; color: #64748b; background: transparent; }
QFrame#divider    { color: #1e2d40; }
)";

DashboardWidget::DashboardWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("dashPage");
    setStyleSheet(DASH_STYLE);
    buildUI();
}

QWidget* DashboardWidget::makeStatCard(const QString &icon, const QString &label, const QString &color)
{
    QWidget *card = new QWidget;
    card->setObjectName("statCard");
    card->setStyleSheet(QString("QWidget#statCard { border: 1px solid %1; border-radius:12px; background:#1a1f2e; }").arg(color + "33"));
    card->setMinimumHeight(110);

    QVBoxLayout *l = new QVBoxLayout(card);
    l->setContentsMargins(18,16,18,16);
    l->setSpacing(4);

    QLabel *iconLbl = new QLabel(icon);
    iconLbl->setObjectName("statIcon");

    // We'll store a value label — index will be set externally
    QLabel *val = new QLabel("0");
    val->setObjectName("statValue");
    val->setStyleSheet(QString("color: %1; font-size:28px; font-weight:800;").arg(color));

    QLabel *lbl = new QLabel(label);
    lbl->setObjectName("statLabel");

    l->addWidget(iconLbl);
    l->addWidget(val);
    l->addWidget(lbl);

    // Store pointer for refresh
    static int idx = 0;
    m_statValues[idx++] = val;
    if (idx >= 4) idx = 0;

    return card;
}

void DashboardWidget::buildUI()
{
    QVBoxLayout *mainL = new QVBoxLayout(this);
    mainL->setContentsMargins(24, 24, 24, 24);
    mainL->setSpacing(20);

    // ── Stat cards ────────────────────────────────────────
    QGridLayout *statsGrid = new QGridLayout;
    statsGrid->setSpacing(16);

    // Reset index trick
    struct StatDef { QString icon, label, color; };
    QList<StatDef> stats = {
        {"👥", "إجمالي الفرق",   "#3b82f6"},
        {"⚖️", "الحكام",         "#8b5cf6"},
        {"📋", "التقييمات",      "#10b981"},
        {"🏆", "أعلى نتيجة",    "#f59e0b"},
    };

    for (int i = 0; i < 4; ++i) {
        QWidget *card = new QWidget;
        card->setObjectName("statCard");
        card->setStyleSheet(QString(
            "QWidget#statCard{border:1px solid %1;border-radius:12px;background:#1a1f2e;}")
            .arg(stats[i].color + "33"));
        card->setMinimumHeight(110);
        QVBoxLayout *l = new QVBoxLayout(card);
        l->setContentsMargins(18,16,18,16); l->setSpacing(4);
        QLabel *ic = new QLabel(stats[i].icon); ic->setObjectName("statIcon");
        m_statValues[i] = new QLabel("0"); m_statValues[i]->setObjectName("statValue");
        m_statValues[i]->setStyleSheet(QString("color:%1;font-size:28px;font-weight:800;").arg(stats[i].color));
        QLabel *lb = new QLabel(stats[i].label); lb->setObjectName("statLabel");
        l->addWidget(ic); l->addWidget(m_statValues[i]); l->addWidget(lb);
        statsGrid->addWidget(card, 0, i);
    }
    mainL->addLayout(statsGrid);

    // ── Bottom panels ─────────────────────────────────────
    QHBoxLayout *panelsRow = new QHBoxLayout;
    panelsRow->setSpacing(16);

    // Top Teams panel
    QWidget *teamsPanel = new QWidget; teamsPanel->setObjectName("panel");
    QVBoxLayout *teamsL = new QVBoxLayout(teamsPanel);
    teamsL->setContentsMargins(18,16,18,16); teamsL->setSpacing(0);
    QLabel *tTitle = new QLabel("🏆 أفضل الفرق"); tTitle->setObjectName("panelTitle");
    teamsL->addWidget(tTitle);
    teamsL->addSpacing(12);
    m_topTeamsContent = new QWidget; teamsL->addWidget(m_topTeamsContent);
    teamsL->addStretch();
    panelsRow->addWidget(teamsPanel);

    // Recent Evals panel
    QWidget *evalPanel = new QWidget; evalPanel->setObjectName("panel");
    QVBoxLayout *evalL = new QVBoxLayout(evalPanel);
    evalL->setContentsMargins(18,16,18,16); evalL->setSpacing(0);
    QLabel *eTitle = new QLabel("📋 آخر التقييمات"); eTitle->setObjectName("panelTitle");
    evalL->addWidget(eTitle);
    evalL->addSpacing(12);
    m_recentEvalsContent = new QWidget; evalL->addWidget(m_recentEvalsContent);
    evalL->addStretch();
    panelsRow->addWidget(evalPanel);

    mainL->addLayout(panelsRow, 1);
    refresh();
}

void DashboardWidget::refresh()
{
    int nTeams = getNumberOfTeams();
    int nJudges = getNumberOfJudges();
    int nEvals = getNumberOfEvaluations();

    float maxScore = 0;
    for (int i = 0; i < nTeams; ++i)
        if (getTeamAt(i).final_score_ > maxScore)
            maxScore = getTeamAt(i).final_score_;

    m_statValues[0]->setText(QString::number(nTeams));
    m_statValues[1]->setText(QString::number(nJudges));
    m_statValues[2]->setText(QString::number(nEvals));
    m_statValues[3]->setText(maxScore > 0 ? QString::number(maxScore, 'f', 1) : "N/A");

    // ── Top Teams ─────────────────────────────────────────
    qDeleteAll(m_topTeamsContent->children());
    QVBoxLayout *tl = new QVBoxLayout(m_topTeamsContent);
    tl->setContentsMargins(0,0,0,0); tl->setSpacing(0);

    // Sort teams by score descending
    std::vector<int> idx;
    for (int i = 0; i < nTeams; ++i) if (getTeamAt(i).final_score_ > 0) idx.push_back(i);
    std::sort(idx.begin(), idx.end(), [](int a, int b){
        return getTeamAt(a).final_score_ > getTeamAt(b).final_score_;
    });

    QStringList medals = {"🥇","🥈","🥉"};
    int show = std::min((int)idx.size(), 3);
    if (show == 0) {
        QLabel *empty = new QLabel("لا توجد نتائج بعد");
        empty->setStyleSheet("color:#475569; font-size:13px;");
        empty->setAlignment(Qt::AlignCenter);
        tl->addWidget(empty);
    }
    for (int i = 0; i < show; ++i) {
        const Team &t = getTeamAt(idx[i]);
        QWidget *row = new QWidget;
        QHBoxLayout *rl = new QHBoxLayout(row);
        rl->setContentsMargins(0,8,0,8);
        QLabel *medal = new QLabel(medals[i]);
        medal->setStyleSheet("font-size:18px;"); medal->setFixedWidth(28);
        QWidget *info = new QWidget;
        QVBoxLayout *il = new QVBoxLayout(info);
        il->setContentsMargins(0,0,0,0); il->setSpacing(1);
        QLabel *nm = new QLabel(QString::fromStdString(t.team_name_)); nm->setObjectName("teamName");
        QLabel *pr = new QLabel(QString::fromStdString(t.project_title_)); pr->setObjectName("teamSub");
        il->addWidget(nm); il->addWidget(pr);
        QLabel *sc = new QLabel(QString::number(t.final_score_, 'f', 1));
        sc->setObjectName("scoreLabel");
        rl->addWidget(medal); rl->addWidget(info,1); rl->addWidget(sc);
        tl->addWidget(row);
        if (i < show-1) {
            QFrame *div = new QFrame; div->setFrameShape(QFrame::HLine);
            div->setStyleSheet("color:#1e2d40;"); tl->addWidget(div);
        }
    }

    // ── Recent Evals ──────────────────────────────────────
    qDeleteAll(m_recentEvalsContent->children());
    QVBoxLayout *el = new QVBoxLayout(m_recentEvalsContent);
    el->setContentsMargins(0,0,0,0); el->setSpacing(0);

    int start = std::max(0, nEvals - 4);
    if (nEvals == 0) {
        QLabel *empty = new QLabel("لا توجد تقييمات بعد");
        empty->setStyleSheet("color:#475569; font-size:13px;");
        empty->setAlignment(Qt::AlignCenter);
        el->addWidget(empty);
    }
    for (int i = nEvals - 1; i >= start; --i) {
        const Evaluation &ev = getEvalAt(i);
        QString teamName = QString::fromStdString(ev.team_id_);
        QString judgeName = QString::fromStdString(ev.judge_id_);
        for (int j = 0; j < getNumberOfTeams(); ++j)
            if (getTeamAt(j).team_id_ == ev.team_id_)
                teamName = QString::fromStdString(getTeamAt(j).team_name_);
        for (int j = 0; j < getNumberOfJudges(); ++j)
            if (getJudgeAt(j).judge_id_ == ev.judge_id_)
                judgeName = QString::fromStdString(getJudgeAt(j).name_);

        QWidget *row = new QWidget;
        QHBoxLayout *rl = new QHBoxLayout(row);
        rl->setContentsMargins(0,8,0,8);
        QWidget *info = new QWidget;
        QVBoxLayout *il = new QVBoxLayout(info);
        il->setContentsMargins(0,0,0,0); il->setSpacing(1);
        QLabel *tn = new QLabel(teamName); tn->setObjectName("evalTeam");
        QLabel *jn = new QLabel("بواسطة " + judgeName); jn->setObjectName("evalJudge");
        il->addWidget(tn); il->addWidget(jn);

        int total = ev.total_score_;
        QString badgeColor = total >= 25 ? "#10b981" : total >= 20 ? "#f59e0b" : "#ef4444";
        QLabel *badge = new QLabel(QString("%1/30").arg(total));
        badge->setStyleSheet(QString(
            "background:%1; color:white; border-radius:10px; "
            "padding:2px 8px; font-size:12px; font-weight:bold;").arg(badgeColor));

        rl->addWidget(info,1); rl->addWidget(badge);
        el->addWidget(row);
        if (i > start) {
            QFrame *div = new QFrame; div->setFrameShape(QFrame::HLine);
            div->setStyleSheet("color:#1e2d40;"); el->addWidget(div);
        }
    }
}

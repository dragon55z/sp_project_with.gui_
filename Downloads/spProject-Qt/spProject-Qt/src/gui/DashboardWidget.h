#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>

class DashboardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DashboardWidget(QWidget *parent = nullptr);
    void refresh();

private:
    void buildUI();
    QWidget* makeStatCard(const QString &icon, const QString &label, const QString &color);
    QLabel*  m_statValues[4];

    QWidget *m_topTeamsContent;
    QWidget *m_recentEvalsContent;
};

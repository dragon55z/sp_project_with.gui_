#pragma once
#include <QWidget>
#include <QGridLayout>
#include <QLabel>

class TeamsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TeamsWidget(QWidget *parent = nullptr);
    void refresh();
    void setAdminMode(bool isAdmin);

private slots:
    void onEditTeam(int teamIndex);
    void onSubmitProject(int teamIndex);

private:
    QGridLayout *m_grid       = nullptr;
    QWidget     *m_gridWidget = nullptr;
    bool        m_isAdmin     = false;
};

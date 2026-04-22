#pragma once
#include <QWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QLabel>

class TeamsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TeamsWidget(QWidget *parent = nullptr);
    void refresh();
private:
    QGridLayout *m_grid;
    QWidget     *m_gridWidget;
};

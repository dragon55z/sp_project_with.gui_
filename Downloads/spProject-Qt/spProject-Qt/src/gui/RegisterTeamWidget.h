#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>

class RegisterTeamWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RegisterTeamWidget(QWidget *parent = nullptr);

signals:
    void teamRegistered(const QString &message);

private slots:
    void onSubmit();

private:
    QLineEdit   *m_nameEdit;
    QLineEdit   *m_uniEdit;
    QSpinBox    *m_membersSpin;
    QLineEdit   *m_projectEdit;
    QLabel      *m_errorLabel;
    QPushButton *m_submitBtn;
};

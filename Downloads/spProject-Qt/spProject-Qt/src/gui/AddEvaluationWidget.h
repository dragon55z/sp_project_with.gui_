#pragma once
#include <QWidget>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QPushButton>

class AddEvaluationWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AddEvaluationWidget(QWidget *parent = nullptr);
    void setAdminMode(bool isAdmin);
    void refresh();

signals:
    void evalAdded(const QString &message);

private slots:
    void onSubmit();
    void updateTotal();

private:
    void buildLockedUI();
    void buildFormUI();

    QWidget     *m_lockedWidget;
    QWidget     *m_formWidget;

    QComboBox   *m_teamCombo;
    QComboBox   *m_judgeCombo;

    QSlider     *m_innovSlider;
    QSlider     *m_techSlider;
    QSlider     *m_presSlider;

    QLabel      *m_innovVal;
    QLabel      *m_techVal;
    QLabel      *m_presVal;
    QLabel      *m_totalLabel;
    QLabel      *m_errorLabel;

    QPushButton *m_submitBtn;

    bool m_isAdmin = false;
};

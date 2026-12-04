#pragma once

#include <QDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QPushButton>

class AlgorithmMenu : public QDialog {
    Q_OBJECT

public:
    explicit AlgorithmMenu(QWidget* parent = nullptr);

signals:
    // Отправляется в SerialWorker при нажатии "Применить"
    void algorithmApplied(int algoId, double kp, double ki, double kd);

private:
    QComboBox* algoSelector;
    QDoubleSpinBox* kpSpin;
    QDoubleSpinBox* kiSpin;
    QDoubleSpinBox* kdSpin;
    QPushButton* applyButton;
};
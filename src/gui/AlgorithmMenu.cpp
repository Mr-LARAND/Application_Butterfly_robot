#include "gui/AlgorithmMenu.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QPushButton>

AlgorithmMenu::AlgorithmMenu(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Алгоритмы управления");
    setMinimumWidth(280);

    algoSelector = new QComboBox(this);
    algoSelector->addItems({
        "PID-регулятор",
        "LQR-регулятор",
        "Скользящий режим (SMC)",
        "Ручное управление"
    });

    auto createSpinBox = [this](double initial) {
        auto* spin = new QDoubleSpinBox(this);
        spin->setRange(0.0, 1000.0);
        spin->setDecimals(3);
        spin->setSingleStep(0.1);
        spin->setValue(initial);
        return spin;
    };

    kpSpin = createSpinBox(1.0);
    kiSpin = createSpinBox(0.0);
    kdSpin = createSpinBox(0.05);

    applyButton = new QPushButton("Применить", this);

    auto* layout = new QFormLayout(this);
    layout->addRow("Алгоритм:", algoSelector);
    layout->addRow("Kp:", kpSpin);
    layout->addRow("Ki:", kiSpin);
    layout->addRow("Kd:", kdSpin);
    layout->addRow(applyButton);

    connect(applyButton, &QPushButton::clicked, this, [this]() {
        emit algorithmApplied(
            algoSelector->currentIndex(),
            kpSpin->value(),
            kiSpin->value(),
            kdSpin->value()
        );
        hide();
    });
}
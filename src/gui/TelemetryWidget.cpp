#include "gui/TelemetryWidget.h"

#include <QFormLayout>
#include <QLabel>

TelemetryWidget::TelemetryWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumWidth(260);

    ballPosLabel       = new QLabel(this);
    angleLabel         = new QLabel(this);
    motorSpeedLabel    = new QLabel(this);
    controlSignalLabel = new QLabel(this);

    auto* layout = new QFormLayout(this);
    layout->addRow("Позиция шарика:", ballPosLabel);
    layout->addRow("Угол «бабочки»:", angleLabel);
    layout->addRow("Скорость мотора:", motorSpeedLabel);
    layout->addRow("Управляющий сигнал:", controlSignalLabel);

    resetValues();
}

void TelemetryWidget::updateTelemetry(const TelemetryData& data)
{
    ballPosLabel->setText(QString::number(data.ballPosition, 'f', 2) + " мм");
    angleLabel->setText(QString::number(data.butterflyAngle, 'f', 2) + " °");
    motorSpeedLabel->setText(QString::number(data.motorVelocity, 'f', 2) + " рад/с");
    controlSignalLabel->setText(QString::number(data.controlEffort, 'f', 3));
}

void TelemetryWidget::resetValues()
{
    ballPosLabel->setText("0.00 мм");
    angleLabel->setText("0.00 °");
    motorSpeedLabel->setText("0.00 рад/с");
    controlSignalLabel->setText("0.000");
}
#include "gui/VisionWidget.h"

#include <QPainter>
#include <QPaintEvent>

VisionWidget::VisionWidget(QWidget* parent)
    : QWidget(parent)
    , currentFps(0.0)
{
    setMinimumSize(400, 300);
}

void VisionWidget::updateFrame(const QImage& frame)
{
    currentFrame = frame;
    update(); // Планирует вызов paintEvent()
}

void VisionWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.fillRect(rect(), QColor(30, 30, 30)); // Темный фон блока камеры

    if (currentFrame.isNull()) {
        painter.setPen(Qt::lightGray);
        painter.drawText(rect(), Qt::AlignCenter, "Ожидание видеопотока OpenCV...");
        return;
    }

    // Масштабируем кадр с сохранением пропорций и центрируем
    QImage scaled = currentFrame.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    int x = (width() - scaled.width()) / 2;
    int y = (height() - scaled.height()) / 2;
    painter.drawImage(x, y, scaled);
}
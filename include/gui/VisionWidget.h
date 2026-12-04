#pragma once

#include <QWidget>
#include <QImage>
#include <QPaintEvent>

class VisionWidget : public QWidget {
    Q_OBJECT

public:
    explicit VisionWidget(QWidget* parent = nullptr);

public slots:
    // Принимает новый кадр от CameraWorker
    void updateFrame(const QImage& frame);

protected:
    // Отрисовывает кадр в области виджета
    void paintEvent(QPaintEvent* event) override;

private:
    QImage currentFrame;
    double currentFps = 0.0;
    bool showOverlay = true;
};
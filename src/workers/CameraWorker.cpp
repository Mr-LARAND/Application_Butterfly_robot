#include "workers/CameraWorker.h"

#include <QImage>
#include <QTimer>
#include <opencv2/imgproc.hpp>

CameraWorker::CameraWorker(QObject* parent)
    : QObject(parent)
    , isRunning(false)
{
    captureTimer = new QTimer(this);
    connect(captureTimer, &QTimer::timeout, this, &CameraWorker::processNextFrame);
}

void CameraWorker::startCamera(int deviceId)
{
    if (isRunning) {
        return;
    }

    if (!capture.open(deviceId)) {
        emit statusMessage(QString("Камера #%1 не найдена или недоступна").arg(deviceId));
        return;
    }

    isRunning = true;
    captureTimer->start(33); // ~30 FPS
    emit statusMessage(QString("Камера #%1 успешно запущена").arg(deviceId));
}

void CameraWorker::stopCamera()
{
    if (!isRunning) {
        return;
    }

    captureTimer->stop();
    if (capture.isOpened()) {
        capture.release();
    }

    isRunning = false;
    emit statusMessage("Камера остановлена");
}

void CameraWorker::processNextFrame()
{
    if (!isRunning || !capture.isOpened()) {
        return;
    }

    cv::Mat frame;
    if (!capture.read(frame) || frame.empty()) {
        return;
    }

    // Здесь позже добавим алгоритм поиска шарика и вызов emit ballCoordsDetected(x, y);

    cv::Mat rgbFrame;
    cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);

    QImage image(
        rgbFrame.data,
        rgbFrame.cols,
        rgbFrame.rows,
        static_cast<int>(rgbFrame.step),
        QImage::Format_RGB888
    );

    emit frameReady(image.copy());
}
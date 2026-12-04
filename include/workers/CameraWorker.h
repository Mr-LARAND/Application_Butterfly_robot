#pragma once

#include <QObject>
#include <QImage>
#include <QTimer>
#include <opencv2/opencv.hpp>

class CameraWorker : public QObject {
    Q_OBJECT

public:
    explicit CameraWorker(QObject* parent = nullptr);

public slots:
    void startCamera(int deviceId = 0);
    void stopCamera();

signals:
    void frameReady(const QImage& frame);
    void ballCoordsDetected(double x, double y);
    void statusMessage(const QString& msg);

private slots:
    void processNextFrame();

private:
    cv::VideoCapture capture;
    QTimer* captureTimer;
    bool isRunning = false;
};
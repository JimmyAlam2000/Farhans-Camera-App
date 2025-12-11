#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QCamera>
#include <QMediaDevices>
#include <QMediaCaptureSession>
#include <QImageCapture>
#include <QVideoSink>
#include <QImage>
#include <QFileDialog>
#include <QPixmap>

QImage toGrayscale(const QImage &img) {
    return img.convertToFormat(QImage::Format_Grayscale8);
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    QWidget *central = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(central);

    // Check camera
    QCameraDevice cameraDevice = QMediaDevices::defaultVideoInput();
    if (cameraDevice.isNull()) {
        layout->addWidget(new QLabel("No camera available."));
        window.setCentralWidget(central);
        window.show();
        return app.exec();
    }

    // UI elements
    QLabel *videoLabel = new QLabel("Camera Feed");
    videoLabel->setMinimumSize(640, 480);
    videoLabel->setStyleSheet("background-color: black;");
    videoLabel->setAlignment(Qt::AlignCenter);

    QCheckBox *bwCheckbox = new QCheckBox("Black & White Mode");
    QPushButton *takePicBtn = new QPushButton("Take Picture");

    layout->addWidget(videoLabel);
    layout->addWidget(bwCheckbox);
    layout->addWidget(takePicBtn);

    window.setCentralWidget(central);
    window.setWindowTitle("Camera B&W App");
    window.resize(700, 600);
    window.show();

    // Set up camera and media session
    QCamera *camera = new QCamera(cameraDevice);
    QMediaCaptureSession *session = new QMediaCaptureSession();
    session->setCamera(camera);

    // Video Sink (to access frames)
    QVideoSink *videoSink = new QVideoSink();
    session->setVideoSink(videoSink);

    // ImageCapture for saving photos
    QImageCapture *imageCapture = new QImageCapture();
    session->setImageCapture(imageCapture);

    QImage currentFrame;

    // Handle video frames
    QObject::connect(videoSink, &QVideoSink::videoFrameChanged, [&](const QVideoFrame &frame) {
        if (!frame.isValid())
            return;

        QVideoFrame cloneFrame(frame);
        cloneFrame.map(QVideoFrame::ReadOnly);
        QImage image = cloneFrame.toImage();
        cloneFrame.unmap();

        currentFrame = bwCheckbox->isChecked() ? toGrayscale(image) : image;

        videoLabel->setPixmap(QPixmap::fromImage(currentFrame).scaled(
            videoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    });

    // Take Picture button logic
    QObject::connect(takePicBtn, &QPushButton::clicked, [&]() {
        if (currentFrame.isNull()) return;

        QString path = QFileDialog::getSaveFileName(nullptr, "Save Image", "", "Images (*.png *.jpg)");
        if (!path.isEmpty()) {
            currentFrame.save(path);
        }
    });

    // Start camera
    camera->start();

    return app.exec();
}

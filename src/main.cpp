#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 1. Создаем главное окно
    QWidget window;
    window.setWindowTitle("Мое первое окно на Qt");
    window.resize(320, 150);

    // 2. Создаем кнопку (пока она существует сама по себе)
    QPushButton *button = new QPushButton("Нажми меня");

    // 3. Размещаем кнопку внутри окна через Layout
    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->addWidget(button);

    // 4. Связываем сигнал нажатия кнопки со слотом (лямбда-функцией)
    QObject::connect(button, &QPushButton::clicked, [&window]() {
        QMessageBox::information(&window, "Событие", "Кнопка была нажата!");
    });

    window.show();
    return app.exec();
}
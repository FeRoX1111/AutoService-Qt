#include "mainwindow.h"

#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QIntValidator>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Учёт автомобилей автосервиса");
    setMinimumSize(400, 350);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *layout = new QVBoxLayout(central);

    QLabel *title = new QLabel("Расчёт следующего ТО");
    title->setStyleSheet(
        "font-size: 22px; font-weight: bold;"
        );

    QLabel *currentLabel = new QLabel("Текущий пробег (км):");
    currentMileage = new QLineEdit();
    currentMileage->setPlaceholderText("Например: 45000");
    currentMileage->setValidator(new QIntValidator(0, 10000000, this));

    QLabel *lastLabel = new QLabel("Пробег при последнем ТО (км):");
    lastServiceMileage = new QLineEdit();
    lastServiceMileage->setPlaceholderText("Например: 40000");
    lastServiceMileage->setValidator(new QIntValidator(0, 10000000, this));

    QLabel *intervalLabel = new QLabel("Межсервисный интервал (км):");
    serviceInterval = new QLineEdit();
    serviceInterval->setPlaceholderText("Например: 10000");
    serviceInterval->setValidator(new QIntValidator(1, 10000000, this));

    calculateButton = new QPushButton("Рассчитать ТО");

    resultLabel = new QLabel("Здесь появится результат");
    resultLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold;"
        );

    layout->addWidget(title);
    layout->addWidget(currentLabel);
    layout->addWidget(currentMileage);
    layout->addWidget(lastLabel);
    layout->addWidget(lastServiceMileage);
    layout->addWidget(intervalLabel);
    layout->addWidget(serviceInterval);
    layout->addWidget(calculateButton);
    layout->addWidget(resultLabel);

    connect(calculateButton, &QPushButton::clicked,
            this, &MainWindow::calculateService);
}

MainWindow::~MainWindow()
{
}

void MainWindow::calculateService()
{
    bool ok1, ok2, ok3;

    int current = currentMileage->text().toInt(&ok1);
    int last = lastServiceMileage->text().toInt(&ok2);
    int interval = serviceInterval->text().toInt(&ok3);

    if (!ok1 || !ok2 || !ok3)
    {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Заполните все поля правильно!"
            );
        return;
    }

    if (interval <= 0 || current < last)
    {
        QMessageBox::warning(
            this,
            "Ошибка",
            "Проверьте введённые значения!"
            );
        return;
    }

    int nextService = last + interval;
    int remaining = nextService - current;

    if (remaining > 0)
    {
        resultLabel->setStyleSheet(
            "font-size: 16px; font-weight: bold; color: green;"
            );

        resultLabel->setText(
            "До следующего ТО осталось: "
            + QString::number(remaining) + " км"
            );
    }
    else
    {
        resultLabel->setStyleSheet(
            "font-size: 16px; font-weight: bold; color: red;"
            );

        resultLabel->setText(
            "Пора проходить ТО! "
            "Просрочка: "
            + QString::number(-remaining) + " км"
            );
    }
}

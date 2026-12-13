#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineEdit;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void calculateService();

private:
    QLineEdit *currentMileage;
    QLineEdit *lastServiceMileage;
    QLineEdit *serviceInterval;

    QLabel *resultLabel;

    QPushButton *calculateButton;
};

#endif

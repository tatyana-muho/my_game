#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include "gamewidget.h"
#include "recordsmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startLevel1();
    void startLevel2();
    void startLevel3();
    void startGame(int level);  // <--- ДОБАВЬТЕ ЭТУ СТРОКУ
    void onGameWon();
    void onGameLost();
    void updateTimerDisplay(int seconds);
    void onGameWonWithTime(int time);
    void onPauseButtonClicked();    // <--- ДОБАВЛЕНО
    void onRestartButtonClicked();

private:
    Ui::MainWindow *ui;
    QStackedWidget* stackedWidget;
    QWidget* menuWidget;
    GameWidget* gameWidget;
    QLabel* timerLabel;
    QLabel* levelLabel;
    RecordsManager recordsManager;
    QLabel* recordLabel;

    void setupMenu();
    void setupGameUI();
};

#endif // MAINWINDOW_H
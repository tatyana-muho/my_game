#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include "soundmanager.h"   // <--- ДОБАВЬТЕ

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("🐰 Ну, погоди! Побег из лабиринта");
    setFixedSize(700, 700);

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    setupMenu();
    setupGameUI();

    stackedWidget->setCurrentWidget(menuWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupMenu()
{
    menuWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(menuWidget);

    QLabel* title = new QLabel("🐰 Ну, погоди!\nПобег из лабиринта");
    title->setAlignment(Qt::AlignCenter);
    QFont titleFont = title->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);

    layout->addSpacing(50);

    QPushButton* btn1 = new QPushButton("🌿 Уровень 1 (5x5) - 15 сек");
    QPushButton* btn2 = new QPushButton("🌳 Уровень 2 (7x7) - 25 сек");
    QPushButton* btn3 = new QPushButton("🌲 Уровень 3 (9x9) - 45 сек");

    btn1->setFixedHeight(50);
    btn2->setFixedHeight(50);
    btn3->setFixedHeight(50);

    connect(btn1, &QPushButton::clicked, this, &MainWindow::startLevel1);
    connect(btn2, &QPushButton::clicked, this, &MainWindow::startLevel2);
    connect(btn3, &QPushButton::clicked, this, &MainWindow::startLevel3);

    layout->addWidget(btn1);
    layout->addWidget(btn2);
    layout->addWidget(btn3);

    layout->addSpacing(30);

    QPushButton* btnExit = new QPushButton("Выйти");
    connect(btnExit, &QPushButton::clicked, this, &QMainWindow::close);
    layout->addWidget(btnExit);

    layout->setAlignment(Qt::AlignCenter);
    menuWidget->setLayout(layout);
    stackedWidget->addWidget(menuWidget);

    // ===== МУЗЫКА МЕНЮ =====
    SoundManager::getInstance().stopAll();
    SoundManager::getInstance().playMenuMusic();
}

void MainWindow::setupGameUI()
{
    gameWidget = new GameWidget(this);

    QWidget* gameContainer = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(gameContainer);

    QHBoxLayout* infoLayout = new QHBoxLayout();
    levelLabel = new QLabel("Уровень: 1");
    timerLabel = new QLabel("⏱️ 30");
    recordLabel = new QLabel("🏆 Рекорд: --");

    QFont infoFont = timerLabel->font();
    infoFont.setPointSize(14);
    infoFont.setBold(true);
    levelLabel->setFont(infoFont);
    timerLabel->setFont(infoFont);
    recordLabel->setFont(infoFont);

    // ===== НОВЫЕ КНОПКИ =====
    QPushButton* btnPause = new QPushButton("⏸");
    btnPause->setFixedSize(40, 40);
    btnPause->setToolTip("Пауза");
    connect(btnPause, &QPushButton::clicked, this, &MainWindow::onPauseButtonClicked);

    QPushButton* btnRestart = new QPushButton("🔄");
    btnRestart->setFixedSize(40, 40);
    btnRestart->setToolTip("Перезапустить уровень");
    connect(btnRestart, &QPushButton::clicked, this, &MainWindow::onRestartButtonClicked);

    QPushButton* btnMenu = new QPushButton("🏠 Меню");
    connect(btnMenu, &QPushButton::clicked, [this]() {
        gameWidget->stopGame();
        stackedWidget->setCurrentWidget(menuWidget);

        SoundManager::getInstance().stopAll();
        SoundManager::getInstance().playMenuMusic();
    });

    infoLayout->addWidget(levelLabel);
    infoLayout->addStretch();
    infoLayout->addWidget(timerLabel);
    infoLayout->addStretch();
    infoLayout->addWidget(recordLabel);
    infoLayout->addStretch();
    infoLayout->addWidget(btnPause);      // <--- ДОБАВЛЕНО
    infoLayout->addWidget(btnRestart);    // <--- ДОБАВЛЕНО
    infoLayout->addWidget(btnMenu);

    mainLayout->addLayout(infoLayout);
    mainLayout->addWidget(gameWidget);

    QLabel* hint = new QLabel("💡 Кликайте на соседние клетки, чтобы заяц двигался к выходу!");
    hint->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(hint);

    gameContainer->setLayout(mainLayout);
    stackedWidget->addWidget(gameContainer);

    connect(gameWidget, &GameWidget::gameWon, this, &MainWindow::onGameWon);
    connect(gameWidget, &GameWidget::gameLost, this, &MainWindow::onGameLost);
    connect(gameWidget, &GameWidget::timeUpdated, this, &MainWindow::updateTimerDisplay);
    connect(gameWidget, &GameWidget::gameWonWithTime, this, &MainWindow::onGameWonWithTime);
}

void MainWindow::startLevel1() { startGame(1); }
void MainWindow::startLevel2() { startGame(2); }
void MainWindow::startLevel3() { startGame(3); }

void MainWindow::startGame(int level)
{
    stackedWidget->setCurrentIndex(1);
    levelLabel->setText(QString("Уровень: %1").arg(level));

    // ===== МУЗЫКА УРОВНЯ =====
    SoundManager::getInstance().stopAll();
    SoundManager::getInstance().playLevelMusic(level);

    int record = recordsManager.getRecord(level);
    if (record > 0) {
        recordLabel->setText(QString("🏆 Рекорд: %1 сек").arg(record));
    } else {
        recordLabel->setText("🏆 Рекорд: --");
    }

    gameWidget->startNewGame(level);
}

void MainWindow::onGameWon()
{
    SoundManager::getInstance().stopAll();
    SoundManager::getInstance().playWinSound();

    QMessageBox::information(this, "Победа!",
                             "🎉 Поздравляем!\nЗаяц успешно сбежал от волка!\n\nНажмите 🔄 чтобы пройти уровень заново");
}

void MainWindow::onGameLost()
{
    SoundManager::getInstance().stopAll();
    SoundManager::getInstance().playLoseSound();

    QMessageBox::warning(this, "Поражение!",
                         "😱 Волк догнал зайца!\nПопробуйте еще раз!\n\nНажмите 🔄 чтобы повторить уровень");
}

void MainWindow::onGameWonWithTime(int time)
{
    int level = levelLabel->text().split(" ")[1].toInt();
    recordsManager.updateRecord(level, time);

    int record = recordsManager.getRecord(level);
    recordLabel->setText(QString("🏆 Рекорд: %1 сек").arg(record));
}

void MainWindow::updateTimerDisplay(int seconds)
{
    timerLabel->setText(QString("⏱️ %1").arg(seconds));
}

void MainWindow::onPauseButtonClicked()
{
    if (gameWidget->isPaused()) {
        gameWidget->resumeGame();
    } else {
        gameWidget->pauseGame();
    }
}

void MainWindow::onRestartButtonClicked()
{
    int currentLevel = levelLabel->text().split(" ")[1].toInt();

    // Переключаем музыку уровня
    SoundManager::getInstance().stopAll();
    SoundManager::getInstance().playLevelMusic(currentLevel);

    gameWidget->restartLevel();

    int record = recordsManager.getRecord(currentLevel);
    if (record > 0) {
        recordLabel->setText(QString("🏆 Рекорд: %1 сек").arg(record));
    } else {
        recordLabel->setText("🏆 Рекорд: --");
    }
}
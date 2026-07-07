#include "gamewidget.h"
#include <QMouseEvent>
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QDebug>
#include <QCoreApplication>

GameWidget::GameWidget(QWidget *parent)
    : QGraphicsView(parent)
{
    setScene(&scene);
    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(600, 600);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GameWidget::updateTimer);

    jumpTimer = new QTimer(this);
    connect(jumpTimer, &QTimer::timeout, this, &GameWidget::animateJump);

    rabbit = nullptr;
    wolf = nullptr;
    gameActive = false;
    jumpCount = 0;
    firstStart = true;
}

GameWidget::~GameWidget()
{
    delete timer;
    delete jumpTimer;
}

void GameWidget::startNewGame(int level)
{
    scene.clear();
    rabbit = nullptr;
    wolf = nullptr;
    gameActive = false;
    jumpCount = 0;

    int rows, cols;
    switch (level) {
    case 1: rows = 5; cols = 5; maxTime = 30; break;
    case 2: rows = 7; cols = 7; maxTime = 60; break;
    case 3: rows = 9; cols = 9; maxTime = 120; break;
    default: rows = 5; cols = 5; maxTime = 30;
    }

    maze = Maze(rows, cols);
    maze.generateMaze();

    currentLevel = level;

    if (firstStart) {
        firstStart = false;
        QTimer::singleShot(10, this, &GameWidget::delayedStart);
    } else {
        delayedStart();
    }
}

void GameWidget::delayedStart()
{
    int rows = maze.getRows();
    int cols = maze.getCols();

    int w = width();
    int h = height();

    if (w < 10) w = 600;
    if (h < 10) h = 600;

    cellSize = qMin(w, h) / qMax(rows, cols);
    cellSize = qMin(cellSize, 50);

    finishCell = nullptr;  // <--- ДОБАВЛЕНО
    drawMaze();
    placeRabbitOnly();

    timeLeft = maxTime;
    emit timeUpdated(timeLeft);
    gameActive = true;
    timer->start(1000);
}

void GameWidget::drawMaze()
{
    int rows = maze.getRows();
    int cols = maze.getCols();

    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int x = offsetX + j * cellSize;
            int y = offsetY + i * cellSize;

            QGraphicsRectItem* cell = new QGraphicsRectItem(x, y, cellSize, cellSize);

            if (maze.isWall(i, j)) {
                cell->setBrush(QBrush(Qt::darkGray));
                cell->setPen(QPen(Qt::black, 1));
            } else {
                cell->setBrush(QBrush(QColor(240, 240, 240)));
                cell->setPen(QPen(Qt::lightGray, 1));
            }

            scene.addItem(cell);
            cells[i][j] = cell;
        }
    }

    // Сохраняем клетку финиша и подсвечиваем её зелёным
    QPoint finish = maze.getFinish();
    finishCell = cells[finish.x()][finish.y()];
    finishCell->setBrush(QBrush(QColor(144, 238, 144)));
}

void GameWidget::placeRabbitOnly()
{
    QPoint start = maze.getStart();

    QPixmap rabbitPix;

    // Загружаем картинку зайца
    QString appPath = QCoreApplication::applicationDirPath();
    QString rabbitPath = appPath + "/images/rabbit.png";
    rabbitPix.load(rabbitPath);

    // Если картинка не загрузилась - рисуем кружочек
    if (rabbitPix.isNull()) {
        qDebug() << "Не удалось загрузить картинку зайца по пути:" << rabbitPath;
        rabbitPix = QPixmap(cellSize - 10, cellSize - 10);
        rabbitPix.fill(Qt::transparent);
        QPainter painter(&rabbitPix);
        painter.setBrush(QBrush(Qt::green));
        painter.drawEllipse(0, 0, cellSize - 10, cellSize - 10);
    }

    rabbitPix = rabbitPix.scaled(cellSize - 10, cellSize - 10,
                                 Qt::KeepAspectRatio, Qt::SmoothTransformation);

    int rows = maze.getRows();
    int cols = maze.getCols();
    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    // Создаём зайца
    rabbit = new QGraphicsPixmapItem(rabbitPix);
    rabbit->setPos(offsetX + start.y() * cellSize + 5,
                   offsetY + start.x() * cellSize + 5);
    rabbit->setZValue(10);
    scene.addItem(rabbit);
    rabbitPos = start;

    // Волка пока нет
    wolf = nullptr;
}

void GameWidget::mousePressEvent(QMouseEvent *event)
{
    if (!gameActive) return;

    QPointF scenePos = mapToScene(event->pos());
    int rows = maze.getRows();
    int cols = maze.getCols();
    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    int col = (scenePos.x() - offsetX) / cellSize;
    int row = (scenePos.y() - offsetY) / cellSize;

    if (row < 0 || row >= rows || col < 0 || col >= cols) return;

    if (maze.isValidMove(rabbitPos.x(), rabbitPos.y(), row, col)) {
        moveRabbitTo(row, col);
    }
}

void GameWidget::moveRabbitTo(int row, int col)
{
    int rows = maze.getRows();
    int cols = maze.getCols();
    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    rabbit->setPos(offsetX + col * cellSize + 5,
                   offsetY + row * cellSize + 5);

    rabbitPos = QPoint(row, col);

    if (rabbitPos == maze.getFinish()) {
        // Делаем клетку финиша белой
        if (finishCell) {
            finishCell->setBrush(QBrush(QColor(240, 240, 240)));
        }

        gameActive = false;
        timer->stop();
        animateWin();
        emit gameWon();
    }
}

void GameWidget::updateTimer()
{
    timeLeft--;
    emit timeUpdated(timeLeft);

    if (timeLeft <= 0) {
        gameActive = false;
        timer->stop();
        animateLose();  // Волк появляется здесь!
        emit gameLost();
    }
}

void GameWidget::animateWin()
{
    showMessage("🎉 ПОБЕДА! 🎉\nЗаяц спасся!", Qt::green);

    jumpCount = 0;
    originalPos = rabbit->pos();
    jumpTimer->start(100);

    // Отправляем сигнал о победе с временем
    emit gameWonWithTime(maxTime - timeLeft);  // <--- ДОБАВЛЕНО
}

void GameWidget::animateJump()
{
    jumpCount++;
    if (jumpCount > 6) {
        jumpTimer->stop();
        rabbit->setPos(originalPos);
        return;
    }

    if (jumpCount % 2 == 1) {
        rabbit->setPos(originalPos.x(), originalPos.y() - 15);
    } else {
        rabbit->setPos(originalPos.x(), originalPos.y());
    }
}

void GameWidget::animateLose()
{
    showMessage("😱 ВОЛК ДОГНАЛ ЗАЙЦА! 😱", Qt::red);

    // Загружаем картинку волка
    QPixmap wolfPix;
    QString appPath = QCoreApplication::applicationDirPath();
    QString wolfPath = appPath + "/images/wolf.png";
    wolfPix.load(wolfPath);

    if (wolfPix.isNull()) {
        qDebug() << "Не удалось загрузить картинку волка по пути:" << wolfPath;
        wolfPix = QPixmap(cellSize - 10, cellSize - 10);
        wolfPix.fill(Qt::transparent);
        QPainter painter(&wolfPix);
        painter.setBrush(QBrush(Qt::red));
        painter.drawEllipse(0, 0, cellSize - 10, cellSize - 10);
    }

    wolfPix = wolfPix.scaled(cellSize - 10, cellSize - 10,
                             Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // Находим соседнюю клетку для волка (рядом с зайцем)
    int wolfRow = rabbitPos.x();
    int wolfCol = rabbitPos.y();

    // Проверяем соседние клетки (вверх, вниз, влево, вправо)
    bool found = false;

    // Вверх
    if (wolfRow > 0 && maze.isPath(wolfRow - 1, wolfCol)) {
        wolfRow--;
        found = true;
    }
    // Вниз
    else if (wolfRow < maze.getRows() - 1 && maze.isPath(wolfRow + 1, wolfCol)) {
        wolfRow++;
        found = true;
    }
    // Влево
    else if (wolfCol > 0 && maze.isPath(wolfRow, wolfCol - 1)) {
        wolfCol--;
        found = true;
    }
    // Вправо
    else if (wolfCol < maze.getCols() - 1 && maze.isPath(wolfRow, wolfCol + 1)) {
        wolfCol++;
        found = true;
    }

    // Если не нашли соседнюю клетку (заяц в тупике), ставим волка на старт
    if (!found) {
        QPoint start = maze.getStart();
        wolfRow = start.x();
        wolfCol = start.y();
    }

    int rows = maze.getRows();
    int cols = maze.getCols();
    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    // Создаём волка
    wolf = new QGraphicsPixmapItem(wolfPix);
    wolf->setPos(offsetX + wolfCol * cellSize + 5,
                 offsetY + wolfRow * cellSize + 5);
    wolf->setZValue(10);
    scene.addItem(wolf);

    // Анимация: волк бежит к зайцу
    QPointF wolfStartPos = wolf->pos();
    QPointF rabbitPos = rabbit->pos();

    float stepX = (rabbitPos.x() - wolfStartPos.x()) / 10;
    float stepY = (rabbitPos.y() - wolfStartPos.y()) / 10;

    for (int i = 1; i <= 10; i++) {
        wolf->setPos(wolfStartPos.x() + stepX * i,
                     wolfStartPos.y() + stepY * i);
    }
}

void GameWidget::showMessage(const QString& text, const QColor& color)
{
    QGraphicsTextItem* message = new QGraphicsTextItem(text);
    QFont font = message->font();
    font.setPointSize(20);
    font.setBold(true);
    message->setFont(font);
    message->setDefaultTextColor(color);
    message->setPos(width()/2 - 150, height()/2 - 50);
    scene.addItem(message);
}

void GameWidget::stopGame()
{
    gameActive = false;
    timer->stop();
    jumpTimer->stop();
}

void GameWidget::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);

    if (gameActive && maze.getRows() > 0) {
        int rows = maze.getRows();
        int cols = maze.getCols();

        cellSize = qMin(width(), height()) / qMax(rows, cols);
        cellSize = qMin(cellSize, 50);

        finishCell = nullptr;  // <--- ДОБАВЛЕНО
        scene.clear();
        drawMaze();
        placeRabbitOnly();

        rabbit->setPos(offsetX + rabbitPos.y() * cellSize + 5,
                       offsetY + rabbitPos.x() * cellSize + 5);
    }
}
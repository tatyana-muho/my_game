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
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QAbstractAnimation>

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

    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &GameWidget::animateMove);

    rabbit = nullptr;
    wolf = nullptr;
    gameActive = false;
    jumpCount = 0;
    firstStart = true;
    moveStep = 0;
    finishCell = nullptr;
    paused = false;
}

GameWidget::~GameWidget()
{
    delete timer;
    delete jumpTimer;
    delete moveTimer;
}

void GameWidget::startNewGame(int level)
{
    scene.clear();
    rabbit = nullptr;
    wolf = nullptr;
    gameActive = false;
    jumpCount = 0;
    finishCell = nullptr;

    int rows, cols;
    switch (level) {
    case 1: rows = 5; cols = 5; maxTime = 15; break;
    case 2: rows = 7; cols = 7; maxTime = 25; break;
    case 3: rows = 9; cols = 9; maxTime = 45; break;
    default: rows = 5; cols = 5; maxTime = 15;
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

    QPoint finish = maze.getFinish();
    finishCell = cells[finish.x()][finish.y()];
    finishCell->setBrush(QBrush(QColor(144, 238, 144)));
}

void GameWidget::placeRabbitOnly()
{
    QPoint start = maze.getStart();

    QPixmap rabbitPix;

    QString appPath = QCoreApplication::applicationDirPath();
    QString rabbitPath = appPath + "/images/rabbit.png";
    rabbitPix.load(rabbitPath);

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

    rabbit = new QGraphicsPixmapItem(rabbitPix);
    rabbit->setPos(offsetX + start.y() * cellSize + 5,
                   offsetY + start.x() * cellSize + 5);
    rabbit->setZValue(10);
    scene.addItem(rabbit);
    rabbitPos = start;

    wolf = nullptr;
}

void GameWidget::mousePressEvent(QMouseEvent *event)
{
    if (!gameActive || paused) return;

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
    if (!gameActive || paused) return;

    targetMovePos = QPoint(row, col);

    int rows = maze.getRows();
    int cols = maze.getCols();
    int totalWidth = cols * cellSize;
    int totalHeight = rows * cellSize;
    offsetX = (width() - totalWidth) / 2;
    offsetY = (height() - totalHeight) / 2;

    startPos = rabbit->pos();
    endPos = QPointF(offsetX + col * cellSize + 5,
                     offsetY + row * cellSize + 5);

    moveStep = 0;
    moveTimer->start(20);
}

void GameWidget::animateMove()
{
    moveStep++;
    if (moveStep >= 10) {
        moveTimer->stop();
        rabbit->setPos(endPos);
        rabbitPos = targetMovePos;

        if (rabbitPos == maze.getFinish()) {
            if (finishCell) {
                finishCell->setBrush(QBrush(QColor(240, 240, 240)));
            }
            gameActive = false;
            timer->stop();
            animateWin();
            emit gameWon();
            emit gameWonWithTime(maxTime - timeLeft);
        }
        return;
    }

    float t = moveStep / 10.0f;
    QPointF currentPos = startPos + (endPos - startPos) * t;
    rabbit->setPos(currentPos);
}

void GameWidget::updateTimer()
{
    timeLeft--;
    emit timeUpdated(timeLeft);

    if (timeLeft <= 0) {
        gameActive = false;
        timer->stop();
        animateLose();
        emit gameLost();
    }
}

void GameWidget::animateWin()
{
    clearMessage();
    showMessage("🎉 ПОБЕДА! 🎉", QColor(255, 215, 0));

    jumpCount = 0;
    originalPos = rabbit->pos();
    jumpTimer->start(100);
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
    clearMessage();
    showMessage("😱 ПОРАЖЕНИЕ! 😱", QColor(255, 80, 80));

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

    int wolfRow = rabbitPos.x();
    int wolfCol = rabbitPos.y();

    bool found = false;

    if (wolfRow > 0 && maze.isPath(wolfRow - 1, wolfCol)) {
        wolfRow--;
        found = true;
    }
    else if (wolfRow < maze.getRows() - 1 && maze.isPath(wolfRow + 1, wolfCol)) {
        wolfRow++;
        found = true;
    }
    else if (wolfCol > 0 && maze.isPath(wolfRow, wolfCol - 1)) {
        wolfCol--;
        found = true;
    }
    else if (wolfCol < maze.getCols() - 1 && maze.isPath(wolfRow, wolfCol + 1)) {
        wolfCol++;
        found = true;
    }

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

    wolf = new QGraphicsPixmapItem(wolfPix);
    wolf->setPos(offsetX + wolfCol * cellSize + 5,
                 offsetY + wolfRow * cellSize + 5);
    wolf->setZValue(10);
    scene.addItem(wolf);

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
    clearMessage();  // Сначала удаляем старые сообщения

    // Полупрозрачный фон
    QGraphicsRectItem* background = new QGraphicsRectItem();
    background->setRect(width()/2 - 250, height()/2 - 80, 500, 160);
    background->setBrush(QBrush(QColor(0, 0, 0, 180)));
    background->setPen(QPen(Qt::white, 3));
    background->setZValue(20);
    scene.addItem(background);

    // Текст
    QGraphicsTextItem* message = new QGraphicsTextItem(text);
    QFont font = message->font();
    font.setPointSize(36);
    font.setBold(true);
    font.setFamily("Comic Sans MS");
    message->setFont(font);
    message->setDefaultTextColor(color);
    message->setPos(width()/2 - message->boundingRect().width()/2,
                    height()/2 - message->boundingRect().height()/2);
    message->setZValue(21);
    scene.addItem(message);

    // Анимация появления
    QPropertyAnimation* anim = new QPropertyAnimation(message, "scale");
    anim->setDuration(300);
    anim->setStartValue(0.5);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutBack);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void GameWidget::stopGame()
{
    gameActive = false;
    timer->stop();
    jumpTimer->stop();
    moveTimer->stop();
}

void GameWidget::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);

    if (gameActive && maze.getRows() > 0) {
        int rows = maze.getRows();
        int cols = maze.getCols();

        cellSize = qMin(width(), height()) / qMax(rows, cols);
        cellSize = qMin(cellSize, 50);

        finishCell = nullptr;
        scene.clear();
        drawMaze();
        placeRabbitOnly();

        rabbit->setPos(offsetX + rabbitPos.y() * cellSize + 5,
                       offsetY + rabbitPos.x() * cellSize + 5);
    }
}

void GameWidget::pauseGame()
{
    if (!gameActive || paused) return;

    paused = true;
    timer->stop();
    showMessage("⏸ ПАУЗА", QColor(100, 200, 255));
}

void GameWidget::resumeGame()
{
    if (!paused) return;

    paused = false;
    timer->start(1000);
    clearMessage();
}

void GameWidget::restartLevel()
{
    stopGame();
    startNewGame(currentLevel);
}

bool GameWidget::isPaused() const
{
    return paused;  // <--- ИЗМЕНЕНО
}

void GameWidget::clearMessage()
{
    QList<QGraphicsItem*> items = scene.items();
    for (QGraphicsItem* item : items) {
        if (item->zValue() >= 20) {
            scene.removeItem(item);
            delete item;
        }
    }
}
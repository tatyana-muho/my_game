#include "gamewidget.h"
#include <QMouseEvent>
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QGraphicsTextItem>
#include <QTimer>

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

    // Таймер для анимации прыжка
    jumpTimer = new QTimer(this);
    connect(jumpTimer, &QTimer::timeout, this, &GameWidget::animateJump);

    rabbit = nullptr;
    wolf = nullptr;
    gameActive = false;
    jumpCount = 0;
    firstStart = true;  // <--- ДОБАВЛЕНО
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
    gameActive = false;  // <--- ИЗМЕНЕНО: было true, стало false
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

    // Сохраняем уровень для перерисовки
    currentLevel = level;  // <--- ДОБАВЛЕНО

    // Если это первый запуск — даем время на отрисовку
    if (firstStart) {  // <--- ДОБАВЛЕНО
        firstStart = false;
        QTimer::singleShot(10, this, &GameWidget::delayedStart);
    } else {
        delayedStart();  // <--- ИЗМЕНЕНО: выносим логику в отдельную функцию
    }
}

// НОВАЯ ФУНКЦИЯ <--- ДОБАВЛЕНО ПОЛНОСТЬЮ
void GameWidget::delayedStart()
{
    int rows = maze.getRows();
    int cols = maze.getCols();

    // Берем реальные размеры виджета
    int w = width();
    int h = height();

    // Подстраховка
    if (w < 10) w = 600;
    if (h < 10) h = 600;

    cellSize = qMin(w, h) / qMax(rows, cols);
    cellSize = qMin(cellSize, 50);

    drawMaze();
    placeRabbitAndWolf();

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

    QPoint start = maze.getStart();
    QPoint finish = maze.getFinish();

    QGraphicsRectItem* startCell = cells[start.x()][start.y()];
    startCell->setBrush(QBrush(QColor(144, 238, 144)));

    QGraphicsRectItem* finishCell = cells[finish.x()][finish.y()];
    finishCell->setBrush(QBrush(QColor(255, 182, 182)));
}

void GameWidget::placeRabbitAndWolf()
{
    QPoint start = maze.getStart();
    QPoint finish = maze.getFinish();

    QPixmap rabbitPix;
    QPixmap wolfPix;

    // Пытаемся загрузить картинки
    rabbitPix.load(":/images/rabbit.png");
    wolfPix.load(":/images/wolf.png");

    // Если нет картинок - рисуем кружочки
    if (rabbitPix.isNull()) {
        rabbitPix = QPixmap(cellSize - 10, cellSize - 10);
        rabbitPix.fill(Qt::transparent);
        QPainter painter(&rabbitPix);
        painter.setBrush(QBrush(Qt::green));
        painter.drawEllipse(0, 0, cellSize - 10, cellSize - 10);
    }

    if (wolfPix.isNull()) {
        wolfPix = QPixmap(cellSize - 10, cellSize - 10);
        wolfPix.fill(Qt::transparent);
        QPainter painter(&wolfPix);
        painter.setBrush(QBrush(Qt::red));
        painter.drawEllipse(0, 0, cellSize - 10, cellSize - 10);
    }

    rabbitPix = rabbitPix.scaled(cellSize - 10, cellSize - 10,
                                 Qt::KeepAspectRatio, Qt::SmoothTransformation);
    wolfPix = wolfPix.scaled(cellSize - 10, cellSize - 10,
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
    scene.addItem(rabbit);
    rabbitPos = start;

    wolf = new QGraphicsPixmapItem(wolfPix);
    wolf->setPos(offsetX + finish.y() * cellSize + 5,
                 offsetY + finish.x() * cellSize + 5);
    scene.addItem(wolf);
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

    // Просто перемещаем зайца на новую позицию
    rabbit->setPos(offsetX + col * cellSize + 5,
                   offsetY + row * cellSize + 5);

    rabbitPos = QPoint(row, col);

    if (rabbitPos == maze.getFinish()) {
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
        animateLose();
        emit gameLost();
    }
}

void GameWidget::animateWin()
{
    showMessage("🎉 ПОБЕДА! 🎉\nЗаяц спасся!", Qt::green);

    // Простая анимация прыжка через таймер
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

    // Прыжок вверх-вниз
    if (jumpCount % 2 == 1) {
        rabbit->setPos(originalPos.x(), originalPos.y() - 15);
    } else {
        rabbit->setPos(originalPos.x(), originalPos.y());
    }
}

void GameWidget::animateLose()
{
    showMessage("😱 ВОЛК ДОГНАЛ ЗАЙЦА! 😱", Qt::red);

    // Волк бежит к зайцу (просто перемещаем)
    QPointF wolfPos = wolf->pos();
    QPointF rabbitPos = rabbit->pos();

    // Перемещаем волка к зайцу за 5 шагов
    float stepX = (rabbitPos.x() - wolfPos.x()) / 5;
    float stepY = (rabbitPos.y() - wolfPos.y()) / 5;

    for (int i = 1; i <= 5; i++) {
        wolf->setPos(wolfPos.x() + stepX * i, wolfPos.y() + stepY * i);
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

    // Если игра активна и лабиринт создан — перерисовываем
    if (gameActive && maze.getRows() > 0) {
        int rows = maze.getRows();
        int cols = maze.getCols();

        // Пересчитываем размер клетки
        cellSize = qMin(width(), height()) / qMax(rows, cols);
        cellSize = qMin(cellSize, 50);

        // Перерисовываем сцену
        scene.clear();
        drawMaze();
        placeRabbitAndWolf();

        // Восстанавливаем позицию зайца
        rabbit->setPos(offsetX + rabbitPos.y() * cellSize + 5,
                       offsetY + rabbitPos.x() * cellSize + 5);
    }
}
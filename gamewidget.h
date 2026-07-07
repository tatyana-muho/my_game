#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTimer>
#include <QLabel>
#include "maze.h"

class GameWidget : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GameWidget(QWidget *parent = nullptr);
    ~GameWidget();

    void startNewGame(int level);
    void stopGame();

signals:
    void gameWon();
    void gameLost();
    void timeUpdated(int seconds);
    void gameWonWithTime(int time);    // <--- ДОБАВЛЕНО

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateTimer();
    void animateJump();
    void delayedStart();

private:
    Maze maze;
    QGraphicsScene scene;

    QGraphicsRectItem* cells[20][20];
    QGraphicsPixmapItem* rabbit;
    QGraphicsPixmapItem* wolf;

    QPoint rabbitPos;
    int timeLeft;
    int maxTime;
    bool gameActive;
    bool firstStart;      // <--- ДОБАВЛЕНО
    int currentLevel;     // <--- ДОБАВЛЕНО
    int cellSize;
    int offsetX;
    int offsetY;
    QGraphicsRectItem* finishCell;

    QTimer* timer;
    QTimer* jumpTimer;
    int jumpCount;
    QPointF originalPos;

    void drawMaze();
    void placeRabbitOnly();
    void placeRabbitAndWolf();
    void moveRabbitTo(int row, int col);
    void animateWin();
    void animateLose();
    void showMessage(const QString& text, const QColor& color);
};

#endif // GAMEWIDGET_H
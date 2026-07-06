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

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void updateTimer();
    void animateJump();  // <--- ДОБАВЬТЕ ЭТО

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
    int cellSize;

    QTimer* timer;
    QTimer* jumpTimer;  // <--- ДОБАВЬТЕ ЭТО
    int jumpCount;      // <--- ДОБАВЬТЕ ЭТО
    QPointF originalPos; // <--- ДОБАВЬТЕ ЭТО

    void drawMaze();
    void placeRabbitAndWolf();
    void moveRabbitTo(int row, int col);
    void animateWin();
    void animateLose();
    void showMessage(const QString& text, const QColor& color);
};

#endif // GAMEWIDGET_H
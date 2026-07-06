#ifndef MAZE_H
#define MAZE_H

#include <QVector>
#include <QPoint>
#include <QRandomGenerator>

class Maze
{
public:
    Maze(int rows = 5, int cols = 5);

    void generateMaze();
    bool isWall(int row, int col) const;
    bool isPath(int row, int col) const;
    QPoint getStart() const { return start; }
    QPoint getFinish() const { return finish; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const;

private:
    int rows, cols;
    QVector<QVector<bool>> walls;
    QPoint start, finish;

    void generateDFS(int row, int col);
    bool isInBounds(int row, int col) const;
};

#endif // MAZE_H
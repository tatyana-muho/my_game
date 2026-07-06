#include "maze.h"
#include <QDebug>

Maze::Maze(int rows, int cols)
    : rows(rows), cols(cols)
{
    walls.resize(rows);
    for (int i = 0; i < rows; ++i) {
        walls[i].resize(cols, true);
    }

    start = QPoint(0, 0);
    finish = QPoint(rows - 1, cols - 1);
}

void Maze::generateMaze()
{
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            walls[i][j] = true;
        }
    }

    walls[0][0] = false;
    generateDFS(0, 0);
    walls[rows-1][cols-1] = false;
}

void Maze::generateDFS(int row, int col)
{
    QVector<QPair<int, int>> directions = {
        {-2, 0}, {2, 0}, {0, -2}, {0, 2}
    };

    std::shuffle(directions.begin(), directions.end(),
                 *QRandomGenerator::global());

    for (const auto& dir : directions) {
        int newRow = row + dir.first;
        int newCol = col + dir.second;

        if (isInBounds(newRow, newCol) && walls[newRow][newCol]) {
            int wallRow = row + dir.first / 2;
            int wallCol = col + dir.second / 2;
            walls[wallRow][wallCol] = false;
            walls[newRow][newCol] = false;

            generateDFS(newRow, newCol);
        }
    }
}

bool Maze::isInBounds(int row, int col) const
{
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

bool Maze::isWall(int row, int col) const
{
    if (!isInBounds(row, col)) return true;
    return walls[row][col];
}

bool Maze::isPath(int row, int col) const
{
    return !isWall(row, col);
}

bool Maze::isValidMove(int fromRow, int fromCol, int toRow, int toCol) const
{
    if (!isInBounds(toRow, toCol)) return false;

    int dr = abs(toRow - fromRow);
    int dc = abs(toCol - fromCol);
    if ((dr == 1 && dc == 0) || (dr == 0 && dc == 1)) {
        return !walls[toRow][toCol];
    }
    return false;
}
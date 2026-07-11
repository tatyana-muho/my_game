#include "testmaze.h"

void TestMaze::testMazeGeneration()
{
    Maze maze(5, 5);
    maze.generateMaze();

    QVERIFY(maze.getRows() == 5);
    QVERIFY(maze.getCols() == 5);
}

void TestMaze::testStartAndFinish()
{
    Maze maze(5, 5);
    maze.generateMaze();

    QPoint start = maze.getStart();
    QVERIFY(start.x() == 0 && start.y() == 0);
    QVERIFY(!maze.isWall(0, 0));

    QPoint finish = maze.getFinish();
    QVERIFY(finish.x() == 4 && finish.y() == 4);
    QVERIFY(!maze.isWall(4, 4));
}

void TestMaze::testWallDetection()
{
    Maze maze(5, 5);
    maze.generateMaze();

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            QVERIFY(maze.isPath(i, j) == !maze.isWall(i, j));
        }
    }
}

void TestMaze::testValidMoves()
{
    Maze maze(5, 5);
    maze.generateMaze();

    QPoint start = maze.getStart();
    bool hasValidMove = false;

    if (start.y() + 1 < 5 && !maze.isWall(start.x(), start.y() + 1)) {
        QVERIFY(maze.isValidMove(start.x(), start.y(), start.x(), start.y() + 1));
        hasValidMove = true;
    }
    if (start.x() + 1 < 5 && !maze.isWall(start.x() + 1, start.y())) {
        QVERIFY(maze.isValidMove(start.x(), start.y(), start.x() + 1, start.y()));
        hasValidMove = true;
    }

    QVERIFY(hasValidMove);
}

void TestMaze::testInvalidMoves()
{
    Maze maze(5, 5);
    maze.generateMaze();

    QVERIFY(!maze.isValidMove(0, 0, 1, 1));
    QVERIFY(!maze.isValidMove(0, 0, 2, 0));
    QVERIFY(!maze.isValidMove(0, 0, -1, 0));
    QVERIFY(!maze.isValidMove(4, 4, 5, 4));
}

void TestMaze::testPathExists()
{
    Maze maze(5, 5);
    maze.generateMaze();

    QPoint start = maze.getStart();
    bool hasMove = false;

    hasMove |= maze.isValidMove(start.x(), start.y(), start.x() + 1, start.y());
    hasMove |= maze.isValidMove(start.x(), start.y(), start.x() - 1, start.y());
    hasMove |= maze.isValidMove(start.x(), start.y(), start.x(), start.y() + 1);
    hasMove |= maze.isValidMove(start.x(), start.y(), start.x(), start.y() - 1);

    QVERIFY(hasMove);
}

void TestMaze::testMazeDifferentSizes()
{
    int sizes[] = {3, 5, 7, 9};
    for (int size : sizes) {
        Maze maze(size, size);
        maze.generateMaze();

        QVERIFY(maze.getRows() == size);
        QVERIFY(maze.getCols() == size);
        QVERIFY(!maze.isWall(0, 0));
        QVERIFY(!maze.isWall(size - 1, size - 1));
    }
}
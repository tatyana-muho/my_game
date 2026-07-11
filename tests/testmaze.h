#ifndef TESTMAZE_H
#define TESTMAZE_H

#include <QObject>
#include <QTest>
#include "../maze.h"

class TestMaze : public QObject
{
    Q_OBJECT

private slots:
    void testMazeGeneration();
    void testStartAndFinish();
    void testWallDetection();
    void testValidMoves();
    void testInvalidMoves();
    void testPathExists();
    void testMazeDifferentSizes();
};

#endif // TESTMAZE_H
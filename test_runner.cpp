#include <QCoreApplication>
#include <QTest>
#include "tests/testmaze.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    TestMaze testMaze;
    return QTest::qExec(&testMaze, argc, argv);
}
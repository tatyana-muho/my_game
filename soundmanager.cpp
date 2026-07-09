#include "soundmanager.h"
#include <QDebug>
#include <QCoreApplication>

SoundManager::SoundManager()
{
    menuPlayer = new QSoundEffect(this);
    levelPlayer = new QSoundEffect(this);
    winPlayer = new QSoundEffect(this);
    losePlayer = new QSoundEffect(this);
}

SoundManager::~SoundManager()
{
    delete menuPlayer;
    delete levelPlayer;
    delete winPlayer;
    delete losePlayer;
}

SoundManager& SoundManager::getInstance()
{
    static SoundManager instance;
    return instance;
}

void SoundManager::playSound(QSoundEffect* player, const QString& path, int loopCount)
{
    if (!player) return;

    qDebug() << "Воспроизведение:" << path;

    player->stop();
    player->setSource(QUrl::fromLocalFile(path));
    player->setLoopCount(loopCount);
    player->play();
}

void SoundManager::playMenuMusic()
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString path = appPath + "/sounds/menu_music.wav";
    playSound(menuPlayer, path, QSoundEffect::Infinite);
}

void SoundManager::playLevelMusic(int level)
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString fileName;
    switch (level) {
    case 1: fileName = "level1_music.wav"; break;
    case 2: fileName = "level2_music.wav"; break;
    case 3: fileName = "level3_music.wav"; break;
    default: fileName = "level1_music.wav";
    }
    QString path = appPath + "/sounds/" + fileName;
    playSound(levelPlayer, path, QSoundEffect::Infinite);
}

void SoundManager::playWinSound()
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString path = appPath + "/sounds/win_sound.wav";
    playSound(winPlayer, path, 1);
}

void SoundManager::playLoseSound()
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString path = appPath + "/sounds/lose_sound.wav";
    playSound(losePlayer, path, 1);
}

void SoundManager::stopAll()
{
    menuPlayer->stop();
    levelPlayer->stop();
    winPlayer->stop();
    losePlayer->stop();
}
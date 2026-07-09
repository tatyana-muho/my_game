#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QSoundEffect>
#include <QUrl>

class SoundManager : public QObject
{
    Q_OBJECT

public:
    static SoundManager& getInstance();

    void playMenuMusic();
    void playLevelMusic(int level);
    void playWinSound();
    void playLoseSound();
    void stopAll();

private:
    SoundManager();
    ~SoundManager();

    QSoundEffect* menuPlayer;
    QSoundEffect* levelPlayer;
    QSoundEffect* winPlayer;
    QSoundEffect* losePlayer;

    void playSound(QSoundEffect* player, const QString& path, int loopCount = 1);
};

#endif // SOUNDMANAGER_H
#ifndef RECORDSMANAGER_H
#define RECORDSMANAGER_H

#include <QString>
#include <QMap>
#include <QJsonObject>

class RecordsManager
{
public:
    RecordsManager();

    // Загружает рекорды из файла
    void loadRecords();

    // Сохраняет рекорды в файл
    void saveRecords();

    // Получить рекорд для уровня (возвращает -1, если рекорда нет)
    int getRecord(int level) const;

    // Обновить рекорд, если новое время лучше
    void updateRecord(int level, int time);

    // Проверить, побит ли рекорд
    bool isRecordBroken(int level, int time) const;

private:
    QMap<int, int> records;  // уровень -> лучшее время (в секундах)
    QString filePath;

    // Преобразование в JSON для сохранения
    QJsonObject toJson() const;

    // Преобразование из JSON после загрузки
    void fromJson(const QJsonObject& json);
};

#endif // RECORDSMANAGER_H
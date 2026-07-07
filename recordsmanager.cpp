#include "recordsmanager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QCoreApplication>

RecordsManager::RecordsManager()
{
    // Путь к файлу с рекордами (рядом с .exe)
    QString appPath = QCoreApplication::applicationDirPath();
    filePath = appPath + "/records.json";

    // Загружаем рекорды при создании
    loadRecords();
}

void RecordsManager::loadRecords()
{
    QFile file(filePath);
    if (!file.exists()) {
        // Если файла нет — создаём с пустыми рекордами
        records.clear();
        return;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Не удалось открыть файл с рекордами для чтения";
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        qDebug() << "Ошибка парсинга JSON в файле рекордов";
        return;
    }

    fromJson(doc.object());
}

void RecordsManager::saveRecords()
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Не удалось открыть файл с рекордами для записи";
        return;
    }

    QJsonDocument doc(toJson());
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

int RecordsManager::getRecord(int level) const
{
    if (records.contains(level)) {
        return records[level];
    }
    return -1;  // Рекорда нет
}

bool RecordsManager::isRecordBroken(int level, int time) const
{
    if (!records.contains(level)) {
        return true;  // Если рекорда нет — любой результат это рекорд
    }
    return time < records[level];  // Чем меньше время, тем лучше
}

void RecordsManager::updateRecord(int level, int time)
{
    if (isRecordBroken(level, time)) {
        records[level] = time;
        saveRecords();
    }
}

QJsonObject RecordsManager::toJson() const
{
    QJsonObject json;
    for (auto it = records.begin(); it != records.end(); ++it) {
        json[QString("level%1").arg(it.key())] = it.value();
    }
    return json;
}

void RecordsManager::fromJson(const QJsonObject& json)
{
    records.clear();
    for (const QString& key : json.keys()) {
        if (key.startsWith("level")) {
            int level = key.mid(5).toInt();
            if (level > 0) {
                records[level] = json[key].toInt();
            }
        }
    }
}
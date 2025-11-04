#ifndef BOOKDATA_H
#define BOOKDATA_H

#include <QString>
#include <QStringList>

// Структура для хранения данных о книге
struct BookData {
    QString title;
    QString author;
    int publicationYear = 0;
    QString genre;
    bool isAvailable = false;
};

// Глобальный список доступных жанров
const QStringList AvailableGenres = {
    "Фантастика",
    "Детектив",
    "Роман",
    "Научная литература",
    "Биография"
};

#endif // BOOKDATA_H

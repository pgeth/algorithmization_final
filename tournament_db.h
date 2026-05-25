#pragma once
#include <vector>
#include <string>
#include "team.h"

// Класс для управления базой данных турнирной таблицы.
// Внутри хранится вектор команд; все операции с БД идут через методы класса.
class TournamentDB {
private:
    std::vector<Team> teams;  // Список всех команд

    // Пересчитать места по количеству очков (больше очков = меньший номер места)
    void recalculatePlaces();

    // Сбросить все места в -1 (не определено)
    void resetPlaces();

    // Вывод шапки таблицы (используется в нескольких методах)
    void printHeader() const;

    // Вывод одной строки таблицы
    void printRow(int idx, const Team& t) const;

public:
    // --- Пункты меню ---

    // 1. Загрузить БД из файла
    bool loadFromFile(const std::string& filename);

    // 5. Сохранить БД в файл
    bool saveToFile(const std::string& filename);

    // 2. Просмотреть таблицу
    void view() const;

    // 3. Добавить новую команду
    void addTeam();

    // 4. Удалить команду по номеру в списке
    void deleteTeam();

    // 6. Сортировка по названию команды (ключевое поле *)
    void sortByName();

    // 7. Поиск по названию команды (ключевое поле *)
    void searchByName() const;

    // 8. Выборка команд по диапазону очков (поле **)
    void filterByPoints() const;

    // 9. Индивидуальная задача 1: внести результаты очередного тура
    void processTour();

    // 10. Индивидуальная задача 2: показать топ-3 команды
    void showTop3() const;
};

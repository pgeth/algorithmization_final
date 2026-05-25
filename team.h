#pragma once
#include <string>

// Структура для хранения данных об одной команде в турнире
struct Team
{
  std::string name;    // Название команды
  int place;           // Место в таблице (-1 = не определено)
  unsigned int games;  // Количество сыгранных игр
  unsigned int wins;   // Количество побед
  unsigned int draws;  // Количество ничьих
  unsigned int losses; // Количество поражений

  // Конструктор по умолчанию: место неизвестно, то по нулям
  Team();

  // Конструктор с параметрами
  Team(const std::string &n, unsigned int g, unsigned int w,
       unsigned int d, unsigned int l);

  // Вычисляемое поле: очки (победа = 3, ничья = 1, поражение = 0)
  unsigned int getPoints() const;
};

#include <iostream>
#include <string>
#include <limits>
#include "tournament_db.h"

// Главное меню
void printMenu()
{
  std::cout << "\n";
  std::cout << "╔══════════════════════════════════════════╗\n";
  std::cout << "║       ТУРНИРНАЯ ТАБЛИЦА — МЕНЮ          ║\n";
  std::cout << "╠══════════════════════════════════════════╣\n";
  std::cout << "║  1.  Загрузить БД из файла               ║\n";
  std::cout << "║  2.  Просмотреть таблицу                 ║\n";
  std::cout << "║  3.  Добавить команду                    ║\n";
  std::cout << "║  4.  Удалить команду                     ║\n";
  std::cout << "║  5.  Сохранить БД в файл                 ║\n";
  std::cout << "║  6.  Сортировать по названию команды     ║\n";
  std::cout << "║  7.  Поиск по названию команды           ║\n";
  std::cout << "║  8.  Выборка по диапазону очков          ║\n";
  std::cout << "║  9.  Внести результаты тура              ║\n";
  std::cout << "║  10. Показать топ-3 команды              ║\n";
  std::cout << "║  0.  Выход                               ║\n";
  std::cout << "╚══════════════════════════════════════════╝\n";
  std::cout << "Ваш выбор: ";
}

int main()
{
  TournamentDB db;
  const std::string defaultFile = "teams.txt";

  std::cout << "╔══════════════════════════════════════════╗\n";
  std::cout << "║  Программа: Турнирная таблица (вариант 8)║\n";
  std::cout << "╚══════════════════════════════════════════╝\n";
  std::cout << "Файл по умолчанию: " << defaultFile << "\n";

  // Пробуем загрузить БД при старте
  db.loadFromFile(defaultFile);

  int choice;

  while (true)
  {
    printMenu();

    // Если пользователь ввёл не число - сбрасываем ошибку и повторяем
    if (!(std::cin >> choice))
    {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Ошибка ввода. Введите число от 0 до 10.\n";
      continue;
    }

    switch (choice)
    {

    case 0:
      std::cout << "Выход из программы. До свидания!\n";
      return 0;

    case 1:
    {
      // Загрузка из файла. Пользователь может указать другой файл
      std::string filename;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Имя файла (Enter = " << defaultFile << "): ";
      std::getline(std::cin, filename);
      if (filename.empty())
        filename = defaultFile;
      db.loadFromFile(filename);
      break;
    }

    case 2:
      db.view();
      break;

    case 3:
      db.addTeam();
      break;

    case 4:
      db.deleteTeam();
      break;

    case 5:
    {
      // Сохранение в файл
      std::string filename;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Имя файла (Enter = " << defaultFile << "): ";
      std::getline(std::cin, filename);
      if (filename.empty())
        filename = defaultFile;
      db.saveToFile(filename);
      break;
    }

    case 6:
      db.sortByName();
      break;

    case 7:
      db.searchByName();
      break;

    case 8:
      db.filterByPoints();
      break;

    case 9:
      db.processTour();
      break;

    case 10:
      db.showTop3();
      break;

    default:
      std::cout << "Нет такого пункта. Введите число от 0 до 10.\n";
      break;
    }
  }

  return 0;
}

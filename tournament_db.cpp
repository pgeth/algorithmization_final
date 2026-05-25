#include "tournament_db.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <cctype>
#include <limits>

//
// Вспомогательные функции для выравнивания кириллицы в таблице.
// setw() работает с байтами, а каждый кириллический символ в UTF-8
// занимает 2 байта, поэтому нужно учитывать визуальную ширину строки.
//

// Возвращает количество видимых символов  в UTf-8 строке
static int visualLen(const std::string &s)
{
  int count = 0;
  for (size_t i = 0; i < s.size();)
  {
    unsigned char c = (unsigned char)s[i];
    if (c >= 0xF0)
      i += 4; // 4-байтовый символ
    else if (c >= 0xE0)
      i += 3; // 3-байтовый
    else if (c >= 0xC0)
      i += 2; // 2-байтовый
    else
      i += 1; // ASCII
    count++;
  }
  return count;
}

// Выводит строку s и дополняет пробелами до нужной визуальной ширины
static void printPadded(const std::string &s, int width)
{
  std::cout << s;
  int pad = width - visualLen(s);
  if (pad > 0)
    std::cout << std::string(pad, ' ');
}

//
// Вспомогательные приватные методы
//

// Пересчёт мест: у кого больше очков то место и выше.
// При равных очках сортируем по алфавиту
void TournamentDB::recalculatePlaces()
{
  // Массив индексов для косвенной сортировки чтобы не двигать сами объекты
  std::vector<int> idx(teams.size());
  for (int i = 0; i < (int)idx.size(); i++)
    idx[i] = i;

  std::sort(idx.begin(), idx.end(), [this](int a, int b)
            {
        if (teams[a].getPoints() != teams[b].getPoints())
            return teams[a].getPoints() > teams[b].getPoints();
        return teams[a].name < teams[b].name; });

  // Присваиваем места по позиции в отсортированном массиве
  for (int i = 0; i < (int)idx.size(); i++)
  {
    teams[idx[i]].place = i + 1;
  }
}

// Сброс мест в -1
void TournamentDB::resetPlaces()
{
  for (auto &t : teams)
  {
    t.place = -1;
  }
}

// Вывод шапки таблицы - и printPadded для корректного выравнивания кириллицы
void TournamentDB::printHeader() const
{
  printPadded("№", 4);
  printPadded("Название команды", 26);
  printPadded("Место", 16);
  printPadded("Игры", 7);
  printPadded("Победы", 8);
  printPadded("Ничьи", 8);
  printPadded("Пораж.", 10);
  printPadded("Очки", 6);
  std::cout << "\n";
  std::cout << std::string(85, '-') << "\n";
}

// Вывод одной строки таблицы
void TournamentDB::printRow(int idx, const Team &t) const
{
  // Место: -1 выводится как "<не определено>"
  std::string placeStr = (t.place == -1) ? "<не определено>" : std::to_string(t.place);

  // Числовые поля — аски, setw работает корректно
  std::cout << std::left << std::setw(4) << (idx + 1);
  printPadded(t.name, 26);
  printPadded(placeStr, 16);
  std::cout << std::left
            << std::setw(7) << t.games
            << std::setw(8) << t.wins
            << std::setw(8) << t.draws
            << std::setw(10) << t.losses
            << std::setw(6) << t.getPoints()
            << "\n";
}

//
// Загрузка и сохранение
//
// Формат файла: каждая строка = name;place;games;wins;draws;losses
bool TournamentDB::loadFromFile(const std::string &filename)
{
  std::ifstream file(filename);
  if (!file.is_open())
  {
    std::cout << "Ошибка: не удалось открыть файл '" << filename << "'\n";
    return false;
  }

  teams.clear();
  std::string line;

  while (std::getline(file, line))
  {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    std::string token;
    Team t;

    // Поле 1: название команды
    if (!std::getline(ss, token, ';'))
      continue;
    t.name = token;

    // Поле 2: место (-1 = не определено)
    if (!std::getline(ss, token, ';'))
      continue;
    try
    {
      t.place = std::stoi(token);
    }
    catch (...)
    {
      t.place = -1;
    }

    // Поле 3: сыгранные игры
    if (!std::getline(ss, token, ';'))
      continue;
    try
    {
      t.games = (unsigned int)std::stoi(token);
    }
    catch (...)
    {
      t.games = 0;
    }

    // Поле 4: победы
    if (!std::getline(ss, token, ';'))
      continue;
    try
    {
      t.wins = (unsigned int)std::stoi(token);
    }
    catch (...)
    {
      t.wins = 0;
    }

    // Поле 5: ничьи
    if (!std::getline(ss, token, ';'))
      continue;
    try
    {
      t.draws = (unsigned int)std::stoi(token);
    }
    catch (...)
    {
      t.draws = 0;
    }

    // Поле 6: поражения
    if (!std::getline(ss, token, ';'))
      continue;
    try
    {
      t.losses = (unsigned int)std::stoi(token);
    }
    catch (...)
    {
      t.losses = 0;
    }

    teams.push_back(t);
  }

  file.close();
  std::cout << "Загружено " << teams.size()
            << " команд из файла '" << filename << "'\n";
  return true;
}

bool TournamentDB::saveToFile(const std::string &filename)
{
  std::ofstream file(filename);
  if (!file.is_open())
  {
    std::cout << "Ошибка: не удалось открыть файл '" << filename << "' для записи\n";
    return false;
  }

  for (const auto &t : teams)
  {
    file << t.name << ";"
         << t.place << ";"
         << t.games << ";"
         << t.wins << ";"
         << t.draws << ";"
         << t.losses << "\n";
  }

  file.close();
  std::cout << "База данных сохранена в файл '" << filename << "' ("
            << teams.size() << " записей)\n";
  return true;
}

//
// Просмотр таблицы
//

void TournamentDB::view() const
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  std::cout << "\n";
  printHeader();

  for (int i = 0; i < (int)teams.size(); i++)
  {
    printRow(i, teams[i]);
  }

  std::cout << std::string(85, '-') << "\n";
  std::cout << "Всего команд: " << teams.size() << "\n\n";
}

//
// Добавление новой команды
//

void TournamentDB::addTeam()
{
  Team t;

  // Очищаем буфер от символа '\n', оставшегося после cin >> choice
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "Введите название команды: ";
  std::getline(std::cin, t.name);

  if (t.name.empty())
  {
    std::cout << "Ошибка: название не может быть пустым.\n";
    return;
  }

  // Проверяем, нет ли уже такой команды в БД
  for (const auto &team : teams)
  {
    if (team.name == t.name)
    {
      std::cout << "Ошибка: команда '" << t.name << "' уже есть в базе.\n";
      return;
    }
  }

  std::cout << "Сыгранные игры: ";
  std::cin >> t.games;
  std::cout << "Победы: ";
  std::cin >> t.wins;
  std::cout << "Ничьи: ";
  std::cin >> t.draws;
  std::cout << "Поражения: ";
  std::cin >> t.losses;

  // Предупреждаем если числа не сходятся
  if (t.wins + t.draws + t.losses != t.games)
  {
    std::cout << "Предупреждение: побед + ничьих + поражений = "
              << (t.wins + t.draws + t.losses)
              << ", но сыгранных игр = " << t.games << "\n";
  }

  teams.push_back(t);
  recalculatePlaces();
  std::cout << "Команда '" << t.name << "' добавлена. Места пересчитаны.\n";
}

//
// Удаление команды
//

void TournamentDB::deleteTeam()
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  view();
  std::cout << "Введите номер команды для удаления (1-" << teams.size() << "): ";
  int num;
  std::cin >> num;

  if (num < 1 || num > (int)teams.size())
  {
    std::cout << "Ошибка: номер " << num << " вне диапазона.\n";
    return;
  }

  std::string removed = teams[num - 1].name;
  teams.erase(teams.begin() + num - 1);
  recalculatePlaces();
  std::cout << "Команда '" << removed << "' удалена. Места пересчитаны.\n";
}

//
// Сортировка по названию
//

void TournamentDB::sortByName()
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  // Сначала считаем места по очкам, потом сортируем список по алфавиту
  // Так место каждой команды известно, а список упорядочен по названи
  recalculatePlaces();

  std::sort(teams.begin(), teams.end(), [](const Team &a, const Team &b)
            { return a.name < b.name; });

  std::cout << "Таблица отсортирована по названию команды. Места пересчитаны.\n";
  view();
}

//
// Поиск по названию команды (ключевое поле *)
//

void TournamentDB::searchByName() const
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  std::string query;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Введите название (или часть названия) команды: ";
  std::getline(std::cin, query);

  if (query.empty())
  {
    std::cout << "Строка поиска пуста.\n";
    return;
  }

  // Переводим запрос в нижний регистр для поиска без учёта регистра
  std::string queryLower = query;
  std::transform(queryLower.begin(), queryLower.end(), queryLower.begin(), ::tolower);

  bool found = false;
  for (int i = 0; i < (int)teams.size(); i++)
  {
    const Team &t = teams[i];

    std::string nameLower = t.name;
    std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);

    if (nameLower.find(queryLower) != std::string::npos)
    {
      if (!found)
      {
        std::cout << "\nНайденные команды:\n";
        printHeader();
        found = true;
      }
      printRow(i, t);
    }
  }

  if (!found)
  {
    std::cout << "Команда с названием '" << query << "' не найдена.\n";
  }
  else
  {
    std::cout << "\n";
  }
}

//
// Выборка по диапазону очков (поле **)
//

void TournamentDB::filterByPoints() const
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  unsigned int minPts, maxPts;
  std::cout << "Введите минимальное количество очков: ";
  std::cin >> minPts;
  std::cout << "Введите максимальное количество очков: ";
  std::cin >> maxPts;

  if (minPts > maxPts)
  {
    std::cout << "Ошибка: минимум не может быть больше максимума.\n";
    return;
  }

  std::cout << "\nКоманды с очками от " << minPts << " до " << maxPts << ":\n";
  printHeader();

  int count = 0;
  for (int i = 0; i < (int)teams.size(); i++)
  {
    const Team &t = teams[i];
    if (t.getPoints() >= minPts && t.getPoints() <= maxPts)
    {
      printRow(i, t);
      count++;
    }
  }

  if (count == 0)
  {
    std::cout << "(нет команд в указанном диапазоне)\n";
  }
  else
  {
    std::cout << std::string(85, '-') << "\n";
    std::cout << "Найдено команд: " << count << "\n";
  }
  std::cout << "\n";
}

//
// Задача - внесение результатов тура
// Формат: количество матчей, затем для каждого матча —
//   V/D (победа/ничья), название команды 1, название команды 2
// При V: команда 1 — победитель, команда 2 — проигравший.
// При D: порядок не важен.
//

void TournamentDB::processTour()
{
  if (teams.empty())
  {
    std::cout << "База данных пуста. Сначала загрузите или добавьте команды.\n";
    return;
  }

  int numMatches;
  std::cout << "Введите количество матчей в туре: ";
  std::cin >> numMatches;

  if (numMatches <= 0)
  {
    std::cout << "Ошибка: количество матчей должно быть больше нуля.\n";
    return;
  }

  // Очищаем буфер перед серией getline
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  int processed = 0; // Счётчик успешно внесённых матчей

  for (int i = 0; i < numMatches; i++)
  {
    std::cout << "\n--- Матч " << (i + 1) << " из " << numMatches << " ---\n";

    // Читаем тип результата
    char result;
    std::cout << "  Результат (V = победа, D = ничья): ";
    std::cin >> result;
    result = (char)toupper(result);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (result != 'V' && result != 'D')
    {
      std::cout << "  Неизвестный результат '" << result << "'. Матч пропущен.\n";
      continue;
    }

    // Читаем названия команд
    std::string team1, team2;
    if (result == 'V')
    {
      std::cout << "  Команда-победитель: ";
    }
    else
    {
      std::cout << "  Первая команда: ";
    }
    std::getline(std::cin, team1);

    if (result == 'V')
    {
      std::cout << "  Проигравшая команда: ";
    }
    else
    {
      std::cout << "  Вторая команда: ";
    }
    std::getline(std::cin, team2);

    // Ищем команды в БД
    int idx1 = -1, idx2 = -1;
    for (int j = 0; j < (int)teams.size(); j++)
    {
      if (teams[j].name == team1)
        idx1 = j;
      if (teams[j].name == team2)
        idx2 = j;
    }

    if (idx1 == -1)
    {
      std::cout << "  Команда '" << team1 << "' не найдена в БД. Матч пропущен.\n";
      continue;
    }
    if (idx2 == -1)
    {
      std::cout << "  Команда '" << team2 << "' не найдена в БД. Матч пропущен.\n";
      continue;
    }
    if (idx1 == idx2)
    {
      std::cout << "  Команда не может играть сама с собой. Матч пропущен.\n";
      continue;
    }

    // Обновляем статистику обеих команд
    teams[idx1].games++;
    teams[idx2].games++;

    if (result == 'V')
    {
      teams[idx1].wins++;
      teams[idx2].losses++;
      std::cout << "  Записано: '" << team1 << "' победила над '" << team2 << "'\n";
    }
    else
    {
      teams[idx1].draws++;
      teams[idx2].draws++;
      std::cout << "  Записано: ничья между '" << team1 << "' и '" << team2 << "'\n";
    }
    processed++;
  }

  if (processed > 0)
  {
    recalculatePlaces();
    std::cout << "\nВнесено матчей: " << processed
              << " из " << numMatches << ". Места пересчитаны.\n";
  }
  else
  {
    std::cout << "\nНи один матч не был внесён.\n";
  }
}

//
// Задача- 2: вывод топ-3 команд
//

void TournamentDB::showTop3() const
{
  if (teams.empty())
  {
    std::cout << "База данных пуста.\n";
    return;
  }

  // Создаём копию вектора и сортируем по убыванию очков
  std::vector<Team> sorted = teams;
  std::sort(sorted.begin(), sorted.end(), [](const Team &a, const Team &b)
            {
        if (a.getPoints() != b.getPoints())
            return a.getPoints() > b.getPoints();
        return a.name < b.name; });

  int top = std::min(3, (int)sorted.size());
  std::cout << "\n=== ТОП-" << top << " КОМАНДЫ ===\n\n";

  // Шапка с учётом кириллицы
  printPadded("Место", 8);
  printPadded("Название", 26);
  printPadded("Игры", 7);
  printPadded("Победы", 8);
  printPadded("Ничьи", 8);
  printPadded("Пораж.", 10);
  printPadded("Очки", 6);
  std::cout << "\n";
  std::cout << std::string(73, '=') << "\n";

  for (int i = 0; i < top; i++)
  {
    const Team &t = sorted[i];
    std::cout << std::left << std::setw(8) << (i + 1);
    printPadded(t.name, 26);
    std::cout << std::left
              << std::setw(7) << t.games
              << std::setw(8) << t.wins
              << std::setw(8) << t.draws
              << std::setw(10) << t.losses
              << std::setw(6) << t.getPoints()
              << "\n";
  }
  std::cout << "\n";
}

#include "team.h"

// Конструктор по умолчанию: место -1 (не определено), всё остальное 0
Team::Team() : place(-1), games(0), wins(0), draws(0), losses(0) {}

// Конструктор с параметрами. Место всегда начинается как -1 (не определено)
Team::Team(const std::string &n, unsigned int g, unsigned int w,
           unsigned int d, unsigned int l)
    : name(n), place(-1), games(g), wins(w), draws(d), losses(l) {}

// Победа = 3 очка, ничья = 1 очко, поражение = 0 очков
unsigned int Team::getPoints() const
{
  return wins * 3 + draws;
}

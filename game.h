#ifndef GAME_H
#define GAME_H
#include "hero.h"

struct Monster {
    int level;
    int max_health;
    int current_health;
    int strength;
};

//Запуск основного игрового цикла прохождения подземелья (новую игру, если loaded_hero == NULL, иначе загруженную)
void run_game_loop(struct Hero* loaded_hero, int start_room);

//Генерация боевых характеристик монстра (здоровья и силы) с учетом текущего уровня героя
void generate_monster(struct Monster* m, int hero_level);

//Проведение пошагового боя между героем и монстром с учетом бросков кубиков и эффектов экипировки
void battle(struct Hero* h, struct Monster* m);

#endif
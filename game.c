#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>



//Функция: generate_monster
//Описание: Генерирует характеристики противника (уровень, здоровье, силу) 
//в зависимости от текущего уровня героя для поддержания баланса сложности игры.
//Параметры: m - указатель на структуру монстра, hero_level - текущий уровень игрока.
//Возвращает: void 

void generate_monster(struct Monster* m, int hero_level) {
    //m->level = hero_level + (rand() % 2);
    m->level = hero_level;
    m->max_health = m->level * 55 + (rand() % 15);
    m->current_health = m->max_health;
    m->strength = m->level * 5 + (rand() % 5);
    
    printf("\nИз темноты появляется свирепый монстр!\n");
    printf("Уровень: %d | Здоровье: %d HP | Сила: %d\n", m->level, m->current_health, m->strength);
}

//Функция: run_game_loop
//Описание: Универсальный игровой цикл прохождения 10 комнат подземелья. Обрабатывает 
//случайные события комнат, автосохранение, интерактивное меню действий и очистку памяти.
//Параметры: loaded_hero - указатель на загруженного героя (или NULL для новой игры), 
//start_room - номер стартовой комнаты.
//Возвращает: void

void run_game_loop(struct Hero* loaded_hero, int start_room) {
    srand((unsigned int)time(NULL)); 

    struct Hero local_hero;
    struct Hero* my_hero;
    int room_counter = start_room;

    if (loaded_hero == NULL) {
        init_hero(&local_hero);
        my_hero = &local_hero; 
    } else {
        my_hero = loaded_hero; 
    }

    while (my_hero->current_health > 0) {
        print_hero_status(my_hero);

        printf("\n====================================== КОМНАТА №%d ======================================\n", room_counter);
        printf("Вы осторожно открываете тяжелую дверь...\n");

        int room_type = rand() % 4; 

        if (room_type == 0 || room_type == 2) {
            struct Monster current_monster;
            generate_monster(&current_monster, my_hero->level);
            battle(my_hero, &current_monster);

            if (my_hero->current_health <= 0) {
                printf("\nКОНЕЦ ИГРЫ: Вы погибли в комнате №%d. Всего зачищено комнат: %d.\n", room_counter, room_counter - 1);
                remove("save.txt");
                break; 
            }
        } 
        else if (room_type == 1) {
            printf("\nВ этой комнате тихо. Посреди нее стоит кованый сундук с сокровищами!\n");
            struct Item found_item;
            generate_loot(&found_item);         
            add_item_to_inventory(my_hero, found_item); 
        } 
        else {
            printf("\nКомната абсолютно пуста... Вы решаете устроить короткий привал (+15 HP)...\n");
            my_hero->current_health += 15;
            if (my_hero->current_health > my_hero->max_health) {
                my_hero->current_health = my_hero->max_health;
            }
        }

        if (room_counter == 10) {
            printf("\n!!!!!!!!!!!!ГЕРОИЧЕСКАЯ ПОБЕДА!!!!!!!!!!!!\n");
            printf("Вы успешно прошли все %d комнат опасного подземелья и выбрались на свободу!\n", room_counter);
            remove("save.txt");
            break; 
        }

        room_counter++;
        save_game(my_hero, room_counter);

        int exit_flag = 0;
        while (1) {
            printf("\nЧто делать дальше?\n");
            printf("1. Идти в следующую комнату\n");
            printf("2. Сохранить прогресс и выйти в главное меню\n");
            printf("3. Открыть рюкзак и выбросить ненужную вещь\n");
            printf("Ваш выбор: ");

            char room_buf[10];
            if (fgets(room_buf, sizeof(room_buf), stdin) != NULL) {
                if (room_buf[0] == '1' && room_buf[1] == '\n') {
                    break; 
                }
                if (room_buf[0] == '2' && room_buf[1] == '\n') {
                    printf("\nПрогресс успешно сохранен. Возврат в главное меню...\n");
                    exit_flag = 1; 
                    break;
                }
                if (room_buf[0] == '3' && room_buf[1] == '\n') {
                    print_hero_status(my_hero);
                    remove_item_from_inventory(my_hero);
                    save_game(my_hero, room_counter);
                    continue;
                }
            }
            printf("Ошибка. Введите строго цифру 1, 2 или 3!\n");
        }

        if (exit_flag == 1) {
            break; 
        }
    }

    free_inventory(my_hero);
}

//Функция: battle
//Описание: Проводит пошаговый поединок между героем и монстром. Учитывает броски 
//шестигранника, бонусы экипировки, эффект Шлема Удачи и начисление наград.
//Параметры: h - указатель на структуру героя, m - указатель на структуру монстра.
//Возвращает: void

void battle(struct Hero* h, struct Monster* m) {
    printf("\n~~~~~~~~~~~~ БИТВА НАЧАЛАСЬ! ~~~~~~~~~~~~\n");
    int round = 1;

    int set_bonus = 0;
    if (check_steel_set(h)) {
        set_bonus = 5;
        printf("На вас надет Стальной Комплект! Сила атаки увеличена на +5!\n");
    }

    while (h->current_health > 0 && m->current_health > 0) {
        printf("\n-------------------- Раунд %d --------------------\n", round++);

        int hero_dice = (rand() % 6) + 1;
        if (hero_dice == 1 && has_lucky_helmet(h)) {
            printf("Выпала 1! Шлем удачи позволяет перебросить кубик!\n");
            hero_dice = (rand() % 6) + 1;
        }

        int hero_damage = (h->strength + set_bonus) + (hero_dice * 3); 
        m->current_health -= hero_damage;
        
        printf(" Вы выбросили кубик: %d. Нанесено урона монстру: %d. (У врага осталось: %d HP)\n", 
               hero_dice, hero_damage, m->current_health > 0 ? m->current_health : 0);

        if (m->current_health <= 0) {
            printf("\nВы победили ужасного монстра!\n");
            int earned_exp = m->level * 40;
            h->exp += earned_exp;
            printf("Получено: +%d опыта. Текущий опыт: (%d/%d)\n", earned_exp, h->exp, h->exp_to_next_level);
            
            check_level_up(h);

            if (rand() % 3 == 0) {
                printf("Вы обыскали монстра, но в его логове не оказалось ничего ценного.\n");
            } else {
                printf("Среди останков монстра вы нашли спрятанную вещь!\n");
                struct Item found_item;
                generate_loot(&found_item);
                add_item_to_inventory(h, found_item);
            }
            break;
        }


        int monster_dice = (rand() % 6) + 1;
        int monster_damage = m->strength + (monster_dice * 2);
        h->current_health -= monster_damage;
        
        printf(" Монстр атакует! На кубике: %d. Вы получили урон: %d. (У вас осталось: %d HP)\n", 
               monster_dice, monster_damage, h->current_health > 0 ? h->current_health : 0);

        if (h->current_health <= 0) {
            break;
        }


        printf("Нажмите Enter, чтобы продолжить раунд...");
        char buf[10];
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            if (strchr(buf, '\n') == NULL) {
                char temp[128];
                fgets(temp, sizeof(temp), stdin); 
            }
        }
    }
    printf("======================================================\n");
}
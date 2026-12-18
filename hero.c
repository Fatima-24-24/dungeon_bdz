#include "hero.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

//Функция: init_hero
///Описание: Инициализирует стартовые характеристики нового персонажа 1-го уровня и зануляет список инвентаря.
//Параметры: h - указатель на структуру героя.
//Возвращает: void

void init_hero(struct Hero* h) {
    h->level = 1;
    h->max_health = 100;
    h->current_health = 100;
    h->strength = 10;
    h->capacity = 20;
    h->current_weight = 0; // Рюкзак изначально пуст
    h->exp = 0;
    h->exp_to_next_level = 100;
    h->inventory = NULL;   // Рюкзак изначально пуст

    printf("Создан герой 1-го уровня! (Здоровье: %d, Сила: %d, Грузоподъемность: %d)\n", h->current_health, h->strength, h->capacity);
}

//Функция: generate_loot
//Описание: Случайным образом генерирует один из 7 игровых предметов и записывает его свойства в структуру.
//Параметры: item - указатель на структуру предмета для заполнения.
//Возвращает: void

void generate_loot(struct Item* item) {
    int item_index = rand() % 7;

    if (item_index == 0) {
        strcpy(item->name, "Шлем Удачи");
        item->cur_hp_bonus = 10; item->hp_bonus = 0; item->str_bonus = 0; item->cap_bonus = 0; item->weight = 5;
        printf("Вы нашли легендарный %s! (Эффект: Переброс единицы в бою)\n", item->name);
    } 
    else if (item_index == 1) {
        strcpy(item->name, "Большой Рюкзак");
        item->cur_hp_bonus = 0; item->hp_bonus = 0; item->str_bonus = 0; item->cap_bonus = 10; item->weight = 2;
        printf("Вы нашли %s! (+10 к вместимости рюкзака)\n", item->name);
    }
    else if (item_index == 2) {
        strcpy(item->name, "Волшебная палочка");
        item->cur_hp_bonus = -15; item->hp_bonus = 0; item->str_bonus = 4; item->cap_bonus = 0; item->weight = 3;
        printf("Вы нашли %s! (+4 к Силе ценой -15 Здоровья)\n", item->name);
    }
    else if (item_index == 3) {
        strcpy(item->name, "Стальной Меч");
        item->cur_hp_bonus = 0; item->hp_bonus = 0; item->str_bonus = 6; item->cap_bonus = 0; item->weight = 8;
        printf("Вы нашли %s! (Тяжелое оружие: +6 к Силе, Вес: 8 кг)\n", item->name);
    }
    else if (item_index == 4) {
        strcpy(item->name, "Стальной Шлем");
        item->cur_hp_bonus = 0; item->hp_bonus = 20; item->str_bonus = 0; item->cap_bonus = 0; item->weight = 5;
        printf("Вы нашли %s! (Часть сета: +20 к макс. HP, Вес: 5 кг)\n", item->name);
    }
    else if (item_index == 5) {
        strcpy(item->name, "Ростовой Щит");
        item->cur_hp_bonus = 20; item->hp_bonus = 30; item->str_bonus = -1; item->cap_bonus = 0; item->weight = 10;
        printf("Вы нашли %s! (+30 к макс. HP, но -1 к Силе из-за веса)\n", item->name);
    }
    else {
        strcpy(item->name, "Эликсир Жизни");
        item->cur_hp_bonus = 40; item->hp_bonus = 0; item->str_bonus = 0; item->cap_bonus = 0; item->weight = 1;
        printf("Вы нашли %s! (Мощное исцеление: +40 к текущему HP, Вес: 1 кг)\n", item->name);
    }
}

//Функция: add_item_to_inventory
//Описание: Добавляет предмет в начало односвязного списка инвентаря в куче, применяет его бонусы 
//к статам героя и при перегрузе предлагает игроку выбросить лишние вещи чтоб забрать новый пердмет.
//Параметры: h - указатель на героя, new_item - копия структуры добавляемого предмета.
//Возвращает: 1 при успешном добавлении, 0 при отказе игрока или ошибке выделения памяти.

int add_item_to_inventory(struct Hero* h, struct Item new_item) {
    while (h->current_weight + new_item.weight > h->capacity) {
        int free_space = h->capacity - h->current_weight;
        printf("\nПредмет '%s' (%d кг) не помещается! (Свободно: %d кг)\n", 
               new_item.name, new_item.weight, free_space);

        if (h->inventory == NULL) return 0;

        int choice = 0;
        while (1) {
            printf("Освободить место в рюкзаке? (1 - Открыть рюкзак и выбросить что-то / 2 - Не забирать находку): ");
            char buf[10];
            if (fgets(buf, sizeof(buf), stdin) != NULL) {
                if (strchr(buf, '\n') == NULL) {
                    char temp[128];
                    while (fgets(temp, sizeof(temp), stdin) != NULL && strchr(temp, '\n') == NULL);
                    printf("Ошибка! Введите 1 или 2.\n");
                    continue;
                }
                if (buf[0] == '1' && buf[1] == '\n') { choice = 1; break; }
                if (buf[0] == '2' && buf[1] == '\n') { choice = 2; break; }
            }
            printf("Ошибка! Введите строго цифру 1 или 2.\n");
        }

        if (choice == 2) {
            printf("Вы решили оставить '%s' и пойти дальше.\n", new_item.name);
            return 0;
        }

        print_hero_status(h);
        remove_item_from_inventory(h);
    }

    if (strcmp(new_item.name, "Большой Рюкзак") == 0 && h->capacity >= 50) {
        printf("Ваш рюкзак уже максимально расширен (Лимит: 50 кг)! Бонус вместимости не применится.\n");
        new_item.cap_bonus = 0; 
    }

    struct InventoryNode* new_node = (struct InventoryNode*)malloc(sizeof(struct InventoryNode));
    if (new_node == NULL) {
        printf("!Критическая Ошибка! Не удалось выделить память под предмет!\n");
        return 0; 
    }

    new_node->data = new_item;
    new_node->next = h->inventory;
    h->inventory = new_node;

    h->current_weight += new_item.weight;
    h->max_health += new_item.hp_bonus;
    h->strength += new_item.str_bonus;
    h->capacity += new_item.cap_bonus;

    h->current_health += new_item.cur_hp_bonus;
    if (h->current_health > h->max_health) h->current_health = h->max_health;
    if (h->current_health <= 0) h->current_health = 1; 

    printf("Предмет '%s' успешно положен в инвентарь!\n", new_item.name);
    return 1;
}

//Функция: check_steel_set
//Описание: Проверяет наличие в инвентаре одновременно "Стального Меча" и "Стального Шлема".
///Параметры: h - указатель на структуру героя.
//Возвращает: если комплект собран полностью - 1, иначе - 0.

int check_steel_set(struct Hero* h) {
    int has_sword = 0;
    int has_helmet = 0;
    struct InventoryNode* current = h->inventory;

    while (current != NULL) {
        if (strcmp(current->data.name, "Стальной Меч") == 0) has_sword = 1;
        if (strcmp(current->data.name, "Стальной Шлем") == 0) has_helmet = 1;
        current = current->next;
    }

    return (has_sword && has_helmet);
}

//Функция: remove_item_from_inventory
//Описание: Интерактивно запрашивает номер предмета, удаляет соответствующий узел из связного списка, 
//снимает его бонусы со статов героя и освобождает память узла.
//Параметры: h - указатель на структуру героя.
//Возвращает: void

void remove_item_from_inventory(struct Hero* h) {
    if (h->inventory == NULL) {
        printf("Ваш рюкзак пуст, выбрасывать нечего!\n");
        return;
    }

    while (1) {
        printf("\nВведите номер предмета для удаления (или 0 для отмены): ");
        
        char buf[10];
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            if (strchr(buf, '\n') == NULL) {
                char temp[128];
                while (fgets(temp, sizeof(temp), stdin) != NULL && strchr(temp, '\n') == NULL);
                printf("Ошибка! Слишком длинный ввод. Введите строго число!\n");
                continue;
            }

            char* endptr;
            long val = strtol(buf, &endptr, 10);

            if (endptr == buf || (*endptr != '\n' && *endptr != '\0')) {
                printf("Ошибка! Введите строго число!\n");
                continue;
            }

            int target_index = (int)val;
            if (target_index <= 0) {
                printf("Отмена удаления.\n");
                return;
            }

            struct InventoryNode* current = h->inventory;
            struct InventoryNode* prev = NULL;
            int current_index = 1;

            while (current != NULL && current_index != target_index) {
                prev = current;
                current = current->next;
                current_index++;
            }

            if (current != NULL) {
                printf("Вы выбросили из рюкзака: %s\n", current->data.name);

                h->current_weight -= current->data.weight;
                h->max_health -= current->data.hp_bonus;
                h->strength -= current->data.str_bonus;
                h->capacity -= current->data.cap_bonus;
                
                if (h->current_health > h->max_health) h->current_health = h->max_health;
                if (h->current_health <= 0) h->current_health = 1; // Защита на случай, если сняли предмет на макс. HP при 1 текущей жизни

                if (prev == NULL) {
                    h->inventory = current->next;
                } else {
                    prev->next = current->next;
                }

                free(current);
                break;
            } else {
                printf("Предмета с таким номером нет в рюкзаке! Попробуйте еще раз.\n");
            }
        }
    }
}

//Функция: has_lucky_helmet
//Описание: Проверяет наличие в инвентаре "Шлема Удачи" для активации переброса единицы в бою.
//Параметры: h - указатель на структуру героя.
//Возвращает: 1 при наличии шлема, иначе 0.

int has_lucky_helmet(struct Hero* h) {
    struct InventoryNode* current = h->inventory;

    while (current != NULL) {
        if (strcmp(current->data.name, "Шлем Удачи") == 0) {
            return 1; 
        }
        current = current->next;
    }
    return 0;
}

//Функция: free_inventory
//Описание: Полностью очищает динамическую память (кучу), занятую узлами списка инвентаря, предотвращая утечки памяти.
//Параметры: h - указатель на структуру героя.
//Возвращает: void

void free_inventory(struct Hero* h) {
    struct InventoryNode* current = h->inventory;
    while (current != NULL) {
        struct InventoryNode* temp = current;
        current = current->next;
        free(temp);
    }
    h->inventory = NULL;
    h->current_weight = 0;
    //printf("Динамическая память инвентаря успешно очищена.\n");
}

//Функция: check_level_up
//Описание: Проверяет достижение порога опыта, повышает уровень героя, проводит интерактивное 
//распределение 3 очков характеристик и восстанавливает здоровье на максимум.
//Параметры: h - указатель на структуру героя.
//Возвращает: void

void check_level_up(struct Hero* h) {
    while (h->exp >= h->exp_to_next_level) {
        h->level++;
        h->exp -= h->exp_to_next_level;
        h->exp_to_next_level = h->level * 100;
        
        printf("\nПОЗДРАВЛЯЕМ! ВЫ ДОСТИГЛИ %d УРОВНЯ!\n", h->level);
        
        int stat_points = 3;
        while (stat_points > 0) {
            printf("У вас есть %d очков для распределения.\n", stat_points);
            printf("1. Увеличить Макс. Здоровье (+20 HP)\n");
            printf("2. Увеличить Силу (+3 к Силе)\n");
            printf("Ваш выбор: ");
            
            char buf[10];
            if (fgets(buf, sizeof(buf), stdin) != NULL) {
                if (buf[0] == '1' && buf[1] == '\n') {
                    h->max_health += 20;
                    stat_points--;
                    printf("Максимальное здоровье: %d HP!\n\n", h->max_health);
                } 
                else if (buf[0] == '2' && buf[1] == '\n') {
                    h->strength += 3;
                    stat_points--;
                    printf("Сила удара: %d!\n\n", h->strength);
                } 
                else {
                    printf("Введите строго цифру 1 или 2!\n\n");
                }
            }
        }
        h->current_health = h->max_health; // Полностью лечим при левлапе
    }
}

//Функция: print_hero_status
//Описание: Выводит в консоль форматированную таблицу текущих характеристик героя и список всех предметов в рюкзаке.
//Параметры: h - указатель на структуру героя.
//Возвращает: void

void print_hero_status(struct Hero* h) {
    printf("\n==================== СТАТУС ГЕРОЯ ====================\n");
    printf(" Уровень: %-4d | Опыт: %d/%d XP\n", h->level, h->exp, h->exp_to_next_level);
    printf(" Здоровье: %d/%d HP\n", h->current_health, h->max_health);
    printf(" Сила удара: %-3d | Сумка: %d/%d кг\n", h->strength, h->current_weight, h->capacity);
    printf("------------------------------------------------------\n");
    printf(" СОДЕРЖИМОЕ РЮКЗАКА:\n");
    
    struct InventoryNode* current = h->inventory;
    if (current == NULL) {
        printf("   [ Пусто ]\n");
    } else {
        int counter = 1;
        while (current != NULL) {
            printf("  %d. %-19s (Вес: %2d кг | Сила: %+d | Макс.HP: %+d | Сумка: %+d | Эффект HP: %+d)\n", 
                    counter++, 
                    current->data.name, 
                    current->data.weight, 
                    current->data.str_bonus, 
                    current->data.hp_bonus,
                    current->data.cap_bonus,
                    current->data.cur_hp_bonus);
            current = current->next;
        }

    }
    printf("======================================================\n");
}

//Функция: save_game
//Описание: Сохраняет номер текущей комнаты, характеристики героя, количество вещей в инвентаре и параметры 
//каждого предмета из связного списка в текстовый файл save.txt.
//Параметры: h - указатель на героя, room_counter - номер текущей комнаты.
//Возвращает: void

void save_game(struct Hero* h, int room_counter) {
    FILE* file = fopen("save.txt", "w");
    if (file == NULL) {
        printf("Не удалось открыть или создать файл save.txt!\n");
        return;
    }

    fprintf(file, "%d %d %d %d %d %d %d %d %d\n", 
            room_counter, h->level, h->max_health, h->current_health, h->strength, 
            h->capacity, h->current_weight, h->exp, h->exp_to_next_level);

    int item_count = 0;
    struct InventoryNode* current = h->inventory;
    while (current != NULL) { item_count++; current = current->next; }
    fprintf(file, "%d\n", item_count);
    current = h->inventory;
    while (current != NULL) {
        fprintf(file, "%d %d %d %d %d %s\n",
            current->data.hp_bonus, current->data.cur_hp_bonus, 
            current->data.str_bonus, current->data.cap_bonus, 
            current->data.weight, current->data.name);
        current = current->next;
    }
    fclose(file);
    printf("Игра успешно сохранена в файл save.txt!\n");
}

//Функция: load_game
//Описание: Считывает данные из файла save.txt, восстанавливает статы героя и воссоздает 
//динамический список инвентаря в оперативной памяти.
//Параметры: h - указатель на героя, room_counter - указатель на переменную номера комнаты.
//Возвращает: 1 при успешной загрузке, 0 при отсутствии или повреждении файла.

int load_game(struct Hero* h, int* room_counter) {
    FILE* file = fopen("save.txt", "r");
    if (file == NULL) {
        printf("\nФайл сохранения 'save.txt' не найден!\n");
        return 0; 
    }

    init_hero(h); 
    free_inventory(h);

    if (fscanf(file, "%d %d %d %d %d %d %d %d %d", 
               room_counter, &h->level, &h->max_health, &h->current_health, &h->strength, 
               &h->capacity, &h->current_weight, &h->exp, &h->exp_to_next_level) != 9) {
        printf("Не удалось прочитать данные героя!\n");
        fclose(file);
        return 0;
    }

    int item_count = 0;
    if (fscanf(file, "%d", &item_count) != 1) {
        printf(" Не удалось прочитать количество предметов!\n");
        fclose(file);
        return 0;
    }

    h->current_weight = 0;

    for (int i = 0; i < item_count; i++) {
        struct Item loaded_item;
        
        if (fscanf(file, "%d %d %d %d %d", 
                   &loaded_item.hp_bonus, &loaded_item.cur_hp_bonus, 
                   &loaded_item.str_bonus, &loaded_item.cap_bonus, 
                   &loaded_item.weight) != 5) {
            printf("Повреждены параметры предмета №%d!\n", i + 1);
            fclose(file);
            return 0;
        }

        if (fscanf(file, " %[^\n]", loaded_item.name) != 1) {
            printf("Не удалось прочитать имя предмета №%d!\n", i + 1);
            fclose(file);
            return 0;
        }

        h->max_health -= loaded_item.hp_bonus;
        h->strength -= loaded_item.str_bonus;
        h->capacity -= loaded_item.cap_bonus;
        h->current_health -= loaded_item.cur_hp_bonus;

        add_item_to_inventory(h, loaded_item);
    }

    fclose(file);
    return 1;
}
#ifndef HERO_H
#define HERO_H

struct Hero {
    int level;
    int max_health;
    int current_health;
    int strength;
    int capacity; // Максимальная грузоподъемность
    int current_weight; // Текущий вес всех вещей в инвентаре
    int exp;  //сколько опыта
    int exp_to_next_level; //сколько опыта до нового уровня
    struct InventoryNode* inventory; // Ссылка на начало динамического списка
};

struct Item {
    char name[50];
    int hp_bonus;
    int cur_hp_bonus;
    int str_bonus;
    int cap_bonus;
    int weight;
};

struct InventoryNode{
    struct Item data;
    struct InventoryNode* next;
};

//Генерация случайного предмета из списка возможных сокровищ
void generate_loot(struct Item* item);

//Проверка накопленного опыта, повышение уровня и распределение очков характеристик
void check_level_up(struct Hero* h);

//Инициализация стартовых характеристик нового персонажа 1-го уровня
void init_hero(struct Hero* h);

//Добавление предмета в динамический список инвентаря с проверкой веса и лимитов
int add_item_to_inventory(struct Hero* h, struct Item new_item);

//Полное освобождение динамической памяти (кучи), занятой списком инвентаря
void free_inventory(struct Hero* h);

//Проверка наличия "Шлема Удачи" в инвентаре (возвращает 1 или 0)
int has_lucky_helmet(struct Hero* h);

//Сохранение состояния героя, номера комнаты и списка предметов в текстовый файл
void save_game(struct Hero* h, int room_counter);

//Загрузка состояния героя и восстановление динамического списка предметов из файла
int load_game(struct Hero* h, int* room_counter);

//Вывод в консоль форматированной таблицы характеристик героя и содержимого рюкзака
void print_hero_status(struct Hero* h);

//Проверка наличия полного комплекта "Стальной Меч" + "Стальной Шлем" для активации бонуса от "Стального сета"
int check_steel_set(struct Hero* h);

//Удаление выбранного пользователем предмета из связного списка инвентаря
void remove_item_from_inventory(struct Hero* h);

#endif

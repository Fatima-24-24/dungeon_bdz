#include <stdio.h>
#include <locale.h>
#include "game.h"

//Функция: main
//Описание: Вход в программу. Отвечает за настройку кодировки консоли, 
//отображение главного меню игры, валидацию пользовательского ввода и запуск 
//игрового цикла новой или загруженной игры.
//Параметры: -
//Возвращает: 0 при штатном завершении работы программы

int main() {
    setlocale(LC_ALL, ".UTF-8");
    char choice = '0';
    char menu_buf[10];    
    char repeat_buf[10];  

    do {
        while (1) {
            printf("~~~~~ДОБРО ПОЖАЛОВАТЬ В ПОДЗЕМЕЛЬЕ~~~~~\n");
            printf("Выберите действие: \n");
            printf("1. Начать новую игру\n");
            printf("2. Загрузить сохраненную игру\n");
            printf("3. Выйти\n");
            printf("Выбранное действие: ");
            
            if (fgets(menu_buf, sizeof(menu_buf), stdin) != NULL) {
                if ((menu_buf[0] == '1' || menu_buf[0] == '2' || menu_buf[0] == '3') && menu_buf[1] == '\n') {
                    choice = menu_buf[0];
                    break; 
                }
            }
            printf("\nНеверный ввод. Введите строго цифру 1, 2 или 3!\n\n");
        }

        if (choice == '3') {
            break;
        }

        if (choice == '1') {
            printf("\n--- Новая игра начинается! ---\n");
            run_game_loop(NULL, 1); 
            printf("\n--- Игра окончена! ---\n");
        } 
        else if (choice == '2') {
            printf("\n--- Попытка загрузки игры... ---\n");
            struct Hero saved_hero;
            int loaded_room = 1;
            
            if (load_game(&saved_hero, &loaded_room)) { 
                printf("\n--- Загруженная игра начинается! ---\n");
                run_game_loop(&saved_hero, loaded_room); 
                printf("\n--- Игра окончена! ---\n");
            }else {
                printf("Не удалось загрузить игру. Файл не найден или поврежден.\n");
                choice = 'Y'; 
                printf("Возврат в главное меню...\n\n");
                continue; 
            }
        }
        if (choice != 'Y') {
            while (1) {
                printf("\nХотите вернуться в главное меню? (y/n): ");
                if (fgets(repeat_buf, sizeof(repeat_buf), stdin) != NULL) {
                    if ((repeat_buf[0] == 'y' || repeat_buf[0] == 'Y' || 
                        repeat_buf[0] == 'n' || repeat_buf[0] == 'N') && repeat_buf[1] == '\n') {
                        choice = repeat_buf[0];
                        break;
                    }
                }
                printf("\nОшибка. Введите строго одну букву 'y' или 'n'!");
            }
        }
    } while (choice == 'y' || choice == 'Y');

    printf("Спасибо за игру! До свидания.\n");
    return 0;
}
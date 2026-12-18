#include "player.h"
#include "map.h"
#include "utils.h"
#include "interactions.h"
#include "render.h"
#include "inventory.h"
#include "achievements.h"

#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include <stdio.h>
#include <time.h>


int try_load_from_arg(GameState *game, int argc, char *argv[])
{
    if (argc < 2) return 0;

    printf("Загружаем профиль из файла: %s\n", argv[1]);

    if (!file_exists(argv[1])) {
        printf("Ошибка: файл '%s' не найден.\n", argv[1]);
        return 0;
    }

    if (Nikra == NULL) {
        Nikra = malloc(sizeof(Player));
        if (!Nikra) return 0;
        memset(Nikra, 0, sizeof(Player));
    }

    if (!load_game(Nikra, game, argv[1])) {
        printf("Ошибка: не удалось загрузить профиль из '%s'.\n", argv[1]);
        free(Nikra);
        Nikra = NULL;
        return 0;
    }

    printf("Профиль '%s' успешно загружен.\n", Nikra->player_name);
    return 1;
}


int main(int argc, char *argv[]) {
    int gameState = 0;
    int activeCall;
    srand(time(NULL));

    //Чтобы не съедало кириллицу powershell'ом
    SetConsoleCP(65001);      // Ввод в UTF-8
    SetConsoleOutputCP(65001); // Вывод в UTF-8

    item_catalog_reader();

    int loaded = try_load_from_arg(&game, argc, argv);
    
    if (!loaded) {
        character_creation();
        if (!Nikra) {
            fprintf(stderr, "Ошибка: не удалось выделить память\n");
            return 1;
        }  
        if (Nikra->player_name[0] == '\0') {
            strncpy(Nikra->player_name, "Безымянный", MAX_USER_NAME_LEN - 1);
        }
    }

    time_t session_start = time(NULL);

    while (gameState == 0) {
        check_achievements(Nikra);

        //Меню действий
        printf("\n \n====== Меню =====\n"
               "[0] Выход\n"
               "[1] Инвентарь\n"
               "[2] Время\n"
               "[3] Персонаж\n"
               "[4] Отправиться в приключение\n"
               "[5] Карточка игрока\n"
               "\n \n"
        );

        activeCall = failsafe_sys_numbers("Выбери действие: ");
        
        switch(activeCall) {
            case 0:
                gameState = 1;
                free(Nikra);
                break;
            case 1:
                render_inventory_menu();
                break;
            case 2:
                render_time_menu();
                break;
            case 3:
                render_character_menu(Nikra, &session_start);
                break;
            case 4:
                begin_journey(&Level_tower, Nikra, &game);
                break;
            case 5:
                character_showcase();
                break;
            case 6: 
                render_statistics(Nikra, &session_start);
                break;
            case 7:
                render_save_menu(Nikra, &game, &session_start);
                break;
            default:
                break;
        }
    }
    return 0;
}
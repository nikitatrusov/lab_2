#include "render.h"


#include "utils.h"
#include "player.h"
#include "map.h"
#include "utils.h"
#include "achievements.h"

#include <stdio.h>


//Рендер интерфейса игрока
void render_hud(GameState *game, Player *Nikra, Level *Level_tower) {
    printf("\nHP: %i/%2i | Выносливость: %d/%2d | Золото: %3i | Этаж: %4i | Время: %02i:00\n", 
            Nikra->cur_health, Nikra->max_health,
            Nikra->cur_stamina, Nikra->max_stamina,
            Nikra->gold,
            Level_tower->floor_number,
            game->current_hour
        );
    if (Nikra->last_event[0] != '\0') {
        printf("Последнее событие: %s\n", Nikra->last_event);
    } else {
        printf("Последнее событие: ---\n");
    }
}


//Рендер карты в приключении
void render_map(Level *Level_tower, Player *Nikra) {
    for (int y = 0; y < Level_tower->height; y++) {
        for (int x = 0; x < Level_tower->width; x++) {
            
            char symbol_to_draw = Level_tower->mapLocation[y][x];

        
            if (x == Nikra->playerX && y == Nikra->playerY) {
                symbol_to_draw = '@';
            } 
            else {
                for (int i = 0; i < Level_tower->entity_count; i++) {
                    Entity *e = &Level_tower->entities[i];
                    
                    
                    if (e->is_alive && e->entityX == x && e->entityY == y) {
                        symbol_to_draw = e->symbol;
                        break;
                    }
                }
            }
            putchar(symbol_to_draw);
        }
        putchar('\n');
    }
}


void render_adventure(GameState *game, Level *Level_tower, Player *Nikra) {
    render_hud(game, Nikra, Level_tower);
    render_map(Level_tower, Nikra);
    printf("wasd (q — выход): ");
}


//Рендер подменю времени
void render_time_menu() {

    int subCall, exit = 0;

    while (exit == 0) {
        printf("\n \n====== Меню =====\n"
            "[0] Выход\n"
            "[1] Посмотреть часы\n"
            "[2] Промотать время(поработать)\n"
            "[3] Лечь спать до утра\n"
                "\n \n"
            );

        subCall = ask_state_menu("Выбери действие: ");

        switch(subCall) {
            case 0:
                exit = 1;
                break;
            case 1:
                time_showcase(game);
                break;
            case 2:
                time_advance(&game);
                break;
            case 3:
                time_sleep(&game, Nikra);
                break;
            default:
                break;
            }
    }
}


//Рендер подменю инвентаря
void render_inventory_menu() {

    int subCall, exit = 0;

    while (exit == 0) {
        printf("\n \n====== Меню =====\n"
            "[0] Выход\n"
            "[1] Посмотреть инвентарь\n"
            "[2] Положить предмет в слот\n"
            "[3] Выбросить предмет\n"
            "[4] Найти предмет в инвентаре\n"
            "[5] Показать индексы предметов\n"
            "[6] Показать любимый ресурс\n"
                "\n \n"
            );
        
        subCall = ask_state_menu("Выбери действие: ");

        switch(subCall) {
            case 0:
                exit = 1;
                break;
            case 1:
                inventory_showcase(game);
                break;
            case 2:
                inventory_item_add(&game);
                break;
            case 3: 
                inventory_slot_clean(&game);
                break;
            case 4:
                inventory_item_search_via_name(game);
                break;
            case 5:
                items_index_showcase();
                break;
            case 6: 
                inventory_favorite_item_showcase(game);
                break;
            default:
                break;
            }
    }
}


void render_character_menu(Player *Nikra, time_t *session_start) {
    int subCall, exit = 0;

    while (exit == 0) {

    printf("\n \n====== Меню Персонажа =====\n"
           "[0] Назад\n"
           "[1] Карточка персонажа (Статы)\n"
           "[2] Статистика приключений\n"
           "[3] Создать / Пересоздать персонажа\n"
           "\n \n"
    );
    
    subCall = ask_state_menu("Выбери действие: ");

        switch(subCall) {
            case 0:
                exit = 1;
                break;
            case 1:
                character_showcase();
                break;
            case 2:
                render_statistics(Nikra, session_start);
                break;
            case 3: 
                character_creation();
                break;
            default:
                break;
            }
    }
}


void render_statistics(Player *Nikra, time_t *session_start) {
    int current_time = Nikra->stats.time_ingame;

    if (session_start != NULL) {
        current_time += (int)(time(NULL) - *session_start);
    }
    printf("\n========================================\n");
    printf("         СТАТИСТИКА ПРИКЛЮЧЕНИЙ         \n");
    printf("========================================\n");
    printf(" Добыто ресурсов:       %4d шт.\n", Nikra->stats.total_resources_gathered);
    printf(" Собрано усилений:      %4d шт.\n", Nikra->stats.total_boosts_gathered);
    printf(" Побеждено монстров:    %4d шт.\n", Nikra->stats.total_monsters_killed);
    printf(" Пройдено шагов:        %4d шаг.\n", Nikra->stats.total_steps_done);
    printf("----------------------------------------\n");
    printf(" Макс. достигнутый этаж:  %2d\n", Nikra->stats.max_floor_achieved);
    printf(" Макс. нанесенный урон:   %4d\n", Nikra->stats.max_damage_done);
    printf(" Макс. полученный урон:   %4d\n", Nikra->stats.max_damage_got);
    printf(" Мин. время на этаж:      %02d мин. %02d сек.\n",
       Nikra->stats.min_time_perfloor / 60,
       Nikra->stats.min_time_perfloor % 60);

    printf(" Всего времени в игре:    %02d ч. %02d мин. %02d сек.\n",
       current_time / 3600,
       (current_time % 3600) / 60,
       current_time % 60);
    render_achievements(Nikra);
    printf("========================================\n\n");
}


void render_statistics_old(Player *Nikra) {
    render_statistics(Nikra, NULL);
}


void render_save_menu(Player *Nikra, GameState *game, time_t *session_start) 
{
    int exit = 0;

    while (!exit) {
        printf("\n \n====== Сохранение и загрузка =====\n"
               "[0] Назад\n"
               "[1] Сохранить персонажа\n"
               "[2] Загрузить персонажа\n"
               "\n \n");

        int choice = ask_state_menu("Выбери действие: ");

        switch (choice) {
        case 0:
            exit = 1;
            break;
        case 1:
            render_save_slots_menu(Nikra, game, session_start);
            break;
        case 2:
            render_load_slots_menu(Nikra, game, session_start);
            break;
        default:
            printf("Неверный выбор.\n");
            break;
        }
    }
}


void render_save_slots_menu(Player *Nikra, GameState *game, time_t *session_start)
{
    int exit = 0;
    char path[64];

    while (!exit) {
        printf("\n \n====== Сохранение: выбор ячейки =====\n");
        printf("[0] Назад\n");
        for (int s = 1; s <= SAVE_SLOTS_COUNT; s++) {
            SaveSlotInfo info;
            if (save_slot_info(s, &info)) {
                printf("[%d] Ячейка %d — %s (день %d, час %d, золото %d)\n",
                       s, s, info.name, info.day, info.hour, info.gold);
            } else {
                printf("[%d] Ячейка %d — ПУСТО\n", s, s);
            }
        }
        printf("\n \n");

        int choice = ask_state_menu("Выбери ячейку для сохранения: ");

        if (choice == 0) {
            exit = 1;
            continue;
        }
        if (choice < 1 || choice > SAVE_SLOTS_COUNT) {
            printf("Неверный выбор.\n");
            continue;
        }

        if (!confirm_overwrite(choice)) {
            printf("Сохранение отменено.\n");
            continue;
        }

        slot_path(choice, path, sizeof(path));

        time_t now = time(NULL);
        int elapsed = (int)(now - *session_start);

        Nikra->stats.time_ingame += elapsed;

        if (save_game(Nikra, game, path)) {
            *session_start = now;
            printf("Персонаж '%s' сохранён в %s\n", Nikra->player_name, path);
        } else {
            Nikra->stats.time_ingame -= elapsed;
            printf("Ошибка: не удалось сохранить в %s\n", path);
        }
    }
}


void render_load_slots_menu(Player *Nikra, GameState *game, time_t *session_start)
{
    int exit = 0;
    char path[64];

    while (!exit) {
        printf("\n \n====== Загрузка: выбор ячейки =====\n");
        printf("[0] Назад\n");
        for (int s = 1; s <= SAVE_SLOTS_COUNT; s++) {
            SaveSlotInfo info;
            if (save_slot_info(s, &info)) {
                printf("[%d] Ячейка %d — %s (день %d, час %d, золото %d)\n",
                       s, s, info.name, info.day, info.hour, info.gold);
            } else {
                printf("[%d] Ячейка %d — ПУСТО\n", s, s);
            }
        }
        printf("\n \n");

        int choice = ask_state_menu("Выбери ячейку для загрузки: ");

        if (choice == 0) {
            exit = 1;
            continue;
        }
        if (choice < 1 || choice > SAVE_SLOTS_COUNT) {
            printf("Неверный выбор.\n");
            continue;
        }

        slot_path(choice, path, sizeof(path));
        if (!is_slot_occupied(choice)) {
            printf("Ошибка: ячейка %d пуста (файл '%s' не найден или повреждён).\n",
                   choice, path);
            continue;
        }

        if (!load_game(Nikra, game, path)) {
            printf("Ошибка: не удалось загрузить %s\n", path);
            continue;
        }

        *session_start = time(NULL);

        printf("Персонаж '%s' загружен из %s\n", Nikra->player_name, path);
        exit = 1;
    }
}



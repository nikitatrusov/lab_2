#include "map.h"


#include "effects.h"
#include "player.h"
#include "render.h"
#include "config.h"
#include "entities.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


Level Level_tower = {
    .width = 10,
    .height = 10,
    .floor_number = 1,
    .max_floor = 1
};


const SpawnProfile PROFILE_TOWER = { 10, 5, 2, 3, 5 };


void start_floor_timer(Player *Nikra) {
    Nikra->stats.floor_start_time = (int)time(NULL);
    Nikra->stats.current_floor_time = 0;
}


void stop_floor_timer(Player *Nikra) {
    int now = (int)time(NULL);

    int elapsed = now - Nikra->stats.floor_start_time;

    Nikra->stats.current_floor_time += elapsed;

    if (Nikra->stats.min_time_perfloor == 0 ||
        Nikra->stats.current_floor_time < Nikra->stats.min_time_perfloor) {

        Nikra->stats.min_time_perfloor =
            Nikra->stats.current_floor_time;
    }
}


int journey_check(GameState game, Player *Nikra) {
    if (Nikra == NULL) {
        printf("Создай персонажа прежде чем идти в поход\n");
        return 0;
    }
    else if (game.current_hour >= 2 && game.current_hour <= 8) {
        printf("Ты не можешь отправится в приключение ночью, дождись утра\n");
        return 0;
    }
    else if (STAMINA_JOURNEY_MIN <= Nikra->max_stamina / Nikra->cur_stamina) {
        printf("Ты слишком устал, нужно иметь больше 10% выносливости для начала приключения.\n");
        return 0;
    }
    return 1;
}


void free_map(Level *Level_tower) {
    if (Level_tower->mapLocation != NULL) {
        for (int i = 0; i < Level_tower->height; i++) {
            free(Level_tower->mapLocation[i]);
        }
        printf("Память карты очищена по адресу: %p\n", (void *)Level_tower->mapLocation);
        free(Level_tower->mapLocation);
        Level_tower->mapLocation = NULL;
    }
    
    if (Level_tower->entities != NULL) {
        printf("Память монстров очищена по адресу: %p\n", (void *)Level_tower->entities);
        free(Level_tower->entities);
        Level_tower->entities = NULL;
    }

    Level_tower->entity_count = 0;
}


int journey_evacuation_check(GameState *game, Player *Nikra) {
    if (Nikra->cur_stamina <= 1) {
        printf("Вы потеряли сознание в ходе приключения, к вашему счастью сущности в форме гномиков спасли вас.."
               "только кажется ваши карманы стали легче.. \n");
        Nikra->gold /=2;
        return 0;
    }
    else if (game->current_hour == 2) {
        printf("Кажется твоему герою хочется спать..\n"
               "К твоему счастью, сущности в форме гномиков вытащили тебя спящего из подземелья.."
               "только кажется ваши карманы стали легче.. \n");
            Nikra->gold /=2;
            return 0;
    }
    else if (Nikra->cur_health <= 0) {
        printf("Кажется твой герой пострадал слишком сильно..\n"
               "К твоему счастью, сущности в форме гномиков вытащили тебя спящего из подземелья.."
               "только кажется ваши карманы стали легче.. \n");
            Nikra->gold /=2;
            return 0;
    }
    return 1;
}


int generate_map(Level *Level_tower, Player *Nikra) {


    if (Level_tower->mapLocation != NULL) {
        for (int i = 0; i < Level_tower->height; i++) {
            free(Level_tower->mapLocation[i]);
        }
        free(Level_tower->mapLocation);
        free(Level_tower->entities);
        Level_tower->mapLocation = NULL;
    }

    Level_tower->mapLocation = (char**)calloc(Level_tower->height, sizeof(char*));
    Level_tower->entities = (Entity*)calloc(MAX_ENTITIES, sizeof(Entity));

    if (Level_tower->mapLocation == NULL) {
        printf("Что- то пошло не так\n");
        return 1;
    }

    if (Level_tower->entities == NULL) {
        printf("Что- то пошло не так\n");
        return 1;
    }




    for (int i = 0; i < Level_tower->height; i++) {
        Level_tower->mapLocation[i] = (char*)calloc(Level_tower->width, sizeof(char));
    }
    //Level_tower->mapLocation = calloc(Level_tower->width * Level_tower->height, 1);

    for (int y = 0; y < Level_tower->height; y++) {
        for ( int x = 0; x < Level_tower->width; x++) {
            if (x == 0 || y == 0 || x == Level_tower->width-1 || y == Level_tower->height-1)
                Level_tower->mapLocation[y][x] = '#';
            else
                Level_tower->mapLocation[y][x] = '.';
        }
    }

    for (int y = 1; y < Level_tower->height-1; y++) {
        for ( int x = 1; x < Level_tower->width-1; x++) {
            int tileId = x + y * Level_tower->width;
            if (randRange(rand_gen_min, rand_gen_max) < PROFILE_TOWER.tree_chance)
                spawn_entity(Level_tower, ENT_TREE, x, y);
            if (randRange(rand_gen_min, rand_gen_max) < PROFILE_TOWER.rock_chance)
                spawn_entity(Level_tower, ENT_ROCK, x, y);
            if (randRange(rand_gen_min, rand_gen_max) < PROFILE_TOWER.monster_chance)
                spawn_entity(Level_tower, ENT_MONSTER, x, y);
            if (randRange(rand_gen_min, rand_gen_max) < PROFILE_TOWER.heal_chance)
                spawn_entity(Level_tower, ENT_HEAL, x, y);
            if (randRange(rand_gen_min, rand_gen_max) < PROFILE_TOWER.rare_animal_chance)
                spawn_entity(Level_tower, ENT_RARE_ANIMAL, x, y);
        }
    }

    Level_tower->mapLocation[Nikra->playerY][Nikra->playerX] = 'D'; //Лестница на выход

    int ux, uy, tries, blocked = 0;
    do {
        ux = 1 + rand() % (Level_tower->width - 2);
        uy = 1 + rand() % (Level_tower->height - 2);
        for (int i = 0; i < Level_tower->entity_count; i++) {
            if (Level_tower->entities[i].is_alive && 
                Level_tower->entities[i].entityX == ux && 
                Level_tower->entities[i].entityY == uy) {
                blocked = 1;
                break;
            }
        }
        tries++;
    } while ((Level_tower->mapLocation[uy][ux] != '.' || blocked != 0) && tries < 100);
    Level_tower->mapLocation[uy][ux] = 'U';


    int fans = 2 + rand() % 3;   // 2..4
    for (int i = 0; i < fans; i++) {
        int fx, fy, tries = 0;
        do {
            fx = 1 + rand() % (Level_tower->width - 2);
            fy = 1 + rand() % (Level_tower->height - 2);
            tries++;
        } while (Level_tower->mapLocation[fy][fx] != '.' && tries < 100);
        if (Level_tower->mapLocation[fy][fx] != '.') continue;

        const char dirs[] = "><^v";
        Level_tower->mapLocation[fy][fx] = dirs[rand() % 4];
    }
    return 0;
}


int move_check(Level *Level_tower, Direction dir, Player *Nikra) {
    int nx = Nikra->playerX + DIR_DX[dir];
    int ny = Nikra->playerY + DIR_DY[dir];

    if (nx < 0 || nx >= Level_tower->width)  return 0;
    if (ny < 0 || ny >= Level_tower->height) return 0;
    if (Level_tower->mapLocation[ny][nx] == '#') return 0;

    Entity *target_entity = NULL;
    for (int i = 0; i < Level_tower->entity_count; i++) {
        Entity *e = &Level_tower->entities[i];
        if (e->is_alive && e->entityX == nx && e->entityY == ny) {
            target_entity = e;
            break; // Нашли сущность
        }
    }

    if (target_entity != NULL) {
        interact_with_entity(Level_tower, Nikra, target_entity);
        Nikra->stats.total_steps_done++;
        return 1;
    }

    Nikra->playerX = nx;
    Nikra->playerY = ny;
    int guard = 0;
    if (randRange(rand_gen_min, rand_gen_max) < 15) {
        int roll = randRange(rand_gen_min, rand_gen_max);
        if (roll > 66) {
            add_effect(3, 5, Nikra->effects, DEBUFF_POISON);
        } else if (roll > 33 && roll < 67) {
            add_effect(3, 5, Nikra->effects, DEBUFF_SPRAIN);
        } else {
            add_effect(3, 5, Nikra->effects, BUFF_LIVELINESS);
        }
    }
    while (apply_fan(Level_tower, Nikra) && guard++ < 15) {}
    return 1;
}


void begin_journey(Level *Level_tower, Player *Nikra, GameState *game) {

    start_floor_timer(Nikra);

    if (journey_check(*game, Nikra) == 0) {
        return;
    }

    Level_tower->floor_number = 1;
    Nikra->playerX = Level_tower->width / 2;
    Nikra->playerY = Level_tower->height / 2;

    if (generate_map(Level_tower, Nikra) != 0) {
        printf("Не удалось создать карту!!! \n");
        return;
    }

    printf("Этаж %d | wasd (q — выход): \n", Level_tower->floor_number);
    char line[16];
    while (1) {
        render_adventure(game, Level_tower, Nikra);
        if (input_adventure(game, Level_tower, Nikra, line) == 1) {
            stop_floor_timer(Nikra);
            return;
        }

        if (processes_adventure(game, Level_tower, Nikra, line) == 1) {
            stop_floor_timer(Nikra);
            return;
        }
    }
}



void read_map(void) {
    int safety = 1;
    FILE *input = fopen("Input.txt", "r");
    if (input == NULL) {
        printf("Не удалось открыть файл для получения кодированной карты");
        return;
    }

    FILE *output = fopen("output.txt", "w");
    if (output == NULL) {
        printf("Не удалось открыть файл для записи декодированной карты");
        fclose(input);
        return;       
    }

    char line[1000];
    char decoded[1000];
    int line_number = 0;
    int first_len = -1;

    while (fgets(line, sizeof line, input) != NULL) {
        line_number ++;
        line[strcspn(line, "\r\n")] = '\0';
        int len = map_decoder(line, decoded, sizeof decoded);

        if (first_len == -1) {                 //Проверка: Сравниваем все строки по длине первой строки. Так что важно в ней не наложать
            first_len = len;
        } else if (len != first_len) {
            printf("Ошибка, строка %d имеет длину %d, согласно первой строке ожидается %d\n", line_number, len, first_len);
            safety = 0;
            return;
        } }

    if (safety = 1) {
        rewind(input);                          //Запись: Возвращаемся к чтению input, только теперь, после проверки записываем все в output
        while (fgets(line, sizeof line, input) != NULL) {
            line[strcspn(line, "\r\n")] = '\0';
            map_decoder(line, decoded, sizeof decoded);
            fprintf(output, "%s\n", decoded);
            }
        
    }

    fclose(output);
    fclose(input);
}


int map_decoder(const char *encoded, char *decoded, int cap) {
    int len = 0, counter = 0;
    for (; *encoded; encoded++) {                                   //Проходимся по каждому символу в оригинальной строке
        if (*encoded >= '0' && *encoded <= '9') {                   //Говорим, что цифры - коды в диапазоне ежду символами '0' и '9'
            counter = counter * 10 + (*encoded - '0');              //'7' - '0' = 55-48 = 7. '7' -> 7. Плюс умножение на 10, если элементов больше 9
        } else {                                                    
            for (int i = 0; i < counter && len < cap - 1; i++) {    //Защита от переполнения. -1 для того чтобы влез \0
                decoded[len++] = *encoded;                          //Запихиваем символ в dcd и 
            }
            counter = 0;
        }
    }
    decoded[len] = '\0';
    return len;
}


int processes_adventure(GameState *game, Level *Level_tower, Player *Nikra, char *line) {
    process_debuffs(&Nikra->cur_health, Nikra->effects, &Nikra->cur_stamina);
    animals_escape(Level_tower, Nikra);
    if (journey_evacuation_check(game, Nikra) == 0) {
        diary_write(game, Level_tower, 2);
        free_map(Level_tower);
        return 1;
    }
    if (line[0] == 'q') {
        if (check_stairs(Level_tower, Nikra, game) == 2) {
            diary_write(game, Level_tower, 2);
            printf("Вы вышли из башни на 1-м этаже. \n");
            printf("Память карты очищена по адресу");
            free_map(Level_tower);
            return 1;
        }
        return 0;
    }
}

int input_adventure(GameState *game, Level *Level_tower, Player *Nikra, char *line) {
    printf("wasd (q — выход): ");
    if (!fgets(line, sizeof line, stdin)) return 0;   // EOF / ошибка ввода

    Direction dir = dir_from_key(line[0]);
    if (dir == DIR_NONE) return 0;

    if (move_check(Level_tower, dir, Nikra)) {
        Nikra->cur_stamina--;
        check_stairs(Level_tower, Nikra, game);
    }

    return 0;
}
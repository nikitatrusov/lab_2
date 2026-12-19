#include "utils.h"


#include "player.h"
#include "inventory.h"
#include "map.h"


#include <windows.h>
#include <stdio.h>


char user_name[MAX_USER_NAME_LEN];
int inventory[MAX_INV_SIZE] = {0};

    
GameState game = {
    .current_hour = 12,
    .current_day = 1,
    .gameState = 0,
    .inventory = {0}
};

//Функция проверки ввода для числовых значений
int failsafe_sys_numbers(const char *message_text) {

        int enter_data;
        int result;

        while (1) {
            printf("%s", message_text);   // переделать все через puts(str) !!!!
            // scanf дает 1, если число успешно считано
            result = scanf("%d", &enter_data);

            if (result == 1) {
                //Пользователь НЕ дурак, возвращаем число
                while (getchar() != '\n');
                return enter_data;
            } else {
                // Ошибка: введены не цифры (буквы, символы и т.д.)
                printf("Зачем буквы ввел Ара, не делай так дорогой, введи число\n");
                while (getchar() != '\n');
            }
        }
}

//Функция проверки ввода для русского языка
void failsafe_sys_russian(const char *message_text, char *out_message, size_t max_bytes) {
        HANDLE h_stdin = GetStdHandle(STD_INPUT_HANDLE); //Дескриптор стандартного ввода(ссылка на консоль), чтобы читать прям оттуда
        wchar_t wbuf[MAX_ITEM_NAME_LEN];                //буфер из широких символов, чтобы кириллица не ломалась
        DWORD charsRead = 0;                            //сколько в итоге символов прочитала функция

        fputs(message_text, stdout);                                    //Безопасно выводим текст
        fflush(stdout);                                                 //Принудительный сброс буфера
        ReadConsoleW(h_stdin, wbuf, max_bytes - 1, &charsRead, NULL);    //Читает строку из консоли. Откуда читать, куда ложить, макс символов
                                                                        //куда записать число прочитанных символов, и NULL
                                                                        //ReadConsoleW не ставит в конце \0, поэтому это делаем мы, чтобы wcscspn остановился
                                                                        //Ставим на место конца строки (\r\n) \0
        wbuf[charsRead] = L'\0';
        wbuf[wcscspn(wbuf, L"\r\n")] = L'\0';

        WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, out_message, (int)max_bytes, NULL, NULL); //WideChar в CP_UTF8, выводим в out_message
}


int randRange(int min, int max) {
    return min + rand() % (max - min +1);
}


//Функция показа времени
void time_showcase(GameState game) {
    printf("Текущее время: День %d, %02d:00\n", game.current_day, game.current_hour);   
}


//Функция изменения времени
void time_advance(GameState *game) {
    int hours;
    printf("Было %d:00 %2d-го дня, сколько часов ты проведешь за работой:", game->current_hour, game->current_day); //Подстава. так как мне впадлу переписать fail_sys
    hours = failsafe_sys_numbers("");                                                            //еще раз, есть этот принтф, который в свою очередь
    if (hours < 1) return;                                                               //сдвигает в случае неправильного ввода на след строку

    while (hours !=0) {
        if (game->current_hour == 2) {
            printf("Ты не можешь отдыхать ночью, ночью нужно спать\n");
            break;
        }

        game->current_hour++;
        game->current_day += game->current_hour / 24;
        game->current_hour = game->current_hour % 24;
        hours--;
    }
}


void time_advance_formap(GameState *game) {
        game->current_hour++;
        game->current_day += game->current_hour / 24;
        game->current_hour = game->current_hour % 24;
}


//Чтение файла с списком предметов item_catalogue.txt
void item_catalog_reader(void) {

    FILE *file = fopen("../item_catalogue.txt", "r");

    if (file == NULL) {
        perror("Не удалось найти файл");
    } else {
        printf("Файл прочитан успешно");

        //буферы для считывания данных с item_catalogue.txt
        int temp_id;
        char temp_name[MAX_ITEM_NAME_LEN];

        while (fscanf(file, "%d\t%63[^\n]", &temp_id, temp_name) == 2) {
            if (temp_id >= 0 && temp_id < MAX_ITEMS_INGAME) {
                item_names[temp_id].id = temp_id;
                strcpy(item_names[temp_id].name, temp_name);
            }
        }
        fclose(file);
    }
}

//Запись состояния игры в файл diary.txt. Mode = 1 - запись информации в дневник. 2 - автозапись событий после приключений
void diary_write(GameState *game, Level *Level_tower, int mode) {

    FILE *file = fopen("../diary.txt", "a");

    if (file == NULL) {
        perror("Не создать найти файл");
        fclose(file);
    } else if (mode == 1) {
        printf("Файл найден");
        fprintf(file, "Имя: %s, Сейчас %d часов %2d-го дня\n", Nikra->player_name, game->current_hour, game->current_day);
        for (int i = 0; i < MAX_INV_SIZE; i++) {
            fprintf(file, "Слот %d: [%d] (%s)\n", i, game->inventory[i], item_names[game->inventory[i]].name);
            
        }
    } else if (mode == 2) {
        printf("Запись успешна");
        fprintf(file, "\n--- ОТЧЕТ О ВЫЛАЗКЕ ---\n");
        fprintf(file, "День: %d | Этаж: %d\n", game->current_day, Level_tower->floor_number); //Костыль. надо поправить
        fprintf(file, "Добыто ресурсов: %d\n", Nikra->stats.total_resources_gathered);
        fprintf(file, "Побеждено монстров: %d\n", Nikra->stats.total_monsters_killed);
        fprintf(file, "-----------------------\n");
    }
    fclose(file);
}


int ask_state_menu(char *request) {
    int player_action;
    player_action = failsafe_sys_numbers(request);
    return player_action;
}


void time_sleep(GameState *game, Player *Nikra) {
    printf("Доброе утро фермер, за работу!\n");
    game->current_hour = 8;
    game->current_day++;
    Nikra->cur_stamina=Nikra->max_stamina;
}


static void trim_nl(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}


/* ---- Сохранение ---- */
int save_game(Player *Nikra, GameState *game, char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("fopen (save)");
        return 0;
    }

    fprintf(f, "# SAVE v1\n");

    /* ---- GameState ---- */
    fprintf(f, "gs.current_hour=%d\n", game->current_hour);
    fprintf(f, "gs.current_day=%d\n",  game->current_day);
    fprintf(f, "gs.gameState=%d\n",    game->gameState);

    /* Инвентарь: сохраняем все MAX_INV_SIZE слотов (ID предметов) */
    for (int i = 0; i < MAX_INV_SIZE; i++) {
        fprintf(f, "gs.item=%d\n", game->inventory[i]);
    }

    /* ---- Player ---- */
    fprintf(f, "p.max_health=%d\n",  Nikra->max_health);
    fprintf(f, "p.cur_health=%d\n",  Nikra->cur_health);
    fprintf(f, "p.max_stamina=%d\n", Nikra->max_stamina);
    fprintf(f, "p.cur_stamina=%d\n", Nikra->cur_stamina);
    fprintf(f, "p.attack=%d\n",      Nikra->attack);
    fprintf(f, "p.armor=%d\n",       Nikra->armor);
    fprintf(f, "p.gold=%d\n",        Nikra->gold);
    fprintf(f, "p.playerX=%d\n",     Nikra->playerX);
    fprintf(f, "p.playerY=%d\n",     Nikra->playerY);
    fprintf(f, "p.player_name=%s\n", Nikra->player_name);
    fprintf(f, "p.last_event=%s\n",  Nikra->last_event);

    /* ---- Effects ---- */
    for (int i = 0; i < MAX_EFFECTS; i++) {
        fprintf(f, "p.effect=%d|%d|%d\n",
                (int)Nikra->effects[i].type,
                Nikra->effects[i].time_left,
                Nikra->effects[i].power);
    }

    /* ---- Statistics ---- */
    fprintf(f, "p.stats.total_resources_gathered=%d\n", Nikra->stats.total_resources_gathered);
    fprintf(f, "p.stats.total_boosts_gathered=%d\n",    Nikra->stats.total_boosts_gathered);
    fprintf(f, "p.stats.total_monsters_killed=%d\n",    Nikra->stats.total_monsters_killed);
    fprintf(f, "p.stats.total_steps_done=%d\n",         Nikra->stats.total_steps_done);
    fprintf(f, "p.stats.max_floor_achieved=%d\n",       Nikra->stats.max_floor_achieved);
    fprintf(f, "p.stats.max_damage_done=%d\n",          Nikra->stats.max_damage_done);
    fprintf(f, "p.stats.max_damage_got=%d\n",           Nikra->stats.max_damage_got);
    fprintf(f, "p.stats.min_time_perfloor=%d\n",        Nikra->stats.min_time_perfloor);
    fprintf(f, "p.stats.time_ingame=%d\n",              Nikra->stats.time_ingame);
    fprintf(f, "p.stats.start_time=%d\n",               Nikra->stats.start_time);
    fprintf(f, "p.stats.end_time=%d\n",                 Nikra->stats.end_time);
    fprintf(f, "p.stats.floor_start_time=%d\n",         Nikra->stats.floor_start_time);
    fprintf(f, "p.stats.current_floor_time=%d\n",       Nikra->stats.current_floor_time);

    fprintf(f, "p.achievements=");
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++)
        fprintf(f, "%d ", Nikra->achievements[i]);
    fprintf(f, "\n");

    fclose(f);
    return 1;
}

/* ---- Загрузка ---- */
int load_game(Player *Nikra, GameState *game, char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen (load)");
        return 0;
    }
    char line[512];
    int corruption_check_health = 0;
    char corruption_check_name[64];
    while (fgets(line, sizeof(line), f)) {
        trim_nl(line);
        if (line[0] == '#' || line[0] == '\0') continue;

        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = line;
        char *val = eq + 1;
        if (!strcmp(key, "p.max_health"))  corruption_check_health  = atoi(val);
                else if (!strcmp(key, "p.player_name")) {
                    strncpy(Nikra->player_name, val, MAX_USER_NAME_LEN - 1);
                    Nikra->player_name[MAX_USER_NAME_LEN - 1] = '\0';
                }
        if (corruption_check_name[0] == '\0' || corruption_check_health <= 0) {
            fprintf(stderr, "Ошибка: файл сохранения повреждён или неполон.\n");
            return 0;
        }
    }

    memset(Nikra, 0, sizeof(*Nikra));
    memset(game,  0, sizeof(*game));

    int item_idx   = 0;
    int effect_idx = 0;


    while (fgets(line, sizeof(line), f)) {
        trim_nl(line);
        if (line[0] == '#' || line[0] == '\0') continue;

        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = line;
        char *val = eq + 1;

        /* ---------- GameState ---------- */
        if      (!strcmp(key, "gs.current_hour")) game->current_hour = atoi(val);
        else if (!strcmp(key, "gs.current_day"))  game->current_day  = atoi(val);
        else if (!strcmp(key, "gs.gameState"))    game->gameState    = atoi(val);
        else if (!strcmp(key, "gs.item")) {
            if (item_idx < MAX_INV_SIZE) {
                int id = atoi(val);
                if (id >= 0 && id < MAX_ITEMS_INGAME)
                    game->inventory[item_idx] = id;
                else
                    game->inventory[item_idx] = 0; /* некорректный ID → пустой слот */
                item_idx++;
            }
        }

        /* ---------- Player ---------- */
        else if (!strcmp(key, "p.max_health"))  Nikra->max_health  = atoi(val);
        else if (!strcmp(key, "p.cur_health"))  Nikra->cur_health  = atoi(val);
        else if (!strcmp(key, "p.max_stamina")) Nikra->max_stamina = atoi(val);
        else if (!strcmp(key, "p.cur_stamina")) Nikra->cur_stamina = atoi(val);
        else if (!strcmp(key, "p.attack"))      Nikra->attack      = atoi(val);
        else if (!strcmp(key, "p.armor"))       Nikra->armor       = atoi(val);
        else if (!strcmp(key, "p.gold"))        Nikra->gold        = atoi(val);
        else if (!strcmp(key, "p.playerX"))     Nikra->playerX     = atoi(val);
        else if (!strcmp(key, "p.playerY"))     Nikra->playerY     = atoi(val);

        else if (!strcmp(key, "p.player_name")) {
            strncpy(Nikra->player_name, val, MAX_USER_NAME_LEN - 1);
            Nikra->player_name[MAX_USER_NAME_LEN - 1] = '\0';
        }
        else if (!strcmp(key, "p.last_event")) {
            strncpy(Nikra->last_event, val, sizeof(Nikra->last_event) - 1);
            Nikra->last_event[sizeof(Nikra->last_event) - 1] = '\0';
        }
        else if (!strcmp(key, "p.achievements")) {
            char *t = val;
            for (int i = 0; i < MAX_ACHIEVEMENTS; i++)
                Nikra->achievements[i] = (int)strtol(t, &t, 10);
        }


        /* ---------- Statistics ---------- */
        else if (!strcmp(key, "p.stats.total_resources_gathered"))
            Nikra->stats.total_resources_gathered = atoi(val);
        else if (!strcmp(key, "p.stats.total_boosts_gathered"))
            Nikra->stats.total_boosts_gathered = atoi(val);
        else if (!strcmp(key, "p.stats.total_monsters_killed"))
            Nikra->stats.total_monsters_killed = atoi(val);
        else if (!strcmp(key, "p.stats.total_steps_done"))
            Nikra->stats.total_steps_done = atoi(val);
        else if (!strcmp(key, "p.stats.max_floor_achieved"))
            Nikra->stats.max_floor_achieved = atoi(val);
        else if (!strcmp(key, "p.stats.max_damage_done"))
            Nikra->stats.max_damage_done = atoi(val);
        else if (!strcmp(key, "p.stats.max_damage_got"))
            Nikra->stats.max_damage_got = atoi(val);
        else if (!strcmp(key, "p.stats.min_time_perfloor"))
            Nikra->stats.min_time_perfloor = atoi(val);
        else if (!strcmp(key, "p.stats.time_ingame"))
            Nikra->stats.time_ingame = atoi(val);
        else if (!strcmp(key, "p.stats.start_time"))
            Nikra->stats.start_time = atoi(val);
        else if (!strcmp(key, "p.stats.end_time"))
            Nikra->stats.end_time = atoi(val);
        else if (!strcmp(key, "p.stats.floor_start_time"))
            Nikra->stats.floor_start_time = atoi(val);
        else if (!strcmp(key, "p.stats.current_floor_time"))
            Nikra->stats.current_floor_time = atoi(val);
    }

    fclose(f);


    return 1;
}



void slot_path(int slot, char *out, size_t out_size)
{
    snprintf(out, out_size, "save_%d.txt", slot);
}

int file_exists(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    fclose(f);
    return 1;
}


int confirm_overwrite(int slot)
{
    SaveSlotInfo info;
    if (!save_slot_info(slot, &info)) {
        return 1; /* слот пуст — перезаписывать нечего */
    }

    printf("\n--- Ячейка %d занята ---\n", slot);
    printf("Персонаж: %s\n", info.name);
    printf("День: %d, Час: %d\n", info.day, info.hour);
    printf("Золото: %d\n", info.gold);
    printf("Время в игре: %d сек\n", info.time_ingame);
    printf("------------------------\n");

    char answer[32] = {0};
    failsafe_sys_russian("Перезаписать сохранение? (y/n): ", answer, sizeof(answer));

    if (strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0 ||
        strcmp(answer, "д") == 0 || strcmp(answer, "Д") == 0)
        return 1;

    return 0;
}


static void trim_nl_slot(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}


int save_slot_info(int slot, SaveSlotInfo *info)
{
    memset(info, 0, sizeof(*info));

    char path[64];
    slot_path(slot, path, sizeof(path));

    FILE *f = fopen(path, "r");
    if (!f) return 0;

    char line[512];
    int has_name = 0, has_hp = 0;

    while (fgets(line, sizeof(line), f)) {
        trim_nl_slot(line);
        if (line[0] == '#' || line[0] == '\0') continue;

        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = line;
        char *val = eq + 1;

        if (!strcmp(key, "p.player_name")) {
            strncpy(info->name, val, MAX_USER_NAME_LEN - 1);
            info->name[MAX_USER_NAME_LEN - 1] = '\0';
            has_name = 1;
        }
        else if (!strcmp(key, "p.max_health")) {
            has_hp = atoi(val) > 0;
        }
        else if (!strcmp(key, "gs.current_day"))  info->day = atoi(val);
        else if (!strcmp(key, "gs.current_hour")) info->hour = atoi(val);
        else if (!strcmp(key, "p.gold"))          info->gold = atoi(val);
        else if (!strcmp(key, "p.stats.time_ingame")) info->time_ingame = atoi(val);
    }

    fclose(f);

    if (!has_name || !has_hp) return 0;

    info->occupied = 1;
    return 1;
}

int is_slot_occupied(int slot)
{
    char path[64];
    slot_path(slot, path, sizeof(path));
    return file_exists(path);
}
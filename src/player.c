#include "player.h"


#include "inventory.h"
#include "render.h"


#include <stdlib.h>
#include <string.h>
#include <stdio.h>


Player *Nikra = NULL;


void character_creation() {
    if (Nikra != NULL) {
        char answer[10];
        failsafe_sys_russian("Вы хотите перезаписать персонажа? Старый персонаж будет удален\n", answer, sizeof(answer));

        if (strcmp(answer, "да") == 0 || strcmp(answer, "yes") == 0) {
            printf("Освобождаем память по адресу: %p\n", (void*)Nikra);
            printf("Статистика вашего старого персонажа: \n \n");
            render_statistics_old(Nikra);
            free(Nikra);
            Nikra = NULL; 
        }
        else {
            printf("Перезапись персонажа отменена\n");
            return;
        }
    }

    if (Nikra == NULL) {
        Nikra = (Player*)malloc(sizeof(Player));

        if (Nikra == NULL) {
            printf("Ошибка выделения памяти\n");
            exit(1);
        }
    }
    memset(Nikra, 0, sizeof(Player));

    printf("Память успешно выделена\n");

    failsafe_sys_russian("Приветствую тебя, фермер. Как тебя зовут?\n", Nikra->player_name, sizeof(Nikra->player_name));
    Nikra->max_health = 100;
    Nikra->cur_health = 100;
    Nikra->max_stamina = 1000;
    Nikra->cur_stamina = 1000;
    Nikra->attack = 1000;
    Nikra->armor = 1;
    Nikra->gold = 0;
    Nikra->playerX = 5;
    Nikra->playerY = 5;
    Nikra->last_event[0] = '\0';
    memset(&Nikra->stats, 0, sizeof(Statistics));
}


void character_showcase() {
    if (Nikra != NULL) {
        printf("\n==================================\n");
        printf("         КАРТОЧКА ПЕРСОНАЖА       \n");
        printf("==================================\n");
        printf(" Имя:       %s\n", Nikra->player_name);
        printf(" Здоровье:  %d / %d\n", Nikra->cur_health, Nikra->max_health);
        printf(" Вынослив.: %d / %d\n", Nikra->cur_stamina, Nikra->max_stamina);
        printf(" Золото:    %d\n", Nikra->gold);
        time_showcase(game);
        inventory_showcase(game);
        printf("==================================\n\n");
    }
}
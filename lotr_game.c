#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h> // PRVOK 1: Quality of Life (ovládanie bez Enteru)

// --- STRUKTURY ---
typedef struct {
    int x, y;
    int hp, max_hp;
    int attack;
    int defense;
    // Sledovanie pre Prvok 5: Úlohy
    int enemies_killed;
    int defeated_nazgul;
    int game_saved;
} Player;

// PRVOK 4: BOJ (Hráč aj nepriatelia majú životy, útok a obranu)
typedef struct {
    char name[20];
    int hp;
    int attack;
    int defense;
} Enemy;

// PRVOK 3: MAPA (Veľkosť aspoň 5x5)
char map[5][5] = {
    {'R', '.', '.', '.', 'G'},
    {'.', 'O', '.', 'T', '.'},
    {'.', '.', '.', '.', '.'},
    {'G', '.', 'U', '.', 'N'},
    {'.', '.', 'O', '.', 'M'}
};

// PRVOK 4: BOJ (Implementujte aspoň 5 nepriateľov)
Enemy enemies[5] = {
    {"Skriatok",  20,  5, 2},
    {"Orok",      35,  8, 3},
    {"Uruk-hai",  50, 12, 5},
    {"Troll",     70, 15, 6},
    {"Nazgul",    90, 18, 8}
};

// PRVOK 2: SAVE/LOAD (Ukladanie do súboru)
void save_game(Player *p) {
    FILE *file = fopen("save.txt", "w");
    if (!file) return;

    p->game_saved = 1; // Splnenie úlohy č. 3

    fprintf(file, "%d %d %d %d %d %d %d %d %d\n",
            p->x, p->y, p->hp, p->max_hp, p->attack, p->defense,
            p->enemies_killed, p->defeated_nazgul, p->game_saved);

    for(int i=0; i<5; i++)
        for(int j=0; j<5; j++)
            fprintf(file, "%c", map[i][j]);

    fclose(file);
    printf("\n[Hra bola uspesne ulozena do save.txt!]\n");
}

// PRVOK 2: SAVE/LOAD (Načítanie zo súboru)
int load_game(Player *p) {
    FILE *file = fopen("save.txt", "r");
    if (!file) return 0;

    fscanf(file, "%d %d %d %d %d %d %d %d %d\n",
           &p->x, &p->y, &p->hp, &p->max_hp, &p->attack, &p->defense,
           &p->enemies_killed, &p->defeated_nazgul, &p->game_saved);

    for(int i=0; i<5; i++)
        for(int j=0; j<5; j++)
            fscanf(file, " %c", &map[i][j]);

    fclose(file);
    printf("\n[Hra bola nacitana!]\n");
    return 1;
}

// PRVOK 4: BOJ (Upravený: útok iba na klávesu 'L', bez úteku)
void combat(Player *p, char enemy_char) {
    int e_idx = 0;
    if (enemy_char == 'G') e_idx = 0;
    else if (enemy_char == 'O') e_idx = 1;
    else if (enemy_char == 'U') e_idx = 2;
    else if (enemy_char == 'T') e_idx = 3;
    else if (enemy_char == 'N') e_idx = 4;

    Enemy e = enemies[e_idx];
    printf("\nBojujes proti: %s\n", e.name);

    while (p->hp > 0 && e.hp > 0) {
        printf("Tvoje HP: %d | HP %s: %d\n", p->hp, e.name, e.hp);
        printf("Stlac 'L' pre utok: ");

        int action = _getch(); // PRVOK 1: Quality of Life (bez Enteru)

        // Ak hráč stlačil niečo iné ako 'l' alebo 'L', cyklus sa zopakuje a čaká ďalej
        if (action != 'l' && action != 'L') {
            printf("\n");
            continue;
        }

        int dmg_e = p->attack - e.defense;
        if (dmg_e < 0) dmg_e = 0;
        e.hp -= dmg_e;
        printf("\nDal si %d poskodenia.\n", dmg_e);

        if (e.hp <= 0) {
            printf("Vyhral si!\n");
            p->enemies_killed++;

            if (enemy_char == 'N') {
                p->defeated_nazgul = 1;
            }

            p->hp += 10;
            if (p->hp > p->max_hp) p->hp = p->max_hp;
            return;
        }

        int dmg_p = e.attack - p->defense;
        if (dmg_p < 0) dmg_p = 0;
        p->hp -= dmg_p;
        printf("%s ti dal %d poskodenia.\n\n", e.name, dmg_p);
    }
}

int main() {
    srand(time(NULL));
    Player p = {0, 0, 100, 100, 25, 5, 0, 0, 0};
    int input;

    printf("Vitaj v hre! Chces nacitat save.txt? (a/n): ");
    input = _getch();
    if (input == 'a' || input == 'A') load_game(&p);

    while (p.hp > 0) {
        printf("\n--- STREDOZEM ---\n");
        for (int y = 0; y < 5; y++) {
            for (int x = 0; x < 5; x++) {
                if (p.x == x && p.y == y) printf(" P ");
                else printf(" %c ", map[y][x]);
            }
            printf("\n");
        }

        printf("\nStatistiky hraca | HP: %d/%d | Utok: %d | Obrana: %d\n", p.hp, p.max_hp, p.attack, p.defense);

        // PRVOK 5: ULOHY
        printf("\n--- ULOHY ---\n");
        printf("1. Poraz Nazgula (Znak 'N') [Boj] : %s\n", p.defeated_nazgul ? "SPLNENE" : "NESPLNENE");
        printf("2. Poraz celkovo 3 nepriatelov  : %d/3\n", p.enemies_killed < 3 ? p.enemies_killed : 3);
        printf("3. Uloz hru klavesou 'u' [Save] : %s\n", p.game_saved ? "SPLNENE" : "NESPLNENE");

        printf("\nPohyb (w/a/s/d) | Ulozit (u) | Koniec (q): ");
        input = _getch(); // PRVOK 1: Quality of Life (bez Enteru)

        int old_x = p.x;
        int old_y = p.y;

        int nx = p.x, ny = p.y;
        if (input == 'w' && p.y > 0) ny--;
        else if (input == 's' && p.y < 4) ny++;
        else if (input == 'a' && p.x > 0) nx--;
        else if (input == 'd' && p.x < 4) nx++;
        else if (input == 'u') { save_game(&p); continue; }
        else if (input == 'q') break;
        else continue;

        p.x = nx; p.y = ny;
        char tile = map[p.y][p.x];

        if (tile == 'R') {
            printf("\nRoklinka! HP plne obnovene.\n");
            p.hp = p.max_hp;
        }
        else if (tile == 'G' || tile == 'O' || tile == 'U' || tile == 'T' || tile == 'N') {
            combat(&p, tile);
            if (p.hp > 0) map[p.y][p.x] = '.';
        }
        else if (tile == 'M') {
            if (p.enemies_killed >= 3 && p.defeated_nazgul && p.game_saved) {
                printf("\n*** GRATULUJEM! ***\nSplnil si vsetky 3 ulohy a dosiahol Mordor. Vyhral si!\n");
                break;
            } else {
                printf("\n!!! VSTUP ZABLOKOVANY !!!\nNemozes vstupit do Mordoru, kym nesplnis vsetky 3 ulohy!\n");
                p.x = old_x;
                p.y = old_y;
            }
        }
    }

    if (p.hp <= 0) printf("\nZomrel si. Koniec hry.\n");
    return 0;
}

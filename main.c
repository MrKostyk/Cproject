#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define W 23
#define H 13
#define ITEMS 15
#define ENEMIES 5
#define MAX_HP 80

typedef struct {
    char *name;
    int price, power;
} Item;

typedef struct {
    char *name;
    int x, y, hp, atk, def, gold, loot, qty;
} Enemy;

typedef struct {
    int x, y, hp, gold, weapon, armor;
    int bag[ITEMS];
    int dead[ENEMIES];
} Player;

Item items[ITEMS] = {
    {"Knife", 12, 2},
    {"Sword", 30, 5},
    {"Axe", 55, 8},
    {"Spear", 85, 12},
    {"Runeblade", 130, 17},

    {"Coat", 10, 1},
    {"Leather", 25, 3},
    {"Mail", 45, 5},
    {"Plate", 75, 8},
    {"Frostguard", 115, 11},

    {"Berries", 5, 10},
    {"Bandage", 9, 20},
    {"Potion", 15, 35},
    {"Elixir", 23, 55},
    {"Phoenix brew", 35, 80}
};

Enemy enemies[ENEMIES] = {
    {"Wolf", 5, 1, 24, 7, 1, 35, 10, 2},
    {"Bandit", 9, 5, 35, 9, 2, 45, 1, 1},
    {"Wraith", 13, 3, 44, 11, 3, 60, 12, 2},
    {"Ice Golem", 17, 7, 60, 13, 5, 85, 8, 1},
    {"Snow King", 21, 11, 85, 16, 6, 150, 4, 1}
};

char world[H][W + 1] = {
    "#######################",
    "#.........#...........#",
    "#..###....#..###......#",
    "#.........#...........#",
    "#.....................#",
    "#..###...........###..#",
    "#.....................#",
    "#.....###.............#",
    "#...........###.......#",
    "#..S..................#",
    "#...............###...#",
    "#..C..................#",
    "#######################"
};

Player p = {
    .x = 1,
    .y = 1,
    .hp = MAX_HP,
    .gold = 45,
    .weapon = 0,
    .armor = 5,
    .bag = {[0] = 1, [5] = 1, [11] = 2}
};

char message[160] = "Defeat all five enemies!";

int key(void) {
    int c = _getch();

    if (c == 0 || c == 224) {
        switch (_getch()) {
            case 72: return 'w';
            case 80: return 's';
            case 75: return 'a';
            case 77: return 'd';
            default: return 0;
        }
    }

    if (c == 27) return 'x';

    return tolower(c);
}

void clear(void) {
    system("cls");
}

void pause_game(void) {
    puts("Press any key...");
    key();
}

int max(int a, int b) {
    return a > b ? a : b;
}

int attack(void) {
    return 8 + items[p.weapon].power;
}

int defense(void) {
    return 2 + items[p.armor].power;
}

int kills(void) {
    int count = 0;

    for (int i = 0; i < ENEMIES; i++)
        count += p.dead[i];

    return count;
}

/* Mapa */

void draw(void) {
    clear();

    puts("============================================================");
    puts("       The Great Battle of a Not-So-Great Hero");
    puts("             with a Knife in His Pocket");
    puts("    Against the Legendary Snow King - To the Death");
    puts("============================================================");

    printf("HP [");

    for (int i = 0; i < 20; i++)
        putchar(i * 4 < p.hp ? '#' : '-');

    printf("] %d/%d\n", p.hp, MAX_HP);

    printf("Gold: %d | ATK: %d | DEF: %d | Kills: %d/5\n\n",
           p.gold, attack(), defense(), kills());

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            char c = world[y][x];

            for (int i = 0; i < ENEMIES; i++) {
                if (!p.dead[i] && enemies[i].x == x &&
                    enemies[i].y == y)
                    c = '1' + i;
            }

            if (p.x == x && p.y == y)
                c = '@';

            printf("%c ", c);
        }

        puts("");
    }

    puts("\n@ Player | # Wall | S Shop | C Camp");
    puts("1-5 Enemies");
    puts("WASD / Arrows | I Inventory | F Interact");
    puts("K Save | L Load | Q Quit");

    puts(message);
}

/* Inventar */

int equipped(int i) {
    return i == p.weapon || i == p.armor;
}

void show_items(int mode) {
    for (int i = 0; i < ITEMS; i++) {
        if (mode != 1 && p.bag[i] == 0)
            continue;

        printf("%c %s | Power: %d | x%d",
               'A' + i, items[i].name,
               items[i].power, p.bag[i]);

        if (mode == 1)
            printf(" | %d gold", items[i].price);

        if (mode == 2)
            printf(" | %d gold", items[i].price / 2);

        if (equipped(i))
            printf(" [Equipped]");

        puts("");
    }
}

int choose_item(void) {
    puts("Choose A-O | X Back");

    int i = key() - 'a';

    if (i < 0 || i >= ITEMS)
        return -1;

    return i;
}

int heal(int i) {
    if (i < 10 || i >= ITEMS)
        return 0;

    if (p.bag[i] == 0 || p.hp == MAX_HP)
        return 0;

    p.bag[i]--;
    p.hp += items[i].power;

    if (p.hp > MAX_HP)
        p.hp = MAX_HP;

    return 1;
}

void inventory(void) {
    while (1) {
        clear();
        puts("========== INVENTORY ==========");

        show_items(0);

        int i = choose_item();

        if (i == -1)
            return;

        if (p.bag[i] == 0)
            puts("You do not own this item.");
        else if (i < 5)
            p.weapon = i;
        else if (i < 10)
            p.armor = i;
        else if (heal(i))
            puts("Healed!");
        else
            puts("Cannot heal.");

        pause_game();
    }
}

/* Obchod */

void shop(void) {
    while (1) {
        clear();

        printf("SHOP | Gold: %d\n", p.gold);
        puts("B Buy | S Sell | X Exit");

        int c = key();

        if (c == 'x')
            return;

        if (c != 'b' && c != 's')
            continue;

        clear();

        if (c == 'b')
            show_items(1);
        else
            show_items(2);

        int i = choose_item();

        if (i == -1)
            continue;

        if (c == 'b') {
            if (p.gold >= items[i].price && p.bag[i] < 99) {
                p.gold -= items[i].price;
                p.bag[i]++;
                puts("Purchased!");
            } else {
                puts("Cannot buy.");
            }
        } else {
            if (p.bag[i] == 0) {
                puts("You do not own this item.");
            } else if (equipped(i) && p.bag[i] == 1) {
                puts("Item is equipped.");
            } else {
                p.gold += items[i].price / 2;
                p.bag[i]--;
                puts("Sold!");
            }
        }

        pause_game();
    }
}

/* Boj */

int battle(int i) {
    Enemy e = enemies[i];
    int hp = e.hp;
    int round = 0;

    while (p.hp > 0) {
        clear();

        printf("========== %s ==========\n", e.name);
        printf("Enemy HP: %d/%d\n", hp, e.hp);
        printf("Your HP: %d/%d\n", p.hp, MAX_HP);

        puts("A Attack | G Guard | H Heal | R Retreat");

        int c = key();
        int hit = 0;
        int hurt = max(1, e.atk - defense());

        if (c == 'r' || c == 'x') {
            strcpy(message, "You retreated.");
            return 0;
        }

        if (c == 'a') {
            hit = max(1, attack() - e.def);
        } else if (c == 'g') {
            hit = max(1, (attack() - e.def) * 2 / 3);
            hurt = max(1, hurt / 3);
        } else if (c == 'h') {
            for (int j = 10; j < ITEMS; j++) {
                if (p.bag[j] > 0)
                    printf("%c %s x%d\n",
                           'A' + j, items[j].name, p.bag[j]);
            }

            if (!heal(choose_item()))
                continue;
        } else {
            continue;
        }

        hp -= hit;

        if (hp <= 0) {
            p.dead[i] = 1;
            p.gold += e.gold;
            p.bag[e.loot] += e.qty;

            if (p.bag[e.loot] > 99)
                p.bag[e.loot] = 99;

            printf("Victory! +%d gold\n", e.gold);
            printf("Loot: %s\n", items[e.loot].name);

            strcpy(message, "Enemy defeated!");
            pause_game();

            return 1;
        }

        round++;

        if (round % 3 == 0 && c != 'g')
            hurt += 3;

        p.hp -= hurt;

        printf("Damage dealt: %d\n", hit);
        printf("Damage received: %d\n", hurt);

        pause_game();
    }

    p.x = 3;
    p.y = 11;
    p.hp = MAX_HP;
    p.gold /= 2;

    strcpy(message, "Defeated! Lost half your gold.");

    return 0;
}

/* Pohyb */

void move(int dx, int dy) {
    int x = p.x + dx;
    int y = p.y + dy;

    if (x < 0 || x >= W || y < 0 || y >= H)
        return;

    if (world[y][x] == '#') {
        strcpy(message, "A wall blocks your path.");
        return;
    }

    for (int i = 0; i < ENEMIES; i++) {
        if (!p.dead[i] && enemies[i].x == x &&
            enemies[i].y == y) {

            if (i == 4 && kills() < 4) {
                strcpy(message, "Defeat four guardians first.");
                return;
            }

            if (!battle(i))
                return;

            p.x = x;
            p.y = y;
            return;
        }
    }

    p.x = x;
    p.y = y;

    if (world[y][x] == 'S')
        strcpy(message, "Press F to open shop.");
    else if (world[y][x] == 'C')
        strcpy(message, "Press F to heal.");
    else
        strcpy(message, "Moving...");
}

/* Ulozenie a nacitanie */

int valid(Player t) {
    if (t.x < 1 || t.x >= W - 1 ||
        t.y < 1 || t.y >= H - 1)
        return 0;

    if (world[t.y][t.x] == '#')
        return 0;

    if (t.hp < 1 || t.hp > MAX_HP || t.gold < 0 ||
        t.gold > 100000)
        return 0;

    if (t.weapon < 0 || t.weapon >= 5 ||
        t.armor < 5 || t.armor >= 10)
        return 0;

    for (int i = 0; i < ITEMS; i++)
        if (t.bag[i] < 0 || t.bag[i] > 99)
            return 0;

    for (int i = 0; i < ENEMIES; i++)
        if (t.dead[i] != 0 && t.dead[i] != 1)
            return 0;

    return t.bag[t.weapon] > 0 && t.bag[t.armor] > 0;
}

void save(void) {
    FILE *f = fopen("game.dat", "wb");

    if (f == NULL) {
        strcpy(message, "Save failed.");
        return;
    }

    int ok = fwrite(&p, sizeof(Player), 1, f) == 1;

    if (fclose(f) != 0)
        ok = 0;

    if (ok)
        strcpy(message, "Game saved.");
    else
        strcpy(message, "Save failed.");
}

void load(void) {
    FILE *f = fopen("game.dat", "rb");

    if (f == NULL) {
        strcpy(message, "No saved game.");
        return;
    }

    Player temp;

    if (fread(&temp, sizeof(Player), 1, f) == 1 &&
        valid(temp)) {
        p = temp;
        strcpy(message, "Game loaded.");
    } else {
        strcpy(message, "Invalid save.");
    }

    fclose(f);
}

/* Hlavny herny cyklus */

int main(void) {
    while (1) {
        draw();

        if (kills() == ENEMIES) {
            puts("SNOW KING DEFEATED! YOU WIN!");
            return 0;
        }

        switch (key()) {
            case 'w': move(0, -1); break;
            case 's': move(0, 1); break;
            case 'a': move(-1, 0); break;
            case 'd': move(1, 0); break;

            case 'i': inventory(); break;
            case 'k': save(); break;
            case 'l': load(); break;

            case 'f':
                if (abs(p.x - 3) + abs(p.y - 9) <= 1) {
                    shop();
                } else if (abs(p.x - 3) + abs(p.y - 11) <= 1) {
                    p.hp = MAX_HP;
                    strcpy(message, "Full HP restored.");
                } else {
                    strcpy(message, "Go near S or C.");
                }
                break;

            case 'q':
                return 0;
        }
    }
}
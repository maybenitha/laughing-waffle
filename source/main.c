#include <SDL/SDL.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define W 1280
#define H 720
#define N 8

typedef struct { float x, y, s; int r; } Ball;

static void rect(SDL_Surface *s, int x, int y, int w, int h, Uint32 c) {
    SDL_Rect r = { x, y, w, h };
    SDL_FillRect(s, &r, c);
}

static void circle(SDL_Surface *s, int cx, int cy, int r, Uint32 c) {
    int dy;
    for (dy = -r; dy <= r; dy++) {
        int dx = 0;
        while (dx * dx + dy * dy <= r * r) dx++;
        rect(s, cx - dx, cy + dy, dx * 2, 1, c);
    }
}

static void respawn(Ball *b, float base) {
    b->r = 14 + rand() % 14;
    b->x = (float)(b->r + rand() % (W - 2 * b->r));
    b->y = (float)(-(rand() % H));
    b->s = base + (rand() % 100) / 40.0f;
}

static const char *G(char c, int row) {
    switch (c) {
    case 'A': { static const char *r[7] = {".###.","#...#","#...#","#####","#...#","#...#","#...#"}; return r[row]; }
    case 'B': { static const char *r[7] = {"####.","#...#","#...#","####.","#...#","#...#","####."}; return r[row]; }
    case 'D': { static const char *r[7] = {"####.","#...#","#...#","#...#","#...#","#...#","####."}; return r[row]; }
    case 'E': { static const char *r[7] = {"#####","#....","#....","####.","#....","#....","#####"}; return r[row]; }
    case 'G': { static const char *r[7] = {".####","#....","#....","#..##","#...#","#...#",".###."}; return r[row]; }
    case 'H': { static const char *r[7] = {"#...#","#...#","#...#","#####","#...#","#...#","#...#"}; return r[row]; }
    case 'L': { static const char *r[7] = {"#....","#....","#....","#....","#....","#....","#####"}; return r[row]; }
    case 'N': { static const char *r[7] = {"#...#","##..#","#.#.#","#..##","#...#","#...#","#...#"}; return r[row]; }
    case 'O': { static const char *r[7] = {".###.","#...#","#...#","#...#","#...#","#...#",".###."}; return r[row]; }
    case 'P': { static const char *r[7] = {"####.","#...#","#...#","####.","#....","#....","#...."}; return r[row]; }
    case 'R': { static const char *r[7] = {"####.","#...#","#...#","####.","#.#..","#..#.","#...#"}; return r[row]; }
    case 'S': { static const char *r[7] = {".####","#....","#....",".###.","....#","....#","####."}; return r[row]; }
    case 'T': { static const char *r[7] = {"#####","..#..","..#..","..#..","..#..","..#..","..#.."}; return r[row]; }
    case 'U': { static const char *r[7] = {"#...#","#...#","#...#","#...#","#...#","#...#",".###."}; return r[row]; }
    case 'W': { static const char *r[7] = {"#...#","#...#","#...#","#.#.#","#.#.#","##.##","#...#"}; return r[row]; }
    case 'Y': { static const char *r[7] = {"#...#","#...#",".#.#.","..#..","..#..","..#..","..#.."}; return r[row]; }
    case '\'': { static const char *r[7] = {"..#..","..#..",".....",".....",".....",".....","....."}; return r[row]; }
    default: return ".....";
    }
}

static void text(SDL_Surface *s, const char *str, int cx, int y, int k, Uint32 col) {
    int len = (int)strlen(str), i, row, c;
    int x0 = cx - (len * 6 * k - k) / 2;
    for (i = 0; i < len; i++)
        for (row = 0; row < 7; row++) {
            const char *g = G(str[i], row);
            for (c = 0; c < 5; c++)
                if (g[c] == '#') rect(s, x0 + i * 6 * k + c * k, y + row * k, k, k, col);
        }
}

static void tower(SDL_Surface *s, int x, int w, int h, int gy, int broken, Uint32 col) {
    int cx, m = 12;
    rect(s, x, gy - h, w, h, col);
    for (cx = x; cx < x + w - m; cx += 2 * m)
        if (!(broken && cx > x + w / 2)) rect(s, cx, gy - h - m, m, m, col);
}

static void knight(SDL_Surface *s, int x, int y, int k, Uint32 teal, Uint32 dark, Uint32 gold, Uint32 red) {
    rect(s, x - 30 * k, y - 72 * k, 18 * k, 50 * k, red);
    rect(s, x - 10 * k, y - 40 * k, 8 * k, 40 * k, dark);
    rect(s, x + 2 * k, y - 40 * k, 8 * k, 40 * k, dark);
    rect(s, x - 14 * k, y - 78 * k, 28 * k, 40 * k, teal);
    rect(s, x - 14 * k, y - 46 * k, 28 * k, 5 * k, gold);
    rect(s, x - 2 * k, y - 76 * k, 4 * k, 30 * k, gold);
    rect(s, x - 20 * k, y - 80 * k, 12 * k, 12 * k, gold);
    rect(s, x + 8 * k, y - 80 * k, 12 * k, 12 * k, gold);
    rect(s, x - 9 * k, y - 99 * k, 18 * k, 21 * k, gold);
    rect(s, x - 1 * k, y - 91 * k, 10 * k, 3 * k, dark);
    rect(s, x - 13 * k, y - 114 * k, 5 * k, 16 * k, gold);
    rect(s, x - 3 * k, y - 118 * k, 6 * k, 20 * k, gold);
    rect(s, x + 8 * k, y - 114 * k, 5 * k, 16 * k, gold);
    rect(s, x + 24 * k, y - 135 * k, 2 * k, 135 * k, dark);
    rect(s, x + 22 * k, y - 146 * k, 6 * k, 12 * k, gold);
    rect(s, x + 26 * k, y - 128 * k, 20 * k, 14 * k, red);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;

    FILE *lg = fopen("/dev_hdd0/tmp/dawn_log.txt", "w");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_TIMER) < 0) {
        if (lg) { fprintf(lg, "init: %s\n", SDL_GetError()); fclose(lg); }
        return 1;
    }
    SDL_Surface *scr = SDL_SetVideoMode(W, H, 32, SDL_SWSURFACE);
    if (!scr) scr = SDL_SetVideoMode(W, H, 0, SDL_SWSURFACE | SDL_ANYFORMAT);
    if (!scr) {
        if (lg) { fprintf(lg, "video: %s\n", SDL_GetError()); fclose(lg); }
        return 1;
    }
    if (lg) { fprintf(lg, "ok %dx%d bpp %d\n", scr->w, scr->h, scr->format->BitsPerPixel); fclose(lg); }
    if (SDL_NumJoysticks() > 0) SDL_JoystickOpen(0);

    Uint32 sky1 = SDL_MapRGB(scr->format, 59, 42, 90);
    Uint32 sky2 = SDL_MapRGB(scr->format, 184, 71, 90);
    Uint32 sky3 = SDL_MapRGB(scr->format, 240, 138, 75);
    Uint32 sun  = SDL_MapRGB(scr->format, 253, 231, 160);
    Uint32 gnd  = SDL_MapRGB(scr->format, 42, 28, 51);
    Uint32 teal = SDL_MapRGB(scr->format, 42, 102, 112);
    Uint32 dteal= SDL_MapRGB(scr->format, 31, 74, 82);
    Uint32 gold = SDL_MapRGB(scr->format, 217, 164, 65);
    Uint32 red  = SDL_MapRGB(scr->format, 163, 49, 46);
    Uint32 fire = SDL_MapRGB(scr->format, 255, 120, 30);
    Uint32 core = SDL_MapRGB(scr->format, 255, 220, 90);
    Uint32 t1   = SDL_MapRGB(scr->format, 26, 18, 38);
    Uint32 t2   = SDL_MapRGB(scr->format, 74, 35, 80);
    Uint32 t3   = SDL_MapRGB(scr->format, 138, 58, 79);
    Uint32 t4   = SDL_MapRGB(scr->format, 216, 96, 74);
    Uint32 moon = SDL_MapRGB(scr->format, 240, 160, 96);
    Uint32 ruin = SDL_MapRGB(scr->format, 18, 11, 24);
    Uint32 fog  = SDL_MapRGB(scr->format, 70, 50, 85);
    Uint32 pale = SDL_MapRGB(scr->format, 230, 220, 200);

    Ball b[N];
    float px = W / 2.0f, base = 4.0f, score = 0;
    int dead = 0, i, running = 1, title = 1;
    for (i = 0; i < N; i++) respawn(&b[i], base);

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = 0;
            if (title) {
                if (e.type == SDL_JOYBUTTONDOWN ||
                    (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN)) title = 0;
            } else if (dead && (e.type == SDL_JOYBUTTONDOWN ||
                (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN))) {
                dead = 0; score = 0; base = 4.0f; px = W / 2.0f;
                for (i = 0; i < N; i++) respawn(&b[i], base);
            }
        }

        if (title) {
            int gy = H - 120;
            rect(scr, 0, 0, W, 220, t1);
            rect(scr, 0, 220, W, 160, t2);
            rect(scr, 0, 380, W, 130, t3);
            rect(scr, 0, 510, W, 120, t4);
            circle(scr, W / 2, 520, 170, t3);
            circle(scr, W / 2, 520, 120, moon);
            tower(scr, 60, 120, 280, gy, 1, ruin);
            tower(scr, 200, 70, 190, gy, 0, ruin);
            tower(scr, 520, 60, 150, gy, 1, ruin);
            tower(scr, 700, 70, 190, gy, 0, ruin);
            tower(scr, 890, 130, 320, gy, 1, ruin);
            tower(scr, 1050, 80, 210, gy, 0, ruin);
            tower(scr, 1140, 100, 250, gy, 1, ruin);
            rect(scr, 0, gy, W, H - gy, ruin);
            rect(scr, 0, gy - 30, W, 8, fog);
            rect(scr, 200, gy - 12, 900, 6, fog);
            rect(scr, 0, gy + 20, W, 6, fog);
            knight(scr, W / 2, gy + 6, 3, teal, dteal, gold, red);
            text(scr, "DON'T GO HOLLOW", W / 2 + 5, 75, 12, red);
            text(scr, "DON'T GO HOLLOW", W / 2, 70, 12, gold);
            if ((SDL_GetTicks() / 600) % 2 == 0)
                text(scr, "PRESS ANY BUTTON", W / 2, H - 70, 5, pale);
            SDL_Flip(scr);
            SDL_Delay(16);
            continue;
        }

        if (!dead) {
            
            float dir = 0;
            
        
            if (SDL_NumJoysticks() > 0) {
                SDL_Joystick *j = SDL_JoystickOpen(0);
                int a = SDL_JoystickGetAxis(j, 0);
                if (a > 8000 || a < -8000) dir += a / 32768.0f;
                if (SDL_JoystickNumHats(j) > 0) {
                    Uint8 h = SDL_JoystickGetHat(j, 0);
                    if (h & SDL_HAT_LEFT) dir -= 1;
                    if (h & SDL_HAT_RIGHT) dir += 1;
                }
            }
            px += dir * 9.0f;
            if (px < 30) px = 30;
            if (px > W - 30) px = W - 30;

            score += 1.0f / 60.0f;
            base = 4.0f + score / 12.0f;

            for (i = 0; i < N; i++) {
                b[i].y += b[i].s;
                if (b[i].y > H + 40) respawn(&b[i], base);
                float dx = b[i].x - px, dy = b[i].y - (H - 100);
                if (dx * dx + dy * dy < (b[i].r + 28) * (b[i].r + 28)) dead = 1;
            }
        }

        rect(scr, 0, 0, W, 200, sky1);
        rect(scr, 0, 200, W, 200, sky2);
        rect(scr, 0, 400, W, 320, sky3);
        circle(scr, W / 2, H - 150, 130, sun);
        rect(scr, 0, H - 80, W, 80, gnd);

        for (i = 0; i < N; i++) {
            circle(scr, (int)b[i].x, (int)b[i].y, b[i].r, fire);
            circle(scr, (int)b[i].x, (int)b[i].y, b[i].r / 2, core);
        }

        int x = (int)px, y = H - 80;
        rect(scr, x - 34, y - 70, 18, 60, red);
        rect(scr, x - 14, y - 60, 28, 60, teal);
        rect(scr, x - 2, y - 58, 4, 40, gold);
        rect(scr, x - 10, y - 90, 20, 24, gold);
        rect(scr, x - 14, y - 106, 6, 16, gold);
        rect(scr, x - 3, y - 112, 6, 22, gold);
        rect(scr, x + 8, y - 106, 6, 16, gold);

        rect(scr, 20, 20, (int)(score * 10), 12, gold);

        if (dead) rect(scr, 0, H / 2 - 40, W, 80, red);

        SDL_Flip(scr);
        SDL_Delay(16);
    }
    SDL_Quit();
    return 0;
}

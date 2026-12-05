// Tetris using C++ and graphics.h (WinBGIm)
// Controls: Left/Right (or A/D) move | Up (or W) rotate | Down (or S) soft drop
//           Space hard drop | P pause | R restart | ESC quit

#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int W = 10, H = 20;      // board size in cells
const int CELL = 30;           // cell size in pixels
const int OX = 30, OY = 20;    // board offset
const int WIN_W = 520, WIN_H = 660;

// 7 tetrominoes inside a 4x4 grid: I, O, T, S, Z, J, L
const int SHAPES[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}
};

int board[H][W];   // 0 = empty, 1..7 = locked piece colour index

struct Piece {
    int m[4][4];
    int x, y, type;
};

Piece cur;
int nextType;
int score, lines, level;
bool gameOver, paused;
int gfxPage = 0;

int pieceColor(int t) {
    switch (t) {
        case 0: return COLOR(0, 220, 255);    // I
        case 1: return COLOR(255, 220, 0);    // O
        case 2: return COLOR(180, 0, 220);    // T
        case 3: return COLOR(0, 200, 0);      // S
        case 4: return COLOR(230, 0, 0);      // Z
        case 5: return COLOR(0, 80, 255);     // J
        default: return COLOR(255, 140, 0);   // L
    }
}

bool collide(const Piece &p, int nx, int ny) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            if (!p.m[i][j]) continue;
            int x = nx + j, y = ny + i;
            if (x < 0 || x >= W || y >= H) return true;
            if (y >= 0 && board[y][x]) return true;
        }
    return false;
}

void spawn() {
    cur.type = nextType;
    nextType = rand() % 7;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur.m[i][j] = SHAPES[cur.type][i][j];
    cur.x = 3;
    cur.y = 0;
    if (collide(cur, cur.x, cur.y)) gameOver = true;
}

void resetGame() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++) board[i][j] = 0;
    score = lines = 0;
    level = 1;
    gameOver = paused = false;
    nextType = rand() % 7;
    spawn();
}

void rotatePiece() {
    if (cur.type == 1) return;  // O doesn't need rotating
    Piece r = cur;
    // rotate within the bounding box of the piece (3x3, or 4x4 for I)
    int n = (cur.type == 0) ? 4 : 3;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            r.m[j][n - 1 - i] = cur.m[i][j];
    // simple wall kicks
    int kicks[5] = {0, -1, 1, -2, 2};
    for (int k = 0; k < 5; k++) {
        if (!collide(r, cur.x + kicks[k], cur.y)) {
            r.x = cur.x + kicks[k];
            cur = r;
            return;
        }
    }
}

void clearLines() {
    int cleared = 0;
    for (int i = H - 1; i >= 0; i--) {
        bool full = true;
        for (int j = 0; j < W; j++)
            if (!board[i][j]) { full = false; break; }
        if (full) {
            cleared++;
            for (int k = i; k > 0; k--)
                for (int j = 0; j < W; j++) board[k][j] = board[k - 1][j];
            for (int j = 0; j < W; j++) board[0][j] = 0;
            i++;  // re-check this row
        }
    }
    if (cleared) {
        const int pts[5] = {0, 100, 300, 500, 800};
        score += pts[cleared] * level;
        lines += cleared;
        level = lines / 10 + 1;
    }
}

void lockPiece() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (cur.m[i][j]) {
                int y = cur.y + i, x = cur.x + j;
                if (y >= 0) board[y][x] = cur.type + 1;
            }
    clearLines();
    spawn();
}

bool moveDown() {
    if (!collide(cur, cur.x, cur.y + 1)) {
        cur.y++;
        return true;
    }
    lockPiece();
    return false;
}

void drawCell(int px, int py, int color) {
    setfillstyle(SOLID_FILL, color);
    bar(px + 1, py + 1, px + CELL - 1, py + CELL - 1);
    setcolor(WHITE);
    line(px + 1, py + 1, px + CELL - 2, py + 1);
    line(px + 1, py + 1, px + 1, py + CELL - 2);
}

void draw() {
    setactivepage(gfxPage);
    setbkcolor(BLACK);
    cleardevice();

    // board frame and grid
    setcolor(WHITE);
    rectangle(OX - 3, OY - 3, OX + W * CELL + 3, OY + H * CELL + 3);
    setcolor(COLOR(40, 40, 40));
    for (int i = 0; i <= H; i++) line(OX, OY + i * CELL, OX + W * CELL, OY + i * CELL);
    for (int j = 0; j <= W; j++) line(OX + j * CELL, OY, OX + j * CELL, OY + H * CELL);

    // locked blocks
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (board[i][j])
                drawCell(OX + j * CELL, OY + i * CELL, pieceColor(board[i][j] - 1));

    if (!gameOver) {
        // ghost piece
        int gy = cur.y;
        while (!collide(cur, cur.x, gy + 1)) gy++;
        setcolor(COLOR(120, 120, 120));
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (cur.m[i][j]) {
                    int px = OX + (cur.x + j) * CELL, py = OY + (gy + i) * CELL;
                    if (gy + i >= 0) rectangle(px + 2, py + 2, px + CELL - 2, py + CELL - 2);
                }
        // current piece
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (cur.m[i][j] && cur.y + i >= 0)
                    drawCell(OX + (cur.x + j) * CELL, OY + (cur.y + i) * CELL, pieceColor(cur.type));
    }

    // side panel
    int sx = OX + W * CELL + 30;
    char buf[64];
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(sx, OY, (char *)"TETRIS");
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

    outtextxy(sx, OY + 50, (char *)"NEXT");
    rectangle(sx, OY + 70, sx + 4 * 24 + 10, OY + 70 + 4 * 24 + 10);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (SHAPES[nextType][i][j]) {
                int px = sx + 5 + j * 24, py = OY + 75 + i * 24;
                setfillstyle(SOLID_FILL, pieceColor(nextType));
                bar(px + 1, py + 1, px + 23, py + 23);
            }

    sprintf(buf, "Score: %d", score);  outtextxy(sx, OY + 200, buf);
    sprintf(buf, "Lines: %d", lines);  outtextxy(sx, OY + 225, buf);
    sprintf(buf, "Level: %d", level);  outtextxy(sx, OY + 250, buf);

    outtextxy(sx, OY + 320, (char *)"Controls:");
    outtextxy(sx, OY + 345, (char *)"Left/Right : Move");
    outtextxy(sx, OY + 365, (char *)"Up         : Rotate");
    outtextxy(sx, OY + 385, (char *)"Down       : Soft drop");
    outtextxy(sx, OY + 405, (char *)"Space      : Hard drop");
    outtextxy(sx, OY + 425, (char *)"P : Pause  R : Restart");
    outtextxy(sx, OY + 445, (char *)"ESC : Quit");

    if (paused) {
        setcolor(YELLOW);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(OX + 70, OY + 280, (char *)"PAUSED");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    }
    if (gameOver) {
        setcolor(LIGHTRED);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
        outtextxy(OX + 30, OY + 260, (char *)"GAME OVER");
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        setcolor(WHITE);
        outtextxy(OX + 55, OY + 310, (char *)"Press R to restart");
    }

    setvisualpage(gfxPage);
    gfxPage = 1 - gfxPage;
}

int main() {
    srand((unsigned)time(NULL));
    initwindow(WIN_W, WIN_H, "Tetris");
    resetGame();

    clock_t last = clock();
    bool running = true;

    while (running) {
        // ---- input ----
        while (kbhit()) {
            int c = getch();
            if (c == 0 || c == 224) {          // extended key (arrows)
                c = getch();
                switch (c) {
                    case 75: c = 'a'; break;   // left
                    case 77: c = 'd'; break;   // right
                    case 72: c = 'w'; break;   // up
                    case 80: c = 's'; break;   // down
                }
            }
            if (c == 27) { running = false; break; }
            if (c == 'r' || c == 'R') { resetGame(); last = clock(); continue; }
            if (gameOver) continue;
            if (c == 'p' || c == 'P') { paused = !paused; continue; }
            if (paused) continue;

            switch (c) {
                case 'a': case 'A':
                    if (!collide(cur, cur.x - 1, cur.y)) cur.x--;
                    break;
                case 'd': case 'D':
                    if (!collide(cur, cur.x + 1, cur.y)) cur.x++;
                    break;
                case 'w': case 'W':
                    rotatePiece();
                    break;
                case 's': case 'S':
                    if (moveDown()) score += 1;
                    last = clock();
                    break;
                case ' ':
                    while (!collide(cur, cur.x, cur.y + 1)) { cur.y++; score += 2; }
                    lockPiece();
                    last = clock();
                    break;
            }
        }

        // ---- gravity ----
        if (!gameOver && !paused) {
            int speed = 600 - (level - 1) * 50;
            if (speed < 100) speed = 100;
            long elapsed = (long)((clock() - last) * 1000.0 / CLOCKS_PER_SEC);
            if (elapsed >= speed) {
                moveDown();
                last = clock();
            }
        }

        draw();
        delay(15);
    }

    closegraph();
    return 0;
}
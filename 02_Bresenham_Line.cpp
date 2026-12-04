#include <graphics.h>
#include <conio.h>
#include <stdlib.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1 = 100, y1 = 100, x2 = 400, y2 = 300;
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int p = 2 * dy - dx;
    int x = x1, y = y1;

    while (1) {
        putpixel(x, y, WHITE);
        if (x == x2 && y == y2) break;
        if (p < 0) {
            p = p + 2 * dy;
        } else {
            y = y + sy;
            p = p + 2 * (dy - dx);
        }
        x = x + sx;
    }

    outtextxy(100, 30, "Bresenham Line");
    getch();
    closegraph();
    return 0;
}

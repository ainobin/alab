#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int cx = 320, cy = 240, r = 100;
    int x = 0, y = r;
    int p = 1 - r;

    while (x <= y) {
        putpixel(cx + x, cy + y, WHITE);
        putpixel(cx - x, cy + y, WHITE);
        putpixel(cx + x, cy - y, WHITE);
        putpixel(cx - x, cy - y, WHITE);
        putpixel(cx + y, cy + x, WHITE);
        putpixel(cx - y, cy + x, WHITE);
        putpixel(cx + y, cy - x, WHITE);
        putpixel(cx - y, cy - x, WHITE);

        if (p < 0) {
            p = p + 2 * x + 3;
        } else {
            y = y - 1;
            p = p + 2 * (x - y) + 5;
        }
        x = x + 1;
    }

    outtextxy(100, 30, "Midpoint Circle");
    getch();
    closegraph();
    return 0;
}

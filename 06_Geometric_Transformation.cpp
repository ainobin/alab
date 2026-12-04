#include <graphics.h>
#include <conio.h>
#include <math.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x[3] = {100, 200, 150};
    int y[3] = {100, 100, 200};
    int i;
    float a = 30 * 3.1416 / 180;

    // Original
    setcolor(WHITE);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    // Translation
    int tx = 100, ty = 50;
    for (i = 0; i < 3; i++) {
        x[i] = x[i] + tx;
        y[i] = y[i] + ty;
    }
    setcolor(RED);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    // Rotation 30 degree about (250,200)
    for (i = 0; i < 3; i++) {
        int px = x[i] - 250, py = y[i] - 200;
        x[i] = 250 + px * cos(a) - py * sin(a);
        y[i] = 200 + px * sin(a) + py * cos(a);
    }
    setcolor(GREEN);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    // Scaling 1.5 about (250,200)
    for (i = 0; i < 3; i++) {
        x[i] = 250 + (x[i] - 250) * 1.5;
        y[i] = 200 + (y[i] - 200) * 1.5;
    }
    setcolor(YELLOW);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    outtextxy(50, 30, "WHITE=original RED=translate GREEN=rotate YELLOW=scale");
    getch();
    closegraph();
    return 0;
}

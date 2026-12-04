#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int ox[3] = {100, 200, 150};
    int oy[3] = {200, 200, 300};
    int x[3], y[3], i;
    float shx = 0.5, shy = 0.5;

    // Original
    setcolor(WHITE);
    for (i = 0; i < 3; i++) line(ox[i], oy[i], ox[(i + 1) % 3], oy[(i + 1) % 3]);

    // X-axis shear: x' = x + shx*y
    for (i = 0; i < 3; i++) {
        x[i] = ox[i] + shx * oy[i];
        y[i] = oy[i];
    }
    setcolor(RED);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    // Y-axis shear: y' = y + shy*x
    for (i = 0; i < 3; i++) {
        x[i] = ox[i];
        y[i] = oy[i] + shy * ox[i];
    }
    setcolor(GREEN);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    // Combined shear: x' = x + shx*y, y' = shy*x + y
    for (i = 0; i < 3; i++) {
        x[i] = ox[i] + shx * oy[i];
        y[i] = shy * ox[i] + oy[i];
    }
    setcolor(YELLOW);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[(i + 1) % 3], y[(i + 1) % 3]);

    outtextxy(50, 30, "WHITE=original RED=x-shear GREEN=y-shear YELLOW=combined");
    getch();
    closegraph();
    return 0;
}

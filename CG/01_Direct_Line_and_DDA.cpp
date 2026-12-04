#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1 = 100, y1 = 100, x2 = 400, y2 = 300;
    int x, y, i;

    // Direct line equation: y = m*x + c
    float m = (float)(y2 - y1) / (x2 - x1);
    float c = y1 - m * x1;
    for (x = x1; x <= x2; x++) {
        y = (int)(m * x + c);
        putpixel(x, y, RED);
    }

    // DDA algorithm
    int ax1 = 100, ay1 = 200, ax2 = 400, ay2 = 400;
    int dx = ax2 - ax1, dy = ay2 - ay1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float xinc = (float)dx / steps, yinc = (float)dy / steps;
    float fx = ax1, fy = ay1;
    for (i = 0; i <= steps; i++) {
        putpixel((int)fx, (int)fy, GREEN);
        fx += xinc;
        fy += yinc;
    }

    outtextxy(100, 30, "RED = Direct equation, GREEN = DDA");
    getch();
    closegraph();
    return 0;
}

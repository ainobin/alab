#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x[4] = {100, 200, 400, 500};
    int y[4] = {300, 100, 400, 200};
    int i;

    // Control polygon
    setcolor(RED);
    for (i = 0; i < 3; i++) line(x[i], y[i], x[i + 1], y[i + 1]);
    for (i = 0; i < 4; i++) circle(x[i], y[i], 3);

    // Bezier curve using blending functions
    setcolor(WHITE);
    for (float t = 0; t <= 1; t += 0.001) {
        float b0 = (1 - t) * (1 - t) * (1 - t);
        float b1 = 3 * (1 - t) * (1 - t) * t;
        float b2 = 3 * (1 - t) * t * t;
        float b3 = t * t * t;
        int px = b0 * x[0] + b1 * x[1] + b2 * x[2] + b3 * x[3];
        int py = b0 * y[0] + b1 * y[1] + b2 * y[2] + b3 * y[3];
        putpixel(px, py, WHITE);
    }

    outtextxy(100, 30, "Bezier Curve using Blending Functions");
    getch();
    closegraph();
    return 0;
}

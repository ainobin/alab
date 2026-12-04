#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x[6] = {100, 200, 150, 300, 400, 350};
    int y[6] = {300, 100, 400, 150, 350, 200};
    int i, seg;

    // Control polygon
    setcolor(RED);
    for (i = 0; i < 5; i++) line(x[i], y[i], x[i + 1], y[i + 1]);

    // Cubic B-spline using basis functions
    setcolor(WHITE);
    for (seg = 0; seg < 3; seg++) {
        for (float t = 0; t <= 1; t += 0.005) {
            float b0 = (1 - t) * (1 - t) * (1 - t) / 6;
            float b1 = (3 * t * t * t - 6 * t * t + 4) / 6;
            float b2 = (-3 * t * t * t + 3 * t * t + 3 * t + 1) / 6;
            float b3 = t * t * t / 6;
            int px = b0 * x[seg] + b1 * x[seg + 1] + b2 * x[seg + 2] + b3 * x[seg + 3];
            int py = b0 * y[seg] + b1 * y[seg + 1] + b2 * y[seg + 2] + b3 * y[seg + 3];
            putpixel(px, py, WHITE);
        }
    }

    outtextxy(100, 30, "Cubic B-Spline using Basis Functions");
    getch();
    closegraph();
    return 0;
}

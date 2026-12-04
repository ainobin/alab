#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // Quadratic surface: z = (x*x + y*y) / 60  (paraboloid)
    for (int x = -50; x <= 50; x++) {
        for (int y = -50; y <= 50; y++) {
            float z = (x * x + y * y) / 60.0;
            int sx = 320 + (x - y);
            int sy = 240 + (x + y) / 2 - (int)z;
            if (sx >= 0 && sx < 640 && sy >= 0 && sy < 480)
                putpixel(sx, sy, WHITE);
        }
    }

    outtextxy(100, 30, "Quadratic surface: z = (x^2 + y^2) / 60");
    getch();
    closegraph();
    return 0;
}

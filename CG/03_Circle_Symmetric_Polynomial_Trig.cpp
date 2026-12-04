#include <graphics.h>
#include <conio.h>
#include <math.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int r = 80, x, y;
    float a;

    // 1) Symmetric point method
    int c1x = 150, c1y = 240;
    for (x = 0; x <= r / 1.414; x++) {
        y = (int)sqrt(r * r - x * x);
        putpixel(c1x + x, c1y + y, RED);
        putpixel(c1x - x, c1y + y, RED);
        putpixel(c1x + x, c1y - y, RED);
        putpixel(c1x - x, c1y - y, RED);
        putpixel(c1x + y, c1y + x, RED);
        putpixel(c1x - y, c1y + x, RED);
        putpixel(c1x + y, c1y - x, RED);
        putpixel(c1x - y, c1y - x, RED);
    }

    // 2) Second order polynomial: y = sqrt(r*r - x*x)
    int c2x = 320, c2y = 240;
    for (x = -r; x <= r; x++) {
        y = (int)sqrt(r * r - x * x);
        putpixel(c2x + x, c2y + y, GREEN);
        putpixel(c2x + x, c2y - y, GREEN);
    }

    // 3) Trigonometric method
    int c3x = 490, c3y = 240;
    for (a = 0; a <= 6.2832; a += 0.005) {
        x = (int)(r * cos(a));
        y = (int)(r * sin(a));
        putpixel(c3x + x, c3y + y, YELLOW);
    }

    outtextxy(100, 30, "RED = symmetric, GREEN = polynomial, YELLOW = trig");
    getch();
    closegraph();
    return 0;
}


#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    int xmin = 100, ymin = 100, xmax = 300, ymax = 300;
    int sx1[1000], sy1[1000], sx2[1000], sy2[1000], sd[1000];
    int top = 0;
    int ax, ay, bx, by, d;
    int a, b, mx, my;

    initgraph(&gd, &gm, "");

    rectangle(xmin, ymin, xmax, ymax);

    setcolor(RED);
    line(50, 50, 400, 250);

    sx1[top] = 50;
    sy1[top] = 50;
    sx2[top] = 400;
    sy2[top] = 250;
    sd[top] = 0;
    top++;

    setcolor(GREEN);

    while (top > 0) {
        top--;

        ax = sx1[top];
        ay = sy1[top];
        bx = sx2[top];
        by = sy2[top];
        d = sd[top];

        a = 0;
        b = 0;

        if (ax < xmin) a |= 1;
        else if (ax > xmax) a |= 2;

        if (ay < ymin) a |= 4;
        else if (ay > ymax) a |= 8;

        if (bx < xmin) b |= 1;
        else if (bx > xmax) b |= 2;

        if (by < ymin) b |= 4;
        else if (by > ymax) b |= 8;

        if ((a | b) == 0) {
            line(ax, ay, bx, by);
        }
        else if ((a & b) == 0) {
            mx = (ax + bx) / 2;
            my = (ay + by) / 2;

            if (d < 8) {
                sx1[top] = ax;
                sy1[top] = ay;
                sx2[top] = mx;
                sy2[top] = my;
                sd[top] = d + 1;
                top++;

                sx1[top] = mx;
                sy1[top] = my;
                sx2[top] = bx;
                sy2[top] = by;
                sd[top] = d + 1;
                top++;
            }
            else if (mx >= xmin && mx <= xmax &&
                     my >= ymin && my <= ymax) {
                putpixel(mx, my, GREEN);
            }
        }
    }

    outtextxy(50, 30, "Midpoint Subdivision Line Clipping");

    getch();
    closegraph();

    return 0;
}

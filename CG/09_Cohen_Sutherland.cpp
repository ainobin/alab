#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int xmin = 100, ymin = 100, xmax = 300, ymax = 300;
    int x1 = 50, y1 = 50, x2 = 400, y2 = 250;
    int c1, c2, c, accept = 0;

    rectangle(xmin, ymin, xmax, ymax);
    setcolor(RED);
    line(x1, y1, x2, y2);

    while (1) {
        c1 = 0; c2 = 0;
        if (x1 < xmin) c1 |= 1; else if (x1 > xmax) c1 |= 2;
        if (y1 < ymin) c1 |= 4; else if (y1 > ymax) c1 |= 8;
        if (x2 < xmin) c2 |= 1; else if (x2 > xmax) c2 |= 2;
        if (y2 < ymin) c2 |= 4; else if (y2 > ymax) c2 |= 8;

        if ((c1 | c2) == 0) { accept = 1; break; }
        if (c1 & c2) break;

        c = c1 ? c1 : c2;
        int x, y;
        if (c & 8) { x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1); y = ymax; }
        else if (c & 4) { x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1); y = ymin; }
        else if (c & 2) { y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1); x = xmax; }
        else { y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1); x = xmin; }

        if (c == c1) { x1 = x; y1 = y; } else { x2 = x; y2 = y; }
    }

    if (accept) {
        setcolor(GREEN);
        line(x1, y1, x2, y2);
    }

    outtextxy(100, 30, "RED = original, GREEN = clipped");
    getch();
    closegraph();
    return 0;
}

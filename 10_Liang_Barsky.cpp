#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int xmin = 100, ymin = 100, xmax = 300, ymax = 300;
    int x1 = 50, y1 = 50, x2 = 400, y2 = 250;
    int ox1 = x1, oy1 = y1, ox2 = x2, oy2 = y2;

    rectangle(xmin, ymin, xmax, ymax);
    setcolor(RED);
    line(x1, y1, x2, y2);

    float p[4], q[4], u1 = 0, u2 = 1;
    p[0] = -(x2 - x1); q[0] = x1 - xmin;
    p[1] = x2 - x1;    q[1] = xmax - x1;
    p[2] = -(y2 - y1); q[2] = y1 - ymin;
    p[3] = y2 - y1;    q[3] = ymax - y1;

    int i, ok = 1;
    for (i = 0; i < 4; i++) {
        if (p[i] == 0) {
            if (q[i] < 0) ok = 0;
        } else {
            float r = q[i] / p[i];
            if (p[i] < 0) {
                if (r > u2) ok = 0;
                else if (r > u1) u1 = r;
            } else {
                if (r < u1) ok = 0;
                else if (r < u2) u2 = r;
            }
        }
    }

    if (ok) {
        setcolor(GREEN);
        line((int)(ox1 + u1 * (ox2 - ox1)), (int)(oy1 + u1 * (oy2 - oy1)),
             (int)(ox1 + u2 * (ox2 - ox1)), (int)(oy1 + u2 * (oy2 - oy1)));
    }

    outtextxy(100, 30, "RED = original, GREEN = clipped");
    getch();
    closegraph();
    return 0;
}

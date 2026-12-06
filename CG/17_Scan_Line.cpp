
#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    int px[5] = {100, 300, 400, 250, 100};
    int py[5] = {100, 80, 250, 400, 350};
    int n = 5, i, y, a, b, x, t;
    int xs[10], c;
    int ax, ay, bx, by;

    initgraph(&gd, &gm, "");

    setcolor(WHITE);

    for (i = 0; i < n; i++)
        line(px[i], py[i], px[(i + 1) % n], py[(i + 1) % n]);

    for (y = 0; y < 480; y++) {
        c = 0;

        for (i = 0; i < n; i++) {
            ax = px[i];
            ay = py[i];
            bx = px[(i + 1) % n];
            by = py[(i + 1) % n];

            if ((ay <= y && by > y) || (by <= y && ay > y)) {
                xs[c] = ax + (y - ay) * (bx - ax) / (by - ay);
                c++;
            }
        }

        for (a = 0; a < c; a++) {
            for (b = a + 1; b < c; b++) {
                if (xs[a] > xs[b]) {
                    t = xs[a];
                    xs[a] = xs[b];
                    xs[b] = t;
                }
            }
        }

        for (a = 0; a + 1 < c; a += 2) {
            for (x = xs[a]; x < xs[a + 1]; x++) {
                putpixel(x, y, GREEN);
            }
        }
    }

    outtextxy(50, 30, "Scan Line Polygon Fill");

    getch();
    closegraph();

    return 0;
}

#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int px[5] = {100, 300, 400, 250, 100};
    int py[5] = {100, 80, 250, 400, 350};
    int n = 5, i, y;

    setcolor(WHITE);
    for (i = 0; i < n; i++) line(px[i], py[i], px[(i + 1) % n], py[(i + 1) % n]);

    for (y = 0; y < 480; y++) {
        int xs[10], c = 0;
        for (i = 0; i < n; i++) {
            int ax = px[i], ay = py[i], bx = px[(i + 1) % n], by = py[(i + 1) % n];
            if ((ay <= y && by > y) || (by <= y && ay > y)) {
                xs[c] = ax + (y - ay) * (bx - ax) / (by - ay);
                c++;
            }
        }
        for (int a = 0; a < c; a++)
            for (int b = a + 1; b < c; b++)
                if (xs[a] > xs[b]) { int t = xs[a]; xs[a] = xs[b]; xs[b] = t; }

        for (int a = 0; a + 1 < c; a += 2)
            for (int x = xs[a]; x < xs[a + 1]; x++)
                putpixel(x, y, GREEN);
    }

    outtextxy(50, 30, "Scan Line Polygon Fill");
    getch();
    closegraph();
    return 0;
}

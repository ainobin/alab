#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    static int zb[640][480];
    int i, j, k;
    for (i = 0; i < 640; i++)
        for (j = 0; j < 480; j++)
            zb[i][j] = 9999;

    int tri[2][3][2] = {
        {{100, 100}, {400, 150}, {200, 400}},
        {{300, 100}, {500, 300}, {150, 300}}
    };
    int zval[2] = {2, 4};
    int col[2] = {RED, BLUE};

    for (k = 0; k < 2; k++) {
        int minx = 640, miny = 480, maxx = 0, maxy = 0;
        for (i = 0; i < 3; i++) {
            if (tri[k][i][0] < minx) minx = tri[k][i][0];
            if (tri[k][i][0] > maxx) maxx = tri[k][i][0];
            if (tri[k][i][1] < miny) miny = tri[k][i][1];
            if (tri[k][i][1] > maxy) maxy = tri[k][i][1];
        }
        int x1 = tri[k][0][0], y1 = tri[k][0][1];
        int x2 = tri[k][1][0], y2 = tri[k][1][1];
        int x3 = tri[k][2][0], y3 = tri[k][2][1];

        for (int x = minx; x <= maxx; x++) {
            for (int y = miny; y <= maxy; y++) {
                int d1 = (x - x2) * (y3 - y2) - (y - y2) * (x3 - x2);
                int d2 = (x - x3) * (y1 - y3) - (y - y3) * (x1 - x3);
                int d3 = (x - x1) * (y2 - y1) - (y - y1) * (x2 - x1);
                if ((d1 >= 0 && d2 >= 0 && d3 >= 0) || (d1 <= 0 && d2 <= 0 && d3 <= 0)) {
                    int z = zval[k] + (x + y) / 500;
                    if (z < zb[x][y]) {
                        zb[x][y] = z;
                        putpixel(x, y, col[k]);
                    }
                }
            }
        }
    }

    outtextxy(50, 30, "Z-buffer: RED z=2 (near), BLUE z=4 (far)");
    getch();
    closegraph();
    return 0;
}

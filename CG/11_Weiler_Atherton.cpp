#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int xmin = 150, ymin = 150, xmax = 350, ymax = 350;
    int px[50] = {50, 300, 120}, py[50] = {100, 300, 450}, n = 3;
    int qx[50], qy[50], e[50], m = 0, i, j;
    int a, b;

    // Step 1: insert intersection points into subject polygon
    for (i = 0; i < n; i++) {
        int ax = px[i], ay = py[i], bx = px[(i + 1) % n], by = py[(i + 1) % n];
        qx[m] = ax; qy[m] = ay; e[m] = -1; m++;

        float t[4]; int te[4], c = 0;
        if (by != ay) {
            float tt = (float)(ymin - ay) / (by - ay);
            float xx = ax + tt * (bx - ax);
            if (tt > 0 && tt < 1 && xx > xmin && xx < xmax) { t[c] = tt; te[c] = 0; c++; }
            tt = (float)(ymax - ay) / (by - ay);
            xx = ax + tt * (bx - ax);
            if (tt > 0 && tt < 1 && xx > xmin && xx < xmax) { t[c] = tt; te[c] = 2; c++; }
        }
        if (bx != ax) {
            float tt = (float)(xmin - ax) / (bx - ax);
            float yy = ay + tt * (by - ay);
            if (tt > 0 && tt < 1 && yy > ymin && yy < ymax) { t[c] = tt; te[c] = 3; c++; }
            tt = (float)(xmax - ax) / (bx - ax);
            yy = ay + tt * (by - ay);
            if (tt > 0 && tt < 1 && yy > ymin && yy < ymax) { t[c] = tt; te[c] = 1; c++; }
        }
        for (a = 0; a < c; a++)
            for (b = a + 1; b < c; b++)
                if (t[a] > t[b]) {
                    float tmp = t[a]; t[a] = t[b]; t[b] = tmp;
                    int tmpe = te[a]; te[a] = te[b]; te[b] = tmpe;
                }
        for (a = 0; a < c; a++) {
            qx[m] = (int)(ax + t[a] * (bx - ax));
            qy[m] = (int)(ay + t[a] * (by - ay));
            e[m] = te[a]; m++;
        }
    }

    // Step 2: mark inside / outside
    int in[50];
    for (i = 0; i < m; i++)
        in[i] = (qx[i] > xmin && qx[i] < xmax && qy[i] > ymin && qy[i] < ymax);

    // Step 3: walk from entering point to exiting point
    int ox[50], oy[50], o = 0;
    int start = -1;
    for (i = 0; i < m; i++) {
        int pr = (i - 1 + m) % m, nx = (i + 1) % m;
        if (e[i] >= 0 && !in[pr] && in[nx]) { start = i; break; }
    }

    if (start == -1) {
        int allin = 1;
        for (i = 0; i < m; i++) if (!in[i]) allin = 0;
        if (allin) {
            for (i = 0; i < m; i++) { ox[i] = qx[i]; oy[i] = qy[i]; }
            o = m;
        }
    } else {
        i = start;
        do {
            ox[o] = qx[i]; oy[o] = qy[i]; o++;
            do { i = (i + 1) % m; ox[o] = qx[i]; oy[o] = qy[i]; o++; } while (in[i]);

            j = (i + 1) % m;
            while (!(e[j] >= 0 && !in[(j - 1 + m) % m] && in[(j + 1) % m])) j = (j + 1) % m;

            int W = xmax - xmin, H = ymax - ymin, P = 2 * (W + H);
            int p1, p2;
            if (e[i] == 0) p1 = qx[i] - xmin;
            else if (e[i] == 1) p1 = W + (qy[i] - ymin);
            else if (e[i] == 2) p1 = W + H + (xmax - qx[i]);
            else p1 = 2 * W + H + (ymax - qy[i]);
            if (e[j] == 0) p2 = qx[j] - xmin;
            else if (e[j] == 1) p2 = W + (qy[j] - ymin);
            else if (e[j] == 2) p2 = W + H + (xmax - qx[j]);
            else p2 = 2 * W + H + (ymax - qy[j]);

            int p = p1;
            while (p != p2) {
                p = (p + 1) % P;
                if (p == 0) { ox[o] = xmin; oy[o] = ymin; o++; }
                else if (p == W) { ox[o] = xmax; oy[o] = ymin; o++; }
                else if (p == W + H) { ox[o] = xmax; oy[o] = ymax; o++; }
                else if (p == 2 * W + H) { ox[o] = xmin; oy[o] = ymax; o++; }
            }
            i = j;
        } while (i != start);
    }

    // Draw window, original polygon, clipped polygon
    rectangle(xmin, ymin, xmax, ymax);
    setcolor(RED);
    for (i = 0; i < n; i++) line(px[i], py[i], px[(i + 1) % n], py[(i + 1) % n]);

    setcolor(GREEN);
    if (o > 1)
        for (i = 0; i < o; i++) line(ox[i], oy[i], ox[(i + 1) % o], oy[(i + 1) % o]);

    outtextxy(50, 30, "RED = original, GREEN = clipped (Weiler-Atherton)");
    getch();
    closegraph();
    return 0;
}

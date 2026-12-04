#include <graphics.h>
#include <conio.h>

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int xmin = 150, ymin = 150, xmax = 350, ymax = 350;
    int tx[3] = {50, 300, 120}, ty[3] = {100, 300, 450};
    int px[50], py[50], ox[50], oy[50];
    int n = 3, on, i;

    for (i = 0; i < n; i++) { px[i] = tx[i]; py[i] = ty[i]; }

    // Clip against left, right, top, bottom
    for (int edge = 0; edge < 4; edge++) {
        on = 0;
        for (i = 0; i < n; i++) {
            int ax = px[i], ay = py[i], bx = px[(i + 1) % n], by = py[(i + 1) % n];
            int ain, bin;
            if (edge == 0) { ain = ax >= xmin; bin = bx >= xmin; }
            else if (edge == 1) { ain = ax <= xmax; bin = bx <= xmax; }
            else if (edge == 2) { ain = ay >= ymin; bin = by >= ymin; }
            else { ain = ay <= ymax; bin = by <= ymax; }

            if (ain) { ox[on] = ax; oy[on] = ay; on++; }
            if (ain != bin) {
                if (edge == 0) { ox[on] = xmin; oy[on] = ay + (by - ay) * (xmin - ax) / (bx - ax); }
                else if (edge == 1) { ox[on] = xmax; oy[on] = ay + (by - ay) * (xmax - ax) / (bx - ax); }
                else if (edge == 2) { ox[on] = ax + (bx - ax) * (ymin - ay) / (by - ay); oy[on] = ymin; }
                else { ox[on] = ax + (bx - ax) * (ymax - ay) / (by - ay); oy[on] = ymax; }
                on++;
            }
        }
        for (i = 0; i < on; i++) { px[i] = ox[i]; py[i] = oy[i]; }
        n = on;
    }

    rectangle(xmin, ymin, xmax, ymax);
    setcolor(RED);
    for (i = 0; i < 3; i++) line(tx[i], ty[i], tx[(i + 1) % 3], ty[(i + 1) % 3]);

    setcolor(GREEN);
    for (i = 0; i < n; i++) line(px[i], py[i], px[(i + 1) % n], py[(i + 1) % n]);

    outtextxy(50, 30, "RED = original, GREEN = clipped (Sutherland-Hodgman)");
    getch();
    closegraph();
    return 0;
}

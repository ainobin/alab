
#include <bits/stdc++.h>
#include <graphics.h>
using namespace std;

const int W = 900, H = 700;

struct Edge {
    int ymax;
    double x;
    double dx;
};

int main() {
    int n, x[20], y[20];

    cout << "Enter number of polygon vertices: ";
    cin >> n;

    if (n < 3 || n > 20) {
        cout << "Enter vertices between 3 and 20.";
        return 0;
    }

    cout << "Enter vertices (x y):\n";

    for (int i = 0; i < n; i++)
        cin >> x[i] >> y[i];

    // Build Edge Table
    vector<Edge> ET[H];

    int minY = H, maxY = 0;

    for (int i = 0; i < n; i++) {

        int j = (i + 1) % n;

        int x1 = 450 + x[i];
        int y1 = 350 - y[i];

        int x2 = 450 + x[j];
        int y2 = 350 - y[j];

        if (y1 == y2)
            continue;

        if (y1 > y2) {
            swap(x1, x2);
            swap(y1, y2);
        }

        if (y1 < 0 || y2 >= H)
            continue;

        Edge e;

        e.ymax = y2;
        e.x = x1;
        e.dx = (double)(x2 - x1) / (y2 - y1);

        ET[y1].push_back(e);

        minY = min(minY, y1);
        maxY = max(maxY, y2);
    }

    initwindow(W, H, "Scan Line Polygon Filling");

    // Draw coordinate axes
    setcolor(DARKGRAY);
    line(0, 350, 900, 350);
    line(450, 0, 450, 700);

    // Active Edge Table
    vector<Edge> AET;

    // Scan line filling
    for (int py = minY; py < maxY; py++) {

        // Add edges from ET to AET
        for (Edge e : ET[py])
            AET.push_back(e);

        // Remove expired edges
        AET.erase(
            remove_if(AET.begin(), AET.end(),
                [py](Edge e) {
                    return py >= e.ymax;
                }),
            AET.end()
        );

        // Sort AET by X intersection
        sort(AET.begin(), AET.end(),
            [](Edge a, Edge b) {
                return a.x < b.x;
            }
        );

        // Fill between intersection pairs
        setcolor(LIGHTBLUE);

        for (int i = 0; i + 1 < AET.size(); i += 2) {

            int x1 = (int)ceil(AET[i].x);
            int x2 = (int)floor(AET[i + 1].x);

            for (int px = x1; px <= x2; px++)
                putpixel(px, py, LIGHTBLUE);
        }

        // Update X intersection for next scan line
        for (Edge &e : AET)
            e.x += e.dx;
    }

    // Draw polygon boundary
    setcolor(WHITE);

    for (int i = 0; i < n; i++) {

        int j = (i + 1) % n;

        line(
            450 + x[i], 350 - y[i],
            450 + x[j], 350 - y[j]
        );
    }

    cout << "\nScan Line Polygon Filling Completed.";

    getch();
    closegraph();

    return 0;
}

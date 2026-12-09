
#include <iostream>
#include <vector>
#include <cmath>
#include <graphics.h>
#include <conio.h>
using namespace std;

const int W = 900, H = 700;

struct Point {
    double x, y;
};

int sx(double x) {
    return 450 + lround(x);
}

int sy(double y) {
    return 350 - lround(y);
}

// Check whether a point is inside a clipping boundary
bool inside(Point p, int edge, double value) {
    switch (edge) {
        case 0: return p.x >= value; // Left
        case 1: return p.x <= value; // Right
        case 2: return p.y >= value; // Bottom
        case 3: return p.y <= value; // Top
    }
    return false;
}

// Calculate intersection with clipping boundary
Point intersection(Point a, Point b, int edge,
                    double value) {
    Point p;

    if (edge == 0 || edge == 1) {
        p.x = value;
        p.y = a.y + (b.y - a.y) *
              (value - a.x) / (b.x - a.x);
    }
    else {
        p.y = value;
        p.x = a.x + (b.x - a.x) *
              (value - a.y) / (b.y - a.y);
    }

    return p;
}

// Sutherland-Hodgman clipping
vector<Point> clipPolygon(vector<Point> poly,
                          int edge, double value) {

    vector<Point> output;

    if (poly.empty())
        return output;

    int n = poly.size();

    for (int i = 0; i < n; i++) {
        Point current = poly[i];
        Point next = poly[(i + 1) % n];

        bool in1 = inside(current, edge, value);
        bool in2 = inside(next, edge, value);

        if (in1 && in2) {
            // Both points inside
            output.push_back(next);
        }
        else if (in1 && !in2) {
            // Leaving the clipping window
            output.push_back(
                intersection(current, next, edge, value)
            );
        }
        else if (!in1 && in2) {
            // Entering the clipping window
            output.push_back(
                intersection(current, next, edge, value)
            );
            output.push_back(next);
        }
    }

    return output;
}

// Display polygon vertices
void display(vector<Point> poly, string stage) {
    cout << "\n" << stage << ":\n";

    if (poly.empty()) {
        cout << "No vertices (polygon is completely clipped).\n";
        return;
    }

    for (int i = 0; i < poly.size(); i++) {
        cout << "(" << poly[i].x
             << ", " << poly[i].y << ")\n";
    }
}

// Draw polygon
void drawPolygon(vector<Point> poly, int color) {
    if (poly.size() < 2)
        return;

    setcolor(color);

    for (int i = 0; i < poly.size(); i++) {
        int j = (i + 1) % poly.size();

        line(sx(poly[i].x), sy(poly[i].y),
             sx(poly[j].x), sy(poly[j].y));
    }
}

int main() {
    int n;

    cout << "Enter number of polygon vertices: ";
    cin >> n;

    if (n < 3) {
        cout << "Invalid polygon!";
        return 0;
    }

    vector<Point> poly(n);

    cout << "Enter polygon vertices (x y):\n";

    for (int i = 0; i < n; i++) {
        cin >> poly[i].x >> poly[i].y;
    }

    double xmin, ymin, xmax, ymax;

    cout << "\nEnter clipping window (xmin ymin xmax ymax): ";
    cin >> xmin >> ymin >> xmax >> ymax;

    if (xmin >= xmax || ymin >= ymax) {
        cout << "Invalid clipping window!";
        return 0;
    }

    // Display original polygon
    display(poly, "Original Polygon");

    // Stage 1: Left clipping
    poly = clipPolygon(poly, 0, xmin);
    display(poly, "After Left Edge Clipping");

    // Stage 2: Right clipping
    poly = clipPolygon(poly, 1, xmax);
    display(poly, "After Right Edge Clipping");

    // Stage 3: Bottom clipping
    poly = clipPolygon(poly, 2, ymin);
    display(poly, "After Bottom Edge Clipping");

    // Stage 4: Top clipping
    poly = clipPolygon(poly, 3, ymax);
    display(poly, "After Top Edge Clipping");

    cout << "\nFinal Clipped Polygon:";
    cout << "\nNumber of vertices: " << poly.size() << endl;

    // Graphics window
    initwindow(W, H, "Sutherland-Hodgman Clipping");

    // Coordinate axes
    setcolor(DARKGRAY);
    line(0, 350, 900, 350);
    line(450, 0, 450, 700);

    // Clipping rectangle
    setcolor(WHITE);
    rectangle(sx(xmin), sy(ymax),
              sx(xmax), sy(ymin));

    // Original polygon
    drawPolygon(poly.size() >= 3 ? poly : vector<Point>(), YELLOW);

    // Final clipped polygon
    drawPolygon(poly, GREEN);

    getch();
    closegraph();

    return 0;
}

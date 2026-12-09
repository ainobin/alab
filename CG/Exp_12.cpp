
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <graphics.h>
#include <conio.h>

using namespace std;

const int W = 900, H = 700;
const double EPS = 1e-8;

struct Point {
    double x, y;
};

struct Node {
    Point p;
    int pair;
    bool intersection;
    bool entry;
    bool visited;
};

int sx(double x) {
    return 450 + lround(x);
}

int sy(double y) {
    return 350 - lround(y);
}

// Calculate polygon signed area
double area(vector<Point> p) {
    double a = 0;

    for (int i = 0; i < p.size(); i++) {
        int j = (i + 1) % p.size();

        a += p[i].x * p[j].y -
             p[j].x * p[i].y;
    }

    return a / 2;
}

// Check whether point is inside rectangle
bool inside(Point p, double xmin, double ymin,
            double xmax, double ymax) {

    return p.x >= xmin - EPS &&
           p.x <= xmax + EPS &&
           p.y >= ymin - EPS &&
           p.y <= ymax + EPS;
}

// Print intersection type
void printIntersection(Point p, bool entry, int id) {
    cout << "Intersection " << id << ": ("
         << p.x << ", " << p.y << ") - "
         << (entry ? "ENTERING" : "LEAVING")
         << endl;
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

    cout << "Enter clipping window "
         << "(xmin ymin xmax ymax): ";

    cin >> xmin >> ymin >> xmax >> ymax;

    if (xmin >= xmax || ymin >= ymax) {
        cout << "Invalid clipping window!";
        return 0;
    }

    // Ensure counterclockwise polygon orientation
    if (area(poly) < 0)
        reverse(poly.begin(), poly.end());

    // Rectangle vertices in counterclockwise order
    Point rect[4] = {
        {xmin, ymin},
        {xmax, ymin},
        {xmax, ymax},
        {xmin, ymax}
    };

    vector<Node> subject, clip;

    // Store intersections on each edge
    vector<vector<pair<double, Node>>> sp(n), cp(4);

    vector<Point> intersections;

    int id = 0;

    cout << "\nFinding intersection points...\n";

    // Find polygon-rectangle intersections
    for (int i = 0; i < n; i++) {

        Point a = poly[i];
        Point b = poly[(i + 1) % n];

        for (int j = 0; j < 4; j++) {

            Point c = rect[j];
            Point d = rect[(j + 1) % 4];

            double dx = b.x - a.x;
            double dy = b.y - a.y;

            double ex = d.x - c.x;
            double ey = d.y - c.y;

            double den = dx * ey - dy * ex;

            if (fabs(den) < EPS)
                continue;

            double t = ((c.x - a.x) * ey -
                        (c.y - a.y) * ex) / den;

            double u = ((c.x - a.x) * dy -
                        (c.y - a.y) * dx) / den;

            if (t > EPS && t < 1 - EPS &&
                u > EPS && u < 1 - EPS) {

                Point p = {
                    a.x + t * dx,
                    a.y + t * dy
                };

                // Determine whether the polygon
                // enters or leaves the rectangle
                double dt = min(1e-5, (1.0 - t) / 2);

                Point next = {
                    a.x + (t + dt) * dx,
                    a.y + (t + dt) * dy
                };

                bool entry = inside(
                    next, xmin, ymin, xmax, ymax
                );

                Node s = {p, id, true, entry, false};
                Node r = {p, id, true, entry, false};

                sp[i].push_back({t, s});

                cp[j].push_back({u, r});

                intersections.push_back(p);

                printIntersection(p, entry, id);

                id++;
            }
        }
    }

    // Arrange subject polygon nodes
    for (int i = 0; i < n; i++) {

        subject.push_back({
            poly[i], -1, false, false, false
        });

        sort(sp[i].begin(), sp[i].end(),
             [](auto a, auto b) {
                 return a.first < b.first;
             });

        for (auto p : sp[i])
            subject.push_back(p.second);
    }

    // Arrange clipping rectangle nodes
    for (int i = 0; i < 4; i++) {

        clip.push_back({
            rect[i], -1, false, false, false
        });

        sort(cp[i].begin(), cp[i].end(),
             [](auto a, auto b) {
                 return a.first < b.first;
             });

        for (auto p : cp[i])
            clip.push_back(p.second);
    }

    vector<vector<Point>> results;

    // Handle case without intersections
    if (id == 0) {

        if (inside(poly[0], xmin, ymin, xmax, ymax)) {
            results.push_back(poly);
        }
        else {
            // Test rectangle center against polygon
            Point center = {
                (xmin + xmax) / 2,
                (ymin + ymax) / 2
            };

            bool in = false;

            for (int i = 0, j = n - 1;
                 i < n; j = i++) {

                if ((poly[i].y > center.y) !=
                    (poly[j].y > center.y)) {

                    double x =
                        (poly[j].x - poly[i].x) *
                        (center.y - poly[i].y) /
                        (poly[j].y - poly[i].y) +
                        poly[i].x;

                    if (center.x < x)
                        in = !in;
                }
            }

            if (in)
                results.push_back(
                    vector<Point>(rect, rect + 4)
                );
        }
    }
    else {

        // Connect matching intersection nodes
        for (int i = 0; i < subject.size(); i++) {

            if (!subject[i].intersection)
                continue;

            for (int j = 0; j < clip.size(); j++) {

                if (clip[j].intersection &&
                    subject[i].pair == clip[j].pair) {

                    subject[i].pair = j;
                    clip[j].pair = i;

                    break;
                }
            }
        }

        // Traverse polygon and rectangle boundaries
        for (int start = 0;
             start < subject.size(); start++) {

            if (!subject[start].intersection ||
                !subject[start].entry ||
                subject[start].visited)
                continue;

            vector<Point> result;

            int index = start;
            bool onSubject = true;

            for (int step = 0;
                 step < 4 * (subject.size() + clip.size());
                 step++) {

                vector<Node>& list =
                    onSubject ? subject : clip;

                index = (index + 1) % list.size();

                Node& node = list[index];

                result.push_back(node.p);

                if (node.intersection) {

                    if (onSubject && !node.entry) {

                        node.visited = true;

                        index = node.pair;

                        clip[index].visited = true;

                        onSubject = false;
                    }

                    else if (!onSubject && node.entry) {

                        node.visited = true;

                        index = node.pair;

                        subject[index].visited = true;

                        onSubject = true;

                        if (index == start)
                            break;
                    }
                }
            }

            if (result.size() >= 3)
                results.push_back(result);
        }
    }

    // Display final clipped polygons
    cout << "\n================================\n";
    cout << "NUMBER OF CLIPPED POLYGONS: "
         << results.size() << endl;
    cout << "================================\n";

    for (int i = 0; i < results.size(); i++) {

        cout << "\nClipped Polygon " << i + 1 << ":\n";

        for (Point p : results[i]) {
            cout << "(" << p.x << ", "
                 << p.y << ")\n";
        }
    }

    cout << "\nTotal intersection points: "
         << intersections.size() << endl;

    // Graphics window
    initwindow(W, H, "Weiler-Atherton Clipping");

    // Coordinate axes
    setcolor(DARKGRAY);

    line(0, 350, 900, 350);
    line(450, 0, 450, 700);

    // Draw clipping rectangle
    setcolor(WHITE);

    rectangle(
        sx(xmin), sy(ymax),
        sx(xmax), sy(ymin)
    );

    // Draw original polygon
    setcolor(LIGHTGRAY);

    for (int i = 0; i < n; i++) {

        line(
            sx(poly[i].x),
            sy(poly[i].y),
            sx(poly[(i + 1) % n].x),
            sy(poly[(i + 1) % n].y)
        );
    }

    // Draw clipped polygons
    int colors[] = {
        YELLOW, GREEN, CYAN, MAGENTA
    };

    for (int k = 0; k < results.size(); k++) {

        setcolor(colors[k % 4]);

        for (int i = 0; i < results[k].size(); i++) {

            Point a = results[k][i];
            Point b = results[k][(i + 1) %
                                   results[k].size()];

            line(
                sx(a.x), sy(a.y),
                sx(b.x), sy(b.y)
            );
        }
    }

    // Draw intersection points
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);

    for (Point p : intersections) {
        fillellipse(sx(p.x), sy(p.y), 5, 5);
    }

    getch();
    closegraph();

    return 0;
}

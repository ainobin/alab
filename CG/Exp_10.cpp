
#include <bits/stdc++.h>
#include <graphics.h>
#include <conio.h>
using namespace std;

// Cohen-Sutherland Algorithm
int cohen(double &x1, double &y1, double &x2, double &y2,
          double xmin, double ymin, double xmax, double ymax,
          int &count)
{
    while (true)
    {
        int c1 = 0, c2 = 0;

        count += 8;

        if (x1 < xmin) c1 |= 1;
        if (x1 > xmax) c1 |= 2;
        if (y1 < ymin) c1 |= 4;
        if (y1 > ymax) c1 |= 8;

        if (x2 < xmin) c2 |= 1;
        if (x2 > xmax) c2 |= 2;
        if (y2 < ymin) c2 |= 4;
        if (y2 > ymax) c2 |= 8;

        count += 2;

        if (c1 == 0 && c2 == 0)
            return 1;

        if (c1 & c2)
            return 0;

        int code = (c1 != 0) ? c1 : c2;
        double x, y;

        if (code & 8)
        {
            count += 2;
            x = x1 + (x2-x1)*(ymax-y1)/(y2-y1);
            y = ymax;
        }
        else if (code & 4)
        {
            count += 2;
            x = x1 + (x2-x1)*(ymin-y1)/(y2-y1);
            y = ymin;
        }
        else if (code & 2)
        {
            count += 2;
            y = y1 + (y2-y1)*(xmax-x1)/(x2-x1);
            x = xmax;
        }
        else
        {
            count += 2;
            y = y1 + (y2-y1)*(xmin-x1)/(x2-x1);
            x = xmin;
        }

        if (code == c1)
        {
            x1 = x;
            y1 = y;
        }
        else
        {
            x2 = x;
            y2 = y;
        }
    }
}

// Liang-Barsky Algorithm
int liang(double &x1, double &y1, double &x2, double &y2,
          double xmin, double ymin, double xmax, double ymax,
          int &count)
{
    double dx = x2 - x1;
    double dy = y2 - y1;

    double p[4] = {-dx, dx, -dy, dy};
    double q[4] = {x1-xmin, xmax-x1, y1-ymin, ymax-y1};

    double t1 = 0, t2 = 1;

    for (int i = 0; i < 4; i++)
    {
        count++;

        if (p[i] == 0)
        {
            count++;

            if (q[i] < 0)
                return 0;
        }
        else
        {
            count += 2;

            double t = q[i] / p[i];

            if (p[i] < 0)
            {
                if (t > t1) t1 = t;
            }
            else
            {
                if (t < t2) t2 = t;
            }
        }
    }

    count++;

    if (t1 > t2)
        return 0;

    count += 4;

    double a = x1, b = y1;

    x1 = a + t1 * dx;
    y1 = b + t1 * dy;

    x2 = a + t2 * dx;
    y2 = b + t2 * dy;

    return 1;
}

int main()
{
    double xmin, ymin, xmax, ymax;
    double x1[100], y1[100], x2[100], y2[100];

    double a[100], b[100], c[100], d[100];

    int n, lbCount = 0, csCount = 0;
    int status[100];

    cout << "Enter clipping window: ";
    cin >> xmin >> ymin >> xmax >> ymax;

    if (xmin >= xmax || ymin >= ymax)
    {
        cout << "Invalid window!";
        return 0;
    }

    cout << "Enter number of lines: ";
    cin >> n;

    if (n < 1 || n > 100)
    {
        cout << "Invalid number!";
        return 0;
    }

    // Input lines
    for (int i = 0; i < n; i++)
    {
        cout << "Enter line " << i+1 << ": ";
        cin >> x1[i] >> y1[i] >> x2[i] >> y2[i];

        a[i] = x1[i];
        b[i] = y1[i];
        c[i] = x2[i];
        d[i] = y2[i];
    }

    // Apply both algorithms
    for (int i = 0; i < n; i++)
    {
        status[i] = liang(x1[i], y1[i], x2[i], y2[i],
                          xmin, ymin, xmax, ymax, lbCount);

        int cs = cohen(a[i], b[i], c[i], d[i],
                       xmin, ymin, xmax, ymax, csCount);

        cout << "\nLine " << i+1 << ":\n";

        if (status[i] == 0)
            cout << "Liang-Barsky: REJECTED\n";
        else if (fabs(x1[i]-a[i]) < 1e-9 &&
                 fabs(y1[i]-b[i]) < 1e-9 &&
                 fabs(x2[i]-c[i]) < 1e-9 &&
                 fabs(y2[i]-d[i]) < 1e-9)
            cout << "Liang-Barsky: ACCEPTED\n";
        else
            cout << "Liang-Barsky: PARTIALLY CLIPPED\n";

        cout << "Cohen-Sutherland: "
             << (cs == 0 ? "REJECTED" : "ACCEPTED OR CLIPPED")
             << endl;
    }

    // Computation comparison
    cout << "\n===== COMPUTATION COMPARISON =====\n";

    cout << "Liang-Barsky Count: " << lbCount << endl;
    cout << "Cohen-Sutherland Count: " << csCount << endl;

    if (lbCount < csCount)
        cout << "Liang-Barsky is more efficient.";
    else if (lbCount > csCount)
        cout << "Cohen-Sutherland is more efficient.";
    else
        cout << "Both have equal computation count.";

    // Graphics
    initwindow(900, 700, "Line Clipping");

    setcolor(DARKGRAY);
    line(0, 350, 900, 350);
    line(450, 0, 450, 700);

    setcolor(WHITE);
    rectangle(450+xmin, 350-ymax,
              450+xmax, 350-ymin);

    for (int i = 0; i < n; i++)
    {
        // Original line
        setcolor(LIGHTGRAY);
        line(450+a[i], 350-b[i],
             450+c[i], 350-d[i]);

        // Clipped line
        if (status[i] == 1)
        {
            setcolor(YELLOW);
            line(450+x1[i], 350-y1[i],
                 450+x2[i], 350-y2[i]);
        }
    }

    getch();
    closegraph();

    return 0;
}

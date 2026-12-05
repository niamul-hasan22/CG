
#include <graphics.h>
#include <iostream>
#include <algorithm>
#include <conio.h>
using namespace std;

bool clipLine(float x1, float y1, float x2, float y2,
              float xmin, float xmax, float ymin, float ymax)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float p[] = {-dx, dx, -dy, dy};
    float q[] = {x1 - xmin, xmax - x1,
                 y1 - ymin, ymax - y1};

    float u1 = 0, u2 = 1;

    for (int i = 0; i < 4; i++)
    {
        if (p[i] == 0 && q[i] < 0)
            return false;

        else if (p[i] != 0)
        {
            float r = q[i] / p[i];

            if (p[i] < 0)
                u1 = max(u1, r);
            else
                u2 = min(u2, r);
        }
    }

    if (u1 <= u2)
    {
        setcolor(GREEN);

        line(x1 + u1 * dx, y1 + u1 * dy,
             x1 + u2 * dx, y1 + u2 * dy);

        return true;
    }

    return false;
}

int main()
{
    int n;

    cout << "Enter number of lines: ";
    cin >> n;

    float x1[100], y1[100], x2[100], y2[100];
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter coordinates of line " << i + 1 << ":\n";

        cout << "x1 y1: ";
        cin >> x1[i] >> y1[i];

        cout << "x2 y2: ";
        cin >> x2[i] >> y2[i];
    }
    initwindow(640, 480, "Multi-Line Liang Barsky");

    setbkcolor(WHITE);
    cleardevice();

    float xmin = 100, xmax = 400;
    float ymin = 100, ymax = 300;
    setcolor(BLACK);
    rectangle(xmin, ymin, xmax, ymax);
    for (int i = 0; i < n; i++)
    {
        setcolor(RED);
        line(x1[i], y1[i], x2[i], y2[i]);
        bool accepted = clipLine(
            x1[i], y1[i], x2[i], y2[i],
            xmin, xmax, ymin, ymax
        );

        if (accepted)
            cout << "Line " << i + 1 << ": Accepted\n";
        else
            cout << "Line " << i + 1 << ": Rejected\n";
    }

    setcolor(BLACK);
    outtextxy(420, 120, "RED: Original");
    outtextxy(420, 140, "GREEN: Clipped");

    getch();
    closegraph();

    return 0;
}

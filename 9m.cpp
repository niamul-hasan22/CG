
#include <graphics.h>
#include <iostream>
#include <conio.h>
using namespace std;
int getCode(int x, int y)
{
    int c = 0;

    if (x < 100) c |= 1;
    if (x > 400) c |= 2;
    if (y < 100) c |= 4;
    if (y > 300) c |= 8;

    return c;
}
bool clipLine(int &x1, int &y1, int &x2, int &y2)
{
    int xmin = 100, xmax = 400;
    int ymin = 100, ymax = 300;

    int c1 = getCode(x1, y1);
    int c2 = getCode(x2, y2);

    while (true)
    {
        if (c1 == 0 && c2 == 0)
            return true;

        else if (c1 & c2)
            return false;

        else
        {
            int c = (c1 != 0) ? c1 : c2;
            float x, y;

            if (c & 8)
            {
                x = x1 + (float)(x2 - x1) *
                    (ymax - y1) / (y2 - y1);
                y = ymax;
            }
            else if (c & 4)
            {
                x = x1 + (float)(x2 - x1) *
                    (ymin - y1) / (y2 - y1);
                y = ymin;
            }
            else if (c & 2)
            {
                y = y1 + (float)(y2 - y1) *
                    (xmax - x1) / (x2 - x1);
                x = xmax;
            }
            else
            {
                y = y1 + (float)(y2 - y1) *
                    (xmin - x1) / (x2 - x1);
                x = xmin;
            }

            if (c == c1)
            {
                x1 = (int)x;
                y1 = (int)y;
                c1 = getCode(x1, y1);
            }
            else
            {
                x2 = (int)x;
                y2 = (int)y;
                c2 = getCode(x2, y2);
            }
        }
    }
}
int main()
{
    int n;
    cout << "Enter number of lines: ";
    cin >> n;
    int x1[100], y1[100], x2[100], y2[100];
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter coordinates of line " << i + 1 << ":\n";
        cout << "x1 y1: ";
        cin >> x1[i] >> y1[i];
        cout << "x2 y2: ";
        cin >> x2[i] >> y2[i];
    }

    initwindow(640, 480, "Multi-Line Cohen Sutherland");

    setbkcolor(WHITE);
    cleardevice();
    setcolor(BLACK);
    rectangle(100, 100, 400, 300);

    for (int i = 0; i < n; i++)
    {
        int ax = x1[i], ay = y1[i];
        int bx = x2[i], by = y2[i];
        setcolor(RED);
        line(ax, ay, bx, by);
        bool accepted = clipLine(ax, ay, bx, by);

        if (accepted)
        {
            setcolor(GREEN);
            line(ax, ay, bx, by);

            cout << "Line " << i + 1 << ": Accepted\n";
        }
        else
        {
            cout << "Line " << i + 1 << ": Rejected\n";
        }
    }
    setcolor(BLACK);
    outtextxy(420, 120, "RED: Original");
    outtextxy(420, 140, "GREEN: Clipped");
    outtextxy(420, 160, "BLACK: Window");

    getch();
    closegraph();

    return 0;
}

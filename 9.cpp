
#include <graphics.h>
#include <iostream>
#include <conio.h>
using namespace std;

// Calculate region code
int getCode(int x, int y)
{
    int c = 0;

    if (x < 100) c |= 1;
    if (x > 400) c |= 2;
    if (y < 100) c |= 4;
    if (y > 300) c |= 8;

    return c;
}

int main()
{
    // Initialize graphics
    initwindow(640, 480, "Cohen Sutherland Line Clipping");

    // White background
    setbkcolor(WHITE);
    cleardevice();

    int x1 = 50, y1 = 150;
    int x2 = 450, y2 = 250;

    int xmin = 100, xmax = 400;
    int ymin = 100, ymax = 300;

    // Draw clipping rectangle
    setcolor(BLACK);
    rectangle(xmin, ymin, xmax, ymax);

    // Original line (red)
    setcolor(RED);
    line(x1, y1, x2, y2);

    int c1 = getCode(x1, y1);
    int c2 = getCode(x2, y2);

    bool accept = false;

    while (true)
    {
        if (c1 == 0 && c2 == 0)
        {
            accept = true;
            break;
        }
        else if (c1 & c2)
        {
            break;
        }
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

    // Draw clipped line
    if (accept)
    {
        setcolor(GREEN);
        line(x1, y1, x2, y2);

        setcolor(BLACK);
        outtextxy(200, 320, "Line Accepted");
    }
    else
    {
        setcolor(RED);
        outtextxy(200, 320, "Line Rejected");
    }

    getch();
    closegraph();

    return 0;
}


#include <graphics.h>
#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

// Direct Line Equation
void directLine(int x1, int y1, int x2, int y2) {
    float m = (float)(y2-y1)/(x2-x1);
    float c = y1 - m*x1;

    for(int x = x1; x <= x2; x++) {
        int y = round(m*x+c);
        putpixel(x, y, WHITE);
    }
}

// DDA Algorithm
void DDA(int x1, int y1, int x2, int y2) {
    int dx = x2-x1;
    int dy = y2-y1;

    int steps = max(abs(dx), abs(dy));

    float xinc = (float)dx/steps;
    float yinc = (float)dy/steps;

    float x = x1, y = y1;

    for(int i = 0; i <= steps; i++) {
        putpixel(round(x), round(y), WHITE);
        x += xinc;
        y += yinc;
    }
}

// Bresenham Algorithm
void Bresenham(int x1, int y1, int x2, int y2) {
    int dx = x2-x1;
    int dy = y2-y1;

    int p = 2*dy-dx;

    int x = x1, y = y1;

    while(x <= x2) {
        putpixel(x, y, WHITE);
        x++;

        if(p < 0)
            p += 2*dy;
        else {
            y++;
            p += 2*dy-2*dx;
        }
    }
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x1 = 100, y1 = 100;
    int x2 = 400, y2 = 300;

    int choice;

    cout << "1. Direct Line Equation";
    cout << "\n2. DDA Algorithm";
    cout << "\n3. Bresenham Algorithm";
    cout << "\nEnter choice: ";
    cin >> choice;

    if(choice == 1) {
        directLine(x1, y1, x2, y2);
    }
    else if(choice == 2) {
        DDA(x1, y1, x2, y2);
    }
    else if(choice == 3) {
        Bresenham(x1, y1, x2, y2);
    }
    else {
        cout << "Invalid choice!";
    }

    getch();
    closegraph();

    return 0;
}

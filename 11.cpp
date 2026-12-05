
#include <iostream>
#include <graphics.h>
#include <vector>
using namespace std;
struct Point {
    float x, y;
};
bool inside(Point p, int edge, int value) {
    if (edge == 0) return p.x >= value;
    if (edge == 1) return p.x <= value;
    if (edge == 2) return p.y >= value;
    return p.y <= value;
}
Point intersection(Point a, Point b, int edge, int value) {
    Point p;
    float t;
    if (edge < 2) {
        t = (value - a.x) / (b.x - a.x);
        p.x = value;
        p.y = a.y + t * (b.y - a.y);
    } else {
        t = (value - a.y) / (b.y - a.y);
        p.y = value;
        p.x = a.x + t * (b.x - a.x);
    }
    return p;
}
vector<Point> clip(vector<Point> poly, int edge, int value) {
    vector<Point> result;
    if (poly.empty()) return result;
    Point s = poly.back();
    for (Point p : poly) {
        bool a = inside(s, edge, value);
        bool b = inside(p, edge, value);
        if (a && b)
            result.push_back(p);
        else if (a && !b)
            result.push_back(intersection(s, p, edge, value));
        else if (!a && b) {
            result.push_back(intersection(s, p, edge, value));
            result.push_back(p);
        }
        s = p;
    }
    return result;
}
int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    setbkcolor(WHITE);
    cleardevice();
    int xmin = 100, ymin = 100;
    int xmax = 400, ymax = 300;
    vector<Point> poly = {
        {50, 150},
        {200, 350},
        {450, 200},
        {200, 50}
    };
    setcolor(BLACK);
    for (int i = 0; i < poly.size(); i++) {
        line(poly[i].x, poly[i].y,
             poly[(i + 1) % poly.size()].x,
             poly[(i + 1) % poly.size()].y);
    }
    setcolor(GREEN);
    rectangle(xmin, ymin, xmax, ymax);
    poly = clip(poly, 0, xmin);
    poly = clip(poly, 1, xmax);
    poly = clip(poly, 2, ymin);
    poly = clip(poly, 3, ymax);
    if (!poly.empty()) {
        setcolor(RED);
        for (int i = 0; i < poly.size(); i++) {
            line(poly[i].x, poly[i].y,
                 poly[(i + 1) % poly.size()].x,
                 poly[(i + 1) % poly.size()].y);
        }
    }
    setcolor(BLACK);
    outtextxy(10, 10, "Black: Original Polygon");
    outtextxy(10, 30, "Green: Clipping Window");
    outtextxy(10, 50, "Red: Clipped Polygon");
    getch();
    closegraph();
    return 0;
}

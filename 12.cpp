#include <graphics.h>
#include <iostream>
using namespace std;

struct P {
    float x,y;
};

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    P a[10]={{50,150},{250,50},{450,150},
             {350,350},{100,350}};
    P b[20];

    int n=5,m=0;

    setcolor(BLACK);
    rectangle(100,100,400,300);

    for(int i=0;i<n;i++) {
        P s=a[i],e=a[(i+1)%n];

        bool si=s.x>=100;
        bool ei=e.x>=100;

        if(si && ei)
            b[m++]=e;

        else if(si && !ei) {
            b[m++]={100,s.y+
                (e.y-s.y)*(100-s.x)/(e.x-s.x)};
        }

        else if(!si && ei) {
            b[m++]={100,s.y+
                (e.y-s.y)*(100-s.x)/(e.x-s.x)};
            b[m++]=e;
        }
    }

    setcolor(RED);

    for(int i=0;i<m;i++)
        line(b[i].x,b[i].y,
             b[(i+1)%m].x,b[(i+1)%m].y);

    getch();
    closegraph();
    return 0;
}
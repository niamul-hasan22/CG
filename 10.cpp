#include <graphics.h>
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    float x1=50,y1=150,x2=450,y2=250;
    float xmin=100,xmax=400,ymin=100,ymax=300;

    float dx=x2-x1,dy=y2-y1;

    float p[]={-dx,dx,-dy,dy};
    float q[]={x1-xmin,xmax-x1,y1-ymin,ymax-y1};

    float u1=0,u2=1;

    setcolor(BLACK);
    rectangle(xmin,ymin,xmax,ymax);

    bool accept=true;

    for(int i=0;i<4;i++) {
        if(p[i]==0 && q[i]<0)
            accept=false;
        else if(p[i]!=0) {
            float r=q[i]/p[i];

            if(p[i]<0)
                u1=max(u1,r);
            else
                u2=min(u2,r);
        }
    }

    if(accept && u1<=u2) {
        setcolor(RED);
        line(x1+u1*dx,y1+u1*dy,
             x1+u2*dx,y1+u2*dy);
    }

    getch();
    closegraph();
    return 0;
}
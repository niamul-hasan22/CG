#include <graphics.h>
#include <cmath>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int x[]={80,160,300,400};
    int y[]={300,100,100,300};

    setcolor(BLACK);

    for(int i=0;i<4;i++)
        circle(x[i],y[i],4);

    int px=0,py=0;

    setcolor(BLUE);

    for(float t=0;t<=1;t+=0.001) {
        float t2=t*t,t3=t2*t;

        float b0=pow(1-t,3)/6;
        float b1=(3*t3-6*t2+4)/6;
        float b2=(-3*t3+3*t2+3*t+1)/6;
        float b3=t3/6;

        int cx=b0*x[0]+b1*x[1]+b2*x[2]+b3*x[3];
        int cy=b0*y[0]+b1*y[1]+b2*y[2]+b3*y[3];

        if(t>0)
            line(px,py,cx,cy);

        px=cx;
        py=cy;
    }

    getch();
    closegraph();
    return 0;
}
#include <graphics.h>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int x[]={100,150,350,400};
    int y[]={300,50,400,150};

    setcolor(BLACK);

    for(int i=0;i<4;i++)
        circle(x[i],y[i],4);

    setcolor(BLUE);

    int px=x[0],py=y[0];

    for(float t=0;t<=1;t+=0.001) {
        float u=1-t;

        int cx=u*u*u*x[0]+3*u*u*t*x[1]
              +3*u*t*t*x[2]+t*t*t*x[3];

        int cy=u*u*u*y[0]+3*u*u*t*y[1]
              +3*u*t*t*y[2]+t*t*t*y[3];

        line(px,py,cx,cy);

        px=cx;
        py=cy;
    }

    getch();
    closegraph();
    return 0;
}
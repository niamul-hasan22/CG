#include <graphics.h>

void plot8(int xc,int yc,int x,int y) {
    putpixel(xc+x,yc+y,RED);
    putpixel(xc-x,yc+y,RED);
    putpixel(xc+x,yc-y,RED);
    putpixel(xc-x,yc-y,RED);
    putpixel(xc+y,yc+x,RED);
    putpixel(xc-y,yc+x,RED);
    putpixel(xc+y,yc-x,RED);
    putpixel(xc-y,yc-x,RED);
}

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int xc=320,yc=240,r=100;
    int x=0,y=r;
    int d=3-2*r;

    while(x<=y) {
        plot8(xc,yc,x,y);

        if(d<0)
            d=d+4*x+6;
        else {
            d=d+4*(x-y)+10;
            y--;
        }

        x++;
    }

    getch();
    closegraph();
    return 0;
}
#include <graphics.h>

void plot8(int xc,int yc,int x,int y) {
    putpixel(xc+x,yc+y,BLUE);
    putpixel(xc-x,yc+y,BLUE);
    putpixel(xc+x,yc-y,BLUE);
    putpixel(xc-x,yc-y,BLUE);
    putpixel(xc+y,yc+x,BLUE);
    putpixel(xc-y,yc+x,BLUE);
    putpixel(xc+y,yc-x,BLUE);
    putpixel(xc-y,yc-x,BLUE);
}

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int xc=320,yc=240,r=100;
    int x=0,y=r;
    int p=1-r;

    while(x<=y) {
        plot8(xc,yc,x,y);

        x++;

        if(p<0)
            p=p+2*x+1;
        else {
            y--;
            p=p+2*(x-y)+1;
        }
    }

    getch();
    closegraph();
    return 0;
}
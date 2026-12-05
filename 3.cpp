#include <graphics.h>
#include <cmath>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int xc=150,yc=200,r=60;

    // Method 1: Symmetric Point Method
    setcolor(RED);
    for(int x=0;x<=r;x++) {
        int y=sqrt(r*r-x*x);

        putpixel(xc+x,yc+y,RED);
        putpixel(xc-x,yc+y,RED);
        putpixel(xc+x,yc-y,RED);
        putpixel(xc-x,yc-y,RED);

        putpixel(xc+y,yc+x,RED);
        putpixel(xc-y,yc+x,RED);
        putpixel(xc+y,yc-x,RED);
        putpixel(xc-y,yc-x,RED);
    }

    // Method 2: Second-Order Polynomial
    xc=350;
    setcolor(BLUE);

    for(int x=-r;x<=r;x++) {
        int y=sqrt(r*r-x*x);
        putpixel(xc+x,yc+y,BLUE);
        putpixel(xc+x,yc-y,BLUE);
    }

    // Method 3: Trigonometric Method
    xc=550;
    setcolor(GREEN);

    for(float a=0;a<=360;a+=0.5) {
        float rad=a*3.14159/180;
        int x=xc+r*cos(rad);
        int y=yc+r*sin(rad);
        putpixel(x,y,GREEN);
    }

    getch();
    closegraph();
    return 0;
}
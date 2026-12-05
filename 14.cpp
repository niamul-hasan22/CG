#include <graphics.h>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    setcolor(BLUE);

    for(float x=-5;x<=5;x+=0.1) {
        for(float y=-5;y<=5;y+=0.1) {

            float z=x*x+y*y;

            int sx=320+(x-y)*25;
            int sy=350+(x+y)*12-z*5;

            if(sx>=0 && sx<640 && sy>=0 && sy<480)
                putpixel(sx,sy,BLUE);
        }
    }

    getch();
    closegraph();
    return 0;
}
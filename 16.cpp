#include <graphics.h>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int depth[640][480];

    for(int x=0;x<640;x++)
        for(int y=0;y<480;y++)
            depth[x][y]=9999;

    // First rectangle
    for(int x=100;x<350;x++)
        for(int y=100;y<300;y++) {
            if(50<depth[x][y]) {
                depth[x][y]=50;
                putpixel(x,y,RED);
            }
        }

    // Second rectangle
    for(int x=200;x<450;x++)
        for(int y=150;y<350;y++) {
            if(30<depth[x][y]) {
                depth[x][y]=30;
                putpixel(x,y,GREEN);
            }
        }

    getch();
    closegraph();
    return 0;
}
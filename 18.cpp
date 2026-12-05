#include <graphics.h>

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    float x[100]={100,200,300,400};
    float y[100]={300,100,100,300};

    int n=4;

    for(int level=0;level<4;level++) {
        float nx[100],ny[100];
        int k=0;

        nx[k]=x[0];
        ny[k++]=y[0];

        for(int i=0;i<n-1;i++) {
            nx[k]=(x[i]+x[i+1])/2;
            ny[k++]=(y[i]+y[i+1])/2;

            nx[k]=x[i+1];
            ny[k++]=y[i+1];
        }

        n=k;

        for(int i=0;i<n;i++) {
            x[i]=nx[i];
            y[i]=ny[i];
        }
    }

    setcolor(BLUE);

    for(int i=0;i<n-1;i++)
        line(x[i],y[i],x[i+1],y[i+1]);

    getch();
    closegraph();
    return 0;
}
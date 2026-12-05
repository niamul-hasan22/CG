#include <graphics.h>
#include <algorithm>
using namespace std;

int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");

    setbkcolor(WHITE);
    cleardevice();

    int x[]={150,300,400,350,200};
    int y[]={100,80,200,350,300};

    int n=5;

    setcolor(BLACK);

    for(int i=0;i<n;i++)
        line(x[i],y[i],x[(i+1)%n],y[(i+1)%n]);

    setcolor(GREEN);

    for(int sy=80;sy<=350;sy++) {
        int inter[20],k=0;

        for(int i=0;i<n;i++) {
            int j=(i+1)%n;

            if((y[i]<=sy && y[j]>sy) ||
               (y[j]<=sy && y[i]>sy)) {

                inter[k++]=x[i]+(sy-y[i])*
                    (x[j]-x[i])/(y[j]-y[i]);
            }
        }

        sort(inter,inter+k);

        for(int i=0;i+1<k;i+=2)
            line(inter[i],sy,inter[i+1],sy);
    }

    getch();
    closegraph();
    return 0;
}
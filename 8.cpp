#include <graphics.h>
#include <iostream>
using namespace std;
void draw(int x[],int y[],int n,int c) {
    setcolor(c);
    for(int i=0;i<n;i++)
        line(x[i],y[i],x[(i+1)%n],y[(i+1)%n]);
}
int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");
    setbkcolor(WHITE);
    cleardevice();
    int x[]={150,250,250,150};
    int y[]={150,150,250,250};
    int a[4],b[4];
    int n=4,choice;
    float shx,shy;
    cout<<"SHEARING TRANSFORMATION\n";
    cout<<"1. X-axis Shearing\n";
    cout<<"2. Y-axis Shearing\n";
    cout<<"3. Combined X-Y Shearing\n";
    cout<<"Enter choice: ";
    cin>>choice;
    draw(x,y,n,BLACK);
    switch(choice) {
        case 1:
            cout<<"Enter X-shear factor: ";
            cin>>shx;
            for(int i=0;i<n;i++) {
                a[i]=x[i]+shx*(y[i]-200)+100;
                b[i]=y[i];
            }
            draw(a,b,n,RED);
            break;
        case 2:
            cout<<"Enter Y-shear factor: ";
            cin>>shy;
            for(int i=0;i<n;i++) {
                a[i]=x[i];
                b[i]=y[i]+shy*(x[i]-200)+100;
            }
            draw(a,b,n,BLUE);
            break;
        case 3:
            cout<<"Enter X and Y shear factors: ";
            cin>>shx>>shy;
            for(int i=0;i<n;i++) {
                a[i]=x[i]+shx*(y[i]-200)+100;
                b[i]=y[i]+shy*(x[i]-200)+100;
            }
            draw(a,b,n,GREEN);
            break;
        default:
            cout<<"Invalid choice!";
    }
    getch();
    closegraph();
    return 0;
}
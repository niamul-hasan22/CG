#include <graphics.h>
#include <iostream>
#include <cmath>
using namespace std;
void axes() {
    setcolor(LIGHTGRAY);
    line(0,240,640,240);
    line(320,0,320,480);
}
void draw(float x[],float y[],int n,int c) {
    setcolor(c);
    for(int i=0;i<n;i++)
        line(320+x[i],240-y[i],
             320+x[(i+1)%n],240-y[(i+1)%n]);
}
int main() {
    int gd=DETECT,gm;
    initgraph(&gd,&gm,"");
    setbkcolor(WHITE);
    cleardevice();
    axes();
    float x[]={-50,50,50,-50};
    float y[]={-50,-50,50,50};
    float a[4],b[4];
    int n=4,choice,axis;
    float tx,ty,sx,sy,angle;
    cout<<"COORDINATE TRANSFORMATION\n";
    cout<<"1. Translation\n2. Rotation\n3. Scaling\n";
    cout<<"Enter choice: ";
    cin>>choice;
    draw(x,y,n,BLACK);
    switch(choice) {
        case 1:
            cout<<"1. X-axis\n2. Y-axis\n3. Both axes\n";
            cout<<"Select axis: ";
            cin>>axis;
            if(axis==1) {
                cout<<"Enter Tx: "; cin>>tx;
                ty=0;
            }
            else if(axis==2) {
                cout<<"Enter Ty: "; cin>>ty;
                tx=0;
            }
            else {
                cout<<"Enter Tx and Ty: ";
                cin>>tx>>ty;
            }
            for(int i=0;i<n;i++) {
                a[i]=x[i]+tx;
                b[i]=y[i]+ty;
            }
            draw(a,b,n,RED);
            break;
        case 2:
            cout<<"1. Clockwise\n2. Anticlockwise\n";
            cout<<"Select direction: ";
            cin>>axis;
            cout<<"Enter angle: ";
            cin>>angle;
            if(axis==1) angle=-angle;
            angle=angle*3.14159/180;
            for(int i=0;i<n;i++) {
                a[i]=x[i]*cos(angle)-y[i]*sin(angle);
                b[i]=x[i]*sin(angle)+y[i]*cos(angle);
            }
            draw(a,b,n,BLUE);
            break;
        case 3:
            cout<<"1. X-axis\n2. Y-axis\n3. Both axes\n";
            cout<<"Select axis: ";
            cin>>axis;
            if(axis==1) {
                cout<<"Enter Sx: "; cin>>sx;
                sy=1;
            }
            else if(axis==2) {
                cout<<"Enter Sy: "; cin>>sy;
                sx=1;
            }
            else {
                cout<<"Enter Sx and Sy: ";
                cin>>sx>>sy;
            }
            for(int i=0;i<n;i++) {
                a[i]=x[i]*sx;
                b[i]=y[i]*sy;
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
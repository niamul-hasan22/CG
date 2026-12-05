#include <graphics.h>
#include <iostream>
#include <cmath>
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
    int x[]={200,300,300,200};
    int y[]={150,150,250,250};
    int n=4,choice,axis;
    float value,angle,sx,sy;
    int a[4],b[4];
    cout<<"GEOMETRIC TRANSFORMATION\n";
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
                cout<<"Enter Tx: "; cin>>value;
                for(int i=0;i<n;i++) {
                    a[i]=x[i]+value;
                    b[i]=y[i];
                }
            }
            else if(axis==2) {
                cout<<"Enter Ty: "; cin>>value;
                for(int i=0;i<n;i++) {
                    a[i]=x[i];
                    b[i]=y[i]+value;
                }
            }
            else {
                cout<<"Enter Tx and Ty: ";
                cin>>sx>>sy;
                for(int i=0;i<n;i++) {
                    a[i]=x[i]+sx;
                    b[i]=y[i]+sy;
                }
            }
            draw(a,b,n,RED);
            break;
        case 2:
            cout<<"1. X-axis (2D rotation about X coordinate)\n";
            cout<<"2. Y-axis (2D rotation about Y coordinate)\n";
            cout<<"3. Origin\n";
            cout<<"Select rotation center: ";
            cin>>axis;
            cout<<"Enter angle in degrees: ";
            cin>>angle;
            angle=angle*3.14159/180;
            for(int i=0;i<n;i++) {
                float px=x[i],py=y[i];
                if(axis==1) px-=200;
                else if(axis==2) py-=200;
                a[i]=px*cos(angle)-py*sin(angle);
                b[i]=px*sin(angle)+py*cos(angle);
                if(axis==1) a[i]+=200;
                else if(axis==2) b[i]+=200;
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
                a[i]=200+(x[i]-200)*sx;
                b[i]=200+(y[i]-200)*sy;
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
#pragma once
#include "StationArt.h"

// A small set of stage props, placed and lit individually for each room.
// Brightness percentages are only drawn from the authenticated snapshot.
namespace DeckArt {
constexpr int colors[]={
    Prints::Indigo,Prints::Rose,Prints::Teal,Prints::Horizon,Prints::Saffron,
    Prints::AfterDark,Prints::Moss,Prints::Ember,Prints::Candy,Prints::Plum,
    Prints::Marine,Prints::Steel,Prints::AfterDark,Prints::Marine,
    Prints::Teal,Prints::Horizon,Prints::Indigo,Prints::Rose,Prints::Marine};
struct Room {
    Surface& s;
    int t;bool on;
    int bulb,lit,mid;
    Room(Surface& scene,int tick,bool power):s(scene),t(tick),on(power),
        bulb(on?13:4),lit(on?6:3),mid(on?14:2){}
    void window(int x,int y,int w,int h){
        s.box(x-2,y-2,w+4,h+4,0);s.rect(x,y,w,h,1);
        for(int j=0;j<3;j++)s.rect(x,y+h/2+j*5,w,h/2-j*5,2+j);
        int mx=x+w*2/3;
        s.disk(mx,y+10,6,5);s.disk(mx+3,y+8,5,1);
        for(int i=0;i<18;i++)s.pt(x+1+(i*31)%std::max(1,w-2),y+1+(i*17)%(h/2),i%3?4:5);
        for(int i=0;i<w;i+=6){
            int high=5+(i*7+3)%15,u=x+i;
            s.rect(u,y+h-high,std::min(6,w-i),high,0);
            for(int j=3;j<high;j+=4)s.rect(u+1,y+h-j,std::min(2,w-i-1),1,(t/18+i+j)%6==0?6:3);
        }
        s.rect(x+w/2,y,2,h,0);s.rect(x,y+h/2,w,2,0);
        s.rect(x-4,y+h,w+8,2,4);
    }
    void halo(int x,int y,int r){
        if(!on)return;
        s.disk(x,y,r,9);s.disk(x,y,r*4/5,8);s.disk(x,y,r/2,14);
    }
    void cone(int x,int y,int r,int h){
        if(!on)return;
        for(int j=0;j<h;j++){
            int u=r+j/3;
            for(int i=-u;i<=u;++i)if(((x+i+j)&3)==0)s.pt(x+i,y+j,j<h/2?14:9);
        }
        for(int i=1;i<=6;i++)s.pt(x+(i*11)%(r*2)-r,y+(t/2+i*13)%h,i%2?6:5);
    }
    void lamp(int x,int y,int r,int height){
        halo(x,y,r+4);s.rect(x-1,y,2,height,4);s.rect(x-r+3,y+height-2,2*r-5,2,lit);
        s.wedge(x,y-r/2,r-4,r,r,lit);
        for(int i=-r+4;i<r-3;i+=3)s.line(x+i,y-r/2,x+i+i/2,y+r/2,mid);
        s.rect(x-r,y+r/2,2*r+1,2,bulb);
    }
    void hang(int x,int y,int r){
        s.rect(x-1,15,2,y-14,3);halo(x,y,r+5);
        s.rect(x-2,y-9,5,6,4);s.wedge(x,y-6,3,r,7,on?7:2);
        s.rect(x-r,y,2*r+1,2,bulb);s.disk(x,y+2,2,bulb);cone(x,y+4,r,27);
    }
    void plant(int x,int y,int h){
        for(int j=-2;j<=2;j++){
            int u=x+j*5,v=y-h+j*j*2;
            s.line(x,y,u,v,10);s.oval(u,v,2,4,j%2?11:10);
        }
        s.wedge(x,y,6,4,8,mid);s.rect(x-6,y,13,2,lit);
    }
    void wall(){
        s.rect(0,15,128,70,1);
        for(int x=0;x<128;x+=9)s.rect(x,15,1,68,2);
        s.rect(0,79,128,5,0);s.rect(0,79,128,1,3);
    }
    void scene(int n){
        wall();
        switch(n){
        case 0:{ // Low headboard, timber walls and a single pool of reading light
            window(9,20,54,39);
            s.box(4,54,74,30,2);s.box(11,57,25,13,5);s.box(40,57,26,13,4);
            s.box(1,66,80,20,3);s.rect(2,69,77,3,4);s.rect(10,67,19,18,10);s.rect(12,67,3,18,11);
            lamp(103,40,13,24);cone(103,48,9,16);
            s.rect(85,64,36,20,0);s.rect(86,64,34,3,mid);s.rect(88,69,30,10,2);s.rect(100,72,6,2,lit);break;
        }
        case 1:{
            s.panel(40,18,48,45,4,0);s.disk(64,39,16,7);
            for(int i=0;i<5;i++)s.rect(47,37+4*i,35,1+i/3,0);
            s.wedge(54,40,0,12,18,2);s.wedge(72,45,0,13,14,10);
            for(int x:{20,107}){
                lamp(x,38,11,30);cone(x,45,8,23);
                s.rect(x-14,68,29,15,2);s.rect(x-15,68,31,2,mid);s.rect(x-4,75,9,2,4);
            }
            s.box(36,64,56,21,9);s.box(40,66,23,15,4);s.box(65,66,23,15,5);s.rect(32,76,64,8,8);break;
        }
        case 2:{
            for(int x=0;x<128;x+=16)s.line(64,34,x,15,3);
            for(int i=0;i<4;i++)s.rect(0,65+5*i,128,2,3);
            s.rect(61,16,6,22,4);halo(64,48,17);
            for(int i=0;i<4;i++){
                float a=i*1.5708f+.44f;float dx=cosf(a),dy=sinf(a);
                for(int j=5;j<52;j++)s.oval(64+int(dx*j),41+int(dy*j*.35f),j<13?2:5,j<13?1:3,j==50?4:0);
                int x=64+int(dx*44),y=41+int(dy*15);s.line(x-3,y-1,x+3,y-1,3);
            }
            s.oval(64,42,14,6,4);s.rect(50,40,29,4,0);s.oval(64,49,9,6,bulb);
            cone(64,55,8,25);s.line(76,44,76,63,5);s.disk(76,65,2,6);break;
        }
        case 3:{
            window(8,19,112,41);hang(40,33,10);hang(87,33,10);
            for(int x:{18,43,83,108})s.box(x-9,55,18,25,2);
            s.oval(64,70,58,9,0);s.oval(64,67,58,9,mid);
            for(int x:{26,102}){s.oval(x,67,10,3,4);s.oval(x,66,6,2,5);}
            s.rect(56,74,16,10,3);plant(64,58,9);break;
        }
        case 4:{
            for(int x=0;x<128;x+=5)s.line(x,15,64,64,2);
            s.rect(62,15,4,39,4);s.disk(64,31,9,mid);
            for(int j=-2;j<=2;j++){
                int x=64+22*j,y=43-abs(j)*5;
                s.line(64,30,x,y+13,4);s.line(64,55,x,y+13,lit);
                halo(x,y,10);s.rect(x-1,y,3,14,4);s.rect(x-6,y+5,13,2,lit);
                s.wedge(x,y-7,0,3,6,bulb);s.disk(x,y,3,bulb);
                s.rect(x,y+15,1,7,4);s.wedge(x,y+21,3,0,6,(t/4+j+3)%5==0?5:lit);
            }
            s.oval(64,83,45,6,mid);break;
        }
        case 5:{
            s.rect(0,15,128,70,0);
            for(int y:{42,64}){
                for(int j=0;j<14;j++){
                    int x=4+9*j,h=9+(j+y)%4;
                    int c=on?(j%3==1?10:j%3==0?8:3):2;
                    s.rect(x+2,y-h-5,2,6,c);s.box(x,y-h,6,h,c);s.rect(x+1,y-7,4,4,on?4:3);
                }
                s.rect(0,y,128,3,on?7:3);s.rect(t*2%128,y,9,1,bulb);
            }
            s.panel(35,20,58,29,on?11:2,0);s.text(47,25,"BAR",on?7:3,2);
            s.rect(0,70,128,4,mid);s.rect(0,74,128,10,1);
            for(int x:{21,59,97}){s.rect(x,78,3,6,4);s.oval(x,77,10,3,8);}break;
        }
        case 6:{
            for(int i=0;i<5;i++){
                s.panel(1+i*26,16,24,23,3,2);s.rect(18+i*26,28,2,7,4);
            }
            s.rect(0,40,128,19,on?4:2);
            for(int j=0;j<3;j++)for(int i=0;i<13;i++)s.rect(i*11-(j%2)*5,41+j*6,10,5,on?5:1);
            s.rect(0,39,128,2,bulb);
            s.rect(0,59,128,3,mid);s.rect(0,62,128,22,2);
            for(int i:{8,36,91}){s.rect(i,64,25,17,1);s.rect(i+7,66,9,2,4);}
            s.panel(54,62,30,22,3,0);s.rect(58,67,22,2,4);
            s.ring(67,49,8,1);s.disk(67,53,7,7);s.rect(60,57,15,2,8);s.line(61,54,55,48,7);
            for(int j=0;j<3;j++)s.oval(54-j,44-(t/2+j*6)%18,1,2,4);
            plant(20,51,9);break;
        }
        case 7:{
            window(46,19,73,39);s.box(36,53,80,26,9);
            for(int j=0;j<3;j++)s.box(40+j*24,55,22,20,8);
            s.box(36,70,82,10,7);s.box(39,59,13,13,5);s.box(93,58,16,15,6);
            s.rect(10,35,2,43,4);s.line(10,35,23,23,4);s.line(23,23,37,23,4);s.rect(3,78,19,3,4);
            hang(37,32,11);plant(115,71,17);break;
        }
        case 8:{
            s.disk(64,47,29,3);s.rect(35,47,59,37,3);s.disk(64,47,25,0);s.rect(39,47,51,37,0);
            for(int i=0;i<9;i++){
                float a=i*3.14159f/8;s.line(64,47,64+int(24*cosf(a)),47-int(24*sinf(a)),mid);
            }
            s.rect(42,48,44,36,2);s.rect(46,51,36,32,1);s.disk(77,67,2,6);
            for(int x:{19,108}){halo(x,40,13);s.box(x-4,32,9,15,bulb);s.rect(x-7,46,15,3,lit);cone(x,50,5,28);}
            s.wedge(64,76,21,35,8,mid);break;
        }
        case 9:{
            for(int i=0;i<5;i++){
                int w=61-12*i,y=14+7*i,h=71-12*i;
                s.panel(64-w,y,w*2,h,3,1);s.rect(64-w+1,y+2,2,h-4,mid);
                s.rect(64+w-3,y+2,2,h-4,mid);s.rect(52+2*i,y+3,24-4*i,2,bulb);
            }
            s.wedge(64,62,6,35,22,on?8:2);
            for(int j=0;j<3;j++)s.rect(48-6*j,68+6*j,32+12*j,1,mid);
            break;
        }
        case 10:{
            window(70,18,51,35);
            s.rect(3,69,122,4,mid);s.rect(8,73,5,11,3);s.rect(108,73,5,11,3);
            s.panel(45,34,53,31,4,0);s.rect(69,65,4,5,4);
            for(int i=0;i<5;i++)s.rect(50,38+i*4,12+(i*13)%25,2,i%2?11:10);
            s.rect(52+(t/2)%22,58,5,2,6);
            for(int i=0;i<3;i++){s.line(21+i,68,10+i,47,4);s.line(10+i,47,31+i,30,4);}
            s.disk(11,47,4,6);hang(32,36,9);s.rect(12,66,20,3,4);plant(111,60,13);break;
        }
        case 11:case 12:{
            s.rect(0,15,128,70,0);s.stars(t/3,16,64);s.grid(69,t,2);
            s.panel(20,19,87,56,5,4);s.box(25,24,63,44,0);
            for(int y=26;y<68;y+=3)s.rect(28,y,57,1,on?15:1);
            if(on && n==11){
                float a=t*.095f;
                for(int i=0;i<4;i++){
                    int u=56+int(22*cosf(a)),v=53+int(9*sinf(a));a+=1.5707963f;
                    s.line(56,28,u,v,11);s.line(u,v,56+int(22*cosf(a)),53+int(9*sinf(a)),11);
                    s.pt(u,v,13);
                }
            }else if(on){
                for(int j=0;j<13;j++){
                    int h=int(fabsf(16*sinf(j*.44f+.17f*t)));
                    s.rect(31+4*j,46-h,3,1+2*h,j%2?11:7);
                }
            }
            s.rect(92,27,10,15,1);s.rect(94,29,6,5,on?11:3);
            for(int j=0;j<5;j++)s.rect(92,51+j*3,10,1,2);
            s.wedge(59,76,31,37,7,4);for(int j=0;j<12;j++)s.rect(30+5*j,78,4,2,1);
            break;
        }
        case 13:{
            s.rect(0,15,128,70,1);
            for(int x:{2,103})for(int y=23;y<82;y+=9)s.rect(x,y,23,3,2);
            s.box(26,18,76,66,3);s.box(30,21,68,60,0);
            int gap=on?0:13;
            for(int i:{-1,1}){
                int x=i<0?33:64+gap;
                s.rect(x,24,31-gap,54,2);s.rect(x+2,26,27-gap,50,1);
                for(int j=0;j<3;j++)s.rect(x+3,32+j*16,25-gap,2,3);
            }
            if(on){
                s.disk(64,49,21,4);s.disk(64,49,19,0);
                for(int j=0;j<20;j++){float a=j*.31416f;s.pt(64+int(16*cosf(a)),49+int(16*sinf(a)),j==t%20?6:3);}
                s.ring(64,46,6,11);s.box(55,46,19,13,11);s.disk(64,51,2,0);s.rect(63,51,3,5,0);
            }else{
                s.rect(52,24,24,54,9);s.rect(55,24,18,54,8);s.rect(60,24,8,54,7);
                for(int j=0;j<5;j++)s.rect(52,24+(j*11+t)%54,24,1,6);
            }
            break;
        }
        }
    }
};
}

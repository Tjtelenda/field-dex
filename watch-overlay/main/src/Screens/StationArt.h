#pragma once
#include "DeckText.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cstdint>

// A 16-ink print per instrument. 0-5 are a value ramp, 6-9 warm,
// 10-12 cold, 13 the filament, 14 and 15 atmospheric shadows.
namespace Prints {
enum Set { Marine, Plum, Saffron, Teal, AfterDark, Ember, Horizon, Candy, Indigo, Moss, Rose, Space, Steel };
constexpr unsigned rgb[][16]={
{0x080f20,0x11263c,0x20425a,0x3c6878,0x8db5bb,0xffedcb,0xffc152,0xff6545,0xb33840,0x562431,0x1c7178,0x3cdebd,0xc3fdeb,0xfff9e5,0x915444,0x27404b},
{0x100d24,0x231739,0x3f2e5c,0x755180,0xd091ab,0xffedcf,0xffc16a,0xff6882,0xb93d6c,0x622a55,0x4e68ae,0x85cbff,0xd4efff,0xfff8de,0xbc637b,0x352c61},
{0x180f17,0x311a21,0x5c2c2d,0x90503e,0xe5a86e,0xffe7b4,0xffbb39,0xff612b,0xb32e2d,0x741f25,0x338486,0x51edd1,0xcbffe0,0xfff8d8,0xd77839,0x273636},
{0x06161b,0x0b3035,0x125157,0x307575,0x7eb7a2,0xffefcb,0xf9cc5f,0xff744b,0xba4042,0x742939,0x168575,0x55f5ae,0xc5ffe0,0xffffdf,0x935440,0x194044},
{0x0f091f,0x22103c,0x3f2164,0x764098,0xc488d5,0xffe6d8,0xffbf54,0xff407b,0xb72f85,0x5a1751,0x3075ae,0x45eeff,0xb6faff,0xfff5f1,0xef628d,0x1c2e5e},
{0x150f1b,0x202139,0x363656,0x625071,0xa98691,0xffedc8,0xffce50,0xff7048,0xc64549,0x722941,0x286474,0x41e0e4,0xc0ffff,0xfff5ce,0xe88e4d,0x2d3d55},
{0x0b1427,0x122840,0x1a416c,0x416e9a,0x92bce0,0xfff3cd,0xffd45b,0xff8957,0xaf5340,0x6b392e,0x238bb0,0x63e5ff,0xcef7ff,0xffffec,0xe4a25c,0x354361},
{0x1a0c23,0x2e1838,0x4c2d4b,0x824568,0xe78e99,0xffedca,0xffc262,0xf96368,0xb33152,0x7e1d49,0x377d88,0x64ead5,0xc0fff8,0xfff5de,0xea7858,0x394462},
{0x090d22,0x151937,0x252b5c,0x4b5190,0x9babe5,0xffefdc,0xffbd4e,0xff765c,0xcb3f5a,0x722853,0x4956a6,0x98afff,0xd3e2ff,0xffffed,0xb56e60,0x313d74},
{0x101a18,0x18342e,0x2c5041,0x55745a,0x9fba88,0xffefc6,0xffc149,0xff773e,0xbe4134,0x732e2c,0x648331,0xbdeb63,0xedffb7,0xfffbd6,0xc5894c,0x254a41},
{0x1d1021,0x371d34,0x593046,0x854666,0xe299a9,0xffedce,0xffcb65,0xff6370,0xb42e49,0x752033,0x468e85,0x82e8c1,0xc4ffdd,0xfff7e2,0xed9873,0x473956},
{0x070919,0x141332,0x2e2557,0x604491,0xb294df,0xffecd0,0xffc850,0xff5343,0xcc3d5f,0x6b184b,0x2f6fa4,0x40edff,0xb7faff,0xfffbe6,0xff9770,0x1d3058},
{0x0c1018,0x191f2b,0x30394c,0x555f75,0x99a8b7,0xfcebd2,0xffbf3e,0xff582b,0xba3325,0x671f26,0x3d827c,0x56e5ac,0xe2ffe5,0xfff7e6,0xe6943c,0x233341}};
}
struct Surface {
    uint8_t pix[128*128];
    int paper=Prints::Marine;
    void clear(int set){paper=set;memset(pix,0,sizeof(pix));}
    void rect(int x,int y,int w,int h,int c){
        int end=std::min(128,x+w);x=std::max(x,0);
        if(end<=x)return;
        for(int j=std::max(y,0);j<std::min(128,y+h);++j)std::fill(pix+128*j+x,pix+128*j+end,c);
    }
    void pt(int x,int y,int c){if(unsigned(x)<128 && unsigned(y)<128)pix[y*128+x]=c;}
    void line(int x,int y,int u,int v,int c){
        int n=std::max(abs(x-u),abs(y-v));if(!n)n=1;
        for(int i=0;i<=n;i++)pt(x+(u-x)*i/n,y+(v-y)*i/n,c);
    }
    void oval(int x,int y,int a,int b,int c){
        for(int j=-b;j<=b;j++){int r=b?int(a*sqrtf(std::max(0.f,1.f-float(j*j)/(b*b)))):a;rect(x-r,y+j,2*r+1,1,c);}
    }
    void disk(int x,int y,int r,int c){oval(x,y,r,r,c);}
    void ring(int x,int y,int r,int c){
        int i=r,j=0,err=1-i;
        while(i>=j){
            for(int a:{-1,1})for(int b:{-1,1}){pt(x+a*i,y+b*j,c);pt(x+a*j,y+b*i,c);}
            j++;if(err<0)err+=2*j+1;else{i--;err+=2*(j-i)+1;}
        }
    }
    void wedge(int x,int y,int a,int b,int h,int c){
        for(int j=0;j<h;j++){int w=a+(b-a)*j/std::max(1,h-1);rect(x-w,y+j,w*2+1,1,c);}
    }
    void box(int x,int y,int w,int h,int c){
        rect(x+2,y,w-4,h,c);rect(x,y+2,w,h-4,c);rect(x+1,y+1,w-2,h-2,c);
    }
    void panel(int x,int y,int w,int h,int c=5,int inner=1){
        box(x,y+2,w,h,0);box(x,y,w,h,c);box(x+2,y+2,w-4,h-4,inner);
    }
    void text(int x,int y,const char* msg,int c,int z=1){
        for(;*msg && x<128;msg++,x+=6*z){
            int k=*msg;if(k>=97 && k<=122)k-=32;
            if(k<32 || k>90)continue;
            for(int row=0;row<9;row++){
                auto bits=DeckText::glyphs[k-32][row];
                for(int i=0;i<6;i++)if(bits&(1<<i))rect(x+i*z,y+row*z,z,z,c);
            }
        }
    }
    void center(int y,const char* msg,int c,int z=1){text(64-3*int(strlen(msg))*z,y,msg,c,z);}
    void right(int x,int y,const char* msg,int c){text(x-int(strlen(msg))*6,y,msg,c);}
    void stars(int t,int y=15,int h=70){
        for(int i=1;i<=58;i++){
            int x=(i*53+i*i*7+t/(i%3+1))%128,j=y+(i*i*31+i*7+3)%h;
            pt(x,j,(i+t/3)%23==0?13:2+i%4);
            if(i%19==0){line(x-1,j,x+1,j,3);line(x,j-1,x,j+1,3);pt(x,j,5);}
        }
    }
    void sky(int t){rect(0,0,128,128,0);stars(t);grid(85,t,2);}
    void grid(int y,int t,int c){
        for(int i=0;i<6;i++)rect(0,y+i*i,128,1,c);
        for(int x=-180;x<=300;x+=32)line(64,y,x+t%32,110,c);
    }
    void hill(int base,int seed,int col,int bottom=107){
        for(int x=0;x<128;x++){
            int y=base+abs((x+seed)%37-18)/2+abs((x*2+seed*7)%59-28)/4+abs((x+seed*5)%13-6)/2;
            rect(x,y,1,bottom-y,col);
        }
    }
    void header(int n,const char* name,bool active){
        char num[8];snprintf(num,sizeof(num),"%02d",n%100);
        rect(0,0,128,15,0);rect(0,14,128,1,3);
        int c=active?11:6;
        for(int y=0;y<13;y++)rect(0,y,23-y/2,1,c);
        text(4,2,num,0);text(26,2,name,5);
        for(int j=0;j<3;j++)for(int i=0;i<8;i++)rect(107+j*6+i/2,10-i,4,1,j==0?7:j==1?6:5);
    }
    void foot(const char* hint,bool live){
        rect(0,108,128,20,0);
        int c=live?11:5;
        box(2,110,124,16,c);center(113,hint,0);
    }
    void reel(int x,int y,float t,int spool){
        disk(x,y,16,2);ring(x,y,16,4);disk(x,y,spool,0);disk(x,y,9,5);disk(x,y,7,2);
        for(int i=0;i<3;i++){float a=t+i*2.094395f;disk(x+int(5*cosf(a)),y+int(5*sinf(a)),2,5);}
        disk(x,y,2,6);
    }
    void tape(int t,float progress){
        float ratio=std::isfinite(progress)?std::clamp(progress,0.f,1.f):0.f;
        panel(5,18,118,61);rect(9,22,110,39,0);
        reel(28,41,t*.21f,15-int(5*ratio));reel(100,41,t*.21f,10+int(5*ratio));
        for(int i=0;i<11;i++){
            int h=t?3+int(fabsf(21*sinf(t*.21f+i*.48f)*cosf(t*.09f+i*.3f))):3;
            for(int j=0;j<h;j+=3)rect(48+3*i,53-j,2,2,j<12?11:j<18?6:7);
        }
        rect(10,64,108,4,3);rect(10,64,int(108*ratio),4,7);
        for(int i=0;i<=18;i++)rect(10+i*6,69,1,i%3?2:5,2);
        rect(9+int(107*ratio),63,3,7,6);
    }
    void clockFace(unsigned seconds,int t){
        for(int i=0;i<5;i++)rect(0,20+i*9,128,60,1+i%3);
        disk(64,66,39,6);
        for(int y=45;y<=83;y+=4)rect(23,y,83,1,14);
        hill(66,23,8);hill(70,3,9);hill(74,0,1);
        rect(0,84,128,24,0);
        for(int i=0;i<24;i++){int x=64+(i*97+t/(i%3+1))%68-34;rect(x,85+(i*11)%22,1+i%9,1,i%4==0?6:14);}
        char b[12];snprintf(b,sizeof(b),"%02u:%02u",seconds/60%100,seconds%60);
        panel(12,40,104,39,0,1);text(20,45,b,5,3);
        for(int i=0;i<25;i++)rect(15+i*4,74,3,2,i*60<int(seconds)?6:2);
        for(int i=0;i<=36;i++){float a=3.14159f*(1+i/36.f);
            pt(64+int(43*cosf(a)),63+int(43*sinf(a)),i%3==0?5:4);}
    }
    void robot(int t,int mode){
        int y=52+int(2*sinf(t*.16f)),c=mode==2?7:11;
        for(int i=1;i<5;i++)ring(64,52,22+((t/2+i*11)%44),i==1?10:2);
        rect(62,y-29,4,14,4);disk(64,y-29,3,t%14<7?7:6);
        box(31,y-8,66,19,7);box(36,y-15,56,34,3);box(36,y-17,56,34,5);
        box(40,y-13,48,22,0);
        for(int z=y-10;z<y+8;z+=2)rect(42,z,44,1,1);
        for(int i:{49,70}){
            int x=i+t/14%4;
            if(mode==2){line(x,y-6,x+6,y,c);line(x,y,x+6,y-6,c);}
            else box(x,y-8,7,t%44<2?2:9,c);
        }
        rect(60,y+3,8,2,6);rect(44,y+11,27,3,7);rect(71,y+11,11,3,6);
        for(int i=0;i<5;i++){int h=mode==2?2:3+(i+t/3)%5*3;rect(8+i*4,61-h,2,h,c);rect(118-i*4,61-h,2,h,c);}
    }
    void horizon(float bank,float elevation){
        float nx=-sinf(bank),ny=cosf(bank);
        float offset=std::clamp(elevation*34.f,-44.f,44.f);
        for(int j=15;j<108;j++)for(int i=0;i<128;i++){
            float d=nx*(i-64)+ny*(j-60)-offset;
            int c=d<-16?2:d<0?3:d<2?5:d<8?8:9;
            if((int(d)==10 || int(d)==24 || int(d)==42) && d>0)c=14;
            pt(i,j,c);
        }
        for(int i=0;i<13;i++){float a=(i-6)*.18f;int r=i%3?41:38;line(64+int(43*sinf(a)),62-int(43*cosf(a)),64+int(r*sinf(a)),62-int(r*cosf(a)),5);}
        for(int i:{0,119}){rect(i,15,9,93,0);for(int j=1;j<18;j++)rect(i+1,15+j*5,j%3?3:7,1,4);}
        wedge(64,20,4,0,6,7);rect(18,59,29,3,6);rect(81,59,29,3,6);disk(64,60,5,7);disk(64,60,2,0);
    }
};

// Shutter reveals retain the previous canvas beneath the new pixels.
// Holding a control always shows its feedback immediately.
struct Reveal {
    int last=-1;uint32_t stamp=0;
    template<typename Pixel,typename Convert>
    void display(const Surface& s,Pixel* dst,int id,uint32_t now,bool immediate,Convert convert,bool rotate=false){
        if(last!=id){stamp=last<0?now-200:now;last=id;}
        if(immediate)stamp=now-200;
        int age=int(std::min<uint32_t>(200,now-stamp));
        Pixel palette[16];for(int i=0;i<16;i++)palette[i]=convert(Prints::rgb[s.paper][i]);
        for(int y=0;y<128;y++){
            int edge=age==200 || y<15 || y>107?140:age*160/200+10-(y%16);
            for(int x=0;x<128 && x<=edge;x++){
                int i=y*128+x;
                dst[rotate?x*128+127-y:i]=palette[edge-x<2?6:edge-x<5?7:s.pix[i]];
            }
        }
    }
};
struct Games {
    float x=16,y=26,vx=0,vy=0;
    int score=0;bool ended=false;
    struct Wall {int x,y,w,h;};
    static constexpr Wall walls[]={{4,15,120,3},{4,104,120,3},{4,18,3,86},{121,18,3,86},
        {29,15,4,64},{52,41,4,64},{77,15,4,62},{99,43,4,64}};
    bool hit(int u,int v){
        for(auto w:walls)if(u+4>=w.x && u-4<w.x+w.w && v+4>=w.y && v-4<w.y+w.h)return true;
        return false;
    }
    void maze(Surface& s,float a,float b,bool play,int t){
        if(play && !ended){
            vx=std::clamp(vx*.90f+a*.88f,-3.f,3.f);vy=std::clamp(vy*.90f+b*.88f,-3.f,3.f);
            if(hit(int(x+vx),int(y)))vx*=-.4f;else x+=vx;
            if(hit(int(x),int(y+vy)))vy*=-.4f;else y+=vy;
            if(x>106 && y>87)ended=true;
        }
        s.rect(0,15,128,93,0);
        for(int j=0;j<11;j++)for(int i=0;i<14;i++){
            s.rect(2+i*9,13+9*j,8,8,(i+j)%2?1:15);
            s.pt(3+i*9,14+j*9,3);
        }
        for(auto w:walls){
            s.rect(w.x+2,w.y+3,w.w,w.h,0);s.rect(w.x,w.y,w.w,w.h,10);
            s.rect(w.x,w.y,std::max(1,w.w-2),std::max(1,w.h-2),11);
            if(w.h>8){for(int k=2;k<w.h-2;k+=12)s.rect(w.x,w.y+k,2,2,12);}
        }
        for(int j=0;j<4;j++){
            int u=17+j*23+(j>0?2:0),d=j%2?-1:1;
            int v=62+d*(t%15-7);
            s.line(u-3,v-3*d,u,v,4);s.line(u,v,u+3,v-3*d,4);
        }
        s.ring(112,94,8+(t/3)%3,14);s.disk(x+2,y+2,5,0);
        s.disk(112,94,7,7);s.disk(112,94,3+t%4,6);s.disk(x,y,4,6);s.disk(x-1,y-1,2,5);
    }
    struct Rock {float x,y;int radius;};
    Rock rocks[5]={{19,18,6},{45,-23,5},{80,-62,7},{106,-98,4},{55,-138,6}};
    float ship=64,shot=-1,beam=0;int burst=0,bx=0,by=0;
    void fire(){if(shot<0){shot=88;beam=ship;}}
    void asteroids(Surface& s,float a,bool play,int t){
        bool advance=play && !ended;
        s.rect(0,15,128,93,0);s.stars(0,15,92);
        for(int i=0;i<35;i++)s.rect((i*i*7+13*i+21)%128,15+(i*17+t*(i%3+1))%92,1,1+i%3,3);
        s.disk(99,40,18,3);s.disk(94,37,17,2);
        for(int j=0;j<7;j++)s.rect(82,28+4*j,28,1,1);
        for(int i=0;i<53;i++){int u=73+i,v=47-i/4;if(i<9 || i>43 || i>22)s.rect(u,v,1,2,10);}
        if(advance)ship=std::clamp(ship+a*7,9.f,119.f);
        if(shot>0){s.rect(beam-1,shot,3,8,11);if(advance)shot-=5;if(shot<16)shot=-1;}
        int k=0;
        for(auto& r:rocks){
            k++;
            if(advance){
                r.y+=.95f+std::min(2.f,score*.06f);
                if(shot>0 && fabsf(r.x-beam)<r.radius+2 && fabsf(r.y-shot)<r.radius+4){score++;shot=-1;bx=r.x;by=r.y;burst=9;r.y=119;}
                if(r.y>112){r.y=-35;r.x=10+(t*31+17*k)%108;}
                if(fabsf(r.x-ship)<r.radius+4 && fabsf(r.y-94)<r.radius+3)ended=true;
            }
            s.disk(r.x,r.y,r.radius,5);s.disk(r.x-1,r.y+1,r.radius-1,3);s.disk(r.x+1,r.y-2,2,1);
        }
        if(burst>0){
            for(int i=0;i<9;i++){float a=i*.69813f;s.disk(bx+cosf(a)*(13-burst),by+sinf(a)*(13-burst),burst/5,burst>4?6:7);}
            burst--;
        }
        s.wedge(ship,87,0,8,12,5);s.rect(ship-6,91,2,10,11);s.rect(ship+5,91,2,10,11);
        s.rect(ship-1,91,3,5,7);s.rect(ship-2,99,5,2+t%5,6);
        if(ended){s.panel(25,44,78,23,7,0);s.center(51,"HULL LOST",5);}
        char b[14];snprintf(b,sizeof(b),"%04d",score%10000);s.text(4,18,b,11);
    }
};

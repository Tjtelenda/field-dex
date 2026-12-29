#include "Station.h"
#include "Services/FieldWalk.h"
#include "BLE/ConMan.h"
#include "Settings/Settings.h"

#include "MainMenu/MainMenu.h"
#include "Services/Console.h"
#include "Services/SleepMan.h"
#include "Services/Time.h"
#include "Devices/Battery.h"
#include "Notifs/Phone.h"
#include "Util/Services.h"
#include <esp_timer.h>
#include <unistd.h>
using namespace Console;
namespace{
enum Pages {Tape,Focus,Chrono,Alarms,Horizon,Motion,Maze,Space,Light,Power,Profiles,Gestures,Link,Pointer,Slides,PageCount};
const char* names[]={"TAPE PLAYER","FOCUS","STOPWATCH","ALARMS","HORIZON","FIELD WALK","TILT MAZE","ASTEROIDS","FLOOD LIGHT","BATTERY","ALERT MIX","GESTURES","PHONE LINK","AIR MOUSE","SLIDES"};
const char* modes[]={"SILENT","NORMAL","PRIORITY","NIGHT"};
uint32_t started=0,total=0,laps[3]{};
int lapCount=0;
Phone* handset(){return static_cast<Phone*>(Services.get(Service::Phone));}
void autoSleep(bool enabled){
    auto sleep=static_cast<SleepMan*>(Services.get(Service::Sleep));
    if(sleep)sleep->enAutoSleep(enabled);
}
uint32_t nowMs(){return esp_timer_get_time()/1000;}
void ticker(Surface& s,int y,const std::string& str,int t,int c){
    int n=str.size();if(n<=20){s.center(y,str.c_str(),c);return;}
    int offset=t%(n+6);
    auto scroll=str+"  /   "+str;
    s.center(y,scroll.substr(offset,20).c_str(),c);
}
}
Station::Station(int start,int length):first(start),count(length),page(start),active(start==Tape){
    canvas=lv_canvas_create(*this);
    lv_canvas_set_buffer(canvas,pixels,128,128,LV_IMG_CF_TRUE_COLOR);
    draw(nowMs());
}
void Station::onStart(){Events::listen(Facility::Input,&queue);activity=nowMs();}
void Station::onStop(){Events::unlisten(&queue);leave();}
void Station::leave(){
    if(page==Motion)FieldWalk::close();
    if(page==Alarms && edit)save();
    active=hold=adjust=remoteOK=false;edit=remoteKey=shakes=0;autoSleep(true);
}
void Station::handle(int key,uint32_t now){
    int d=key==Input::Down?1:key==Input::Up?-1:0;
    if(!active){
        if(d){page=first+(page-first+d+count)%count;game=Games{};}
        else if(key==Input::Select){
            active=true;gesture=now;
            if(page==Motion)FieldWalk::open();
            if(page==Link && !handset()->isConnected() && ConMan.rediscover())retryAt=now;
            if(page==Maze || page==Space || page==Light || page==Pointer || page==Slides)autoSleep(false);
        }
        return;
    }
    auto p=handset();
    switch(page){
    case Motion:FieldWalk::press(d,now);autoSleep(!FieldWalk::busy());break;
    case Tape:
        if(d>0)p->doMediaNext();else if(d<0)p->doMediaPrev();
        else if(p->getMediaState()==MediaState::Playing)p->doMediaPause();else p->doMediaPlay();
        break;
    case Focus:
        if(d && !timerEnd)timerMode=1-timerMode;
        if(!d)timerEnd=timerEnd?0:esp_timer_get_time()+int64_t(timerMode?5:25)*60000000;
        break;
    case Chrono:
        if(!d){if(started){total+=now-started;started=0;}else started=now;}
        else if(d<0 && started){
            laps[2]=laps[1];laps[1]=laps[0];laps[0]=total+now-started;lapCount++;
        }else if(d>0 && !started){total=0;lapCount=0;memset(laps,0,sizeof(laps));}
        break;
    case Alarms:
        if(!d){edit=(edit+1)%4;if(!edit)save();}
        else if(!edit)alarm=(alarm+d+3)%3;
        else if(edit==1)opts.alarm[alarm]=(opts.alarm[alarm]+1440-d*60)%1440;
        else if(edit==2)opts.alarm[alarm]=(opts.alarm[alarm]/60)*60+(opts.alarm[alarm]%60+60-d)%60;
        else opts.enabled^=1<<alarm;
        break;
    case Maze:case Space:
        if(game.ended || page==Maze){game=Games{};gesture=now;}
        else if(!d)game.fire();
        break;
    case Profiles:
        opts.profile=(opts.profile+(d?d:1)+4)%4;save();Console::signal(2);break;
    case Gestures:opts.motion=!opts.motion;save();break;
    case Link:
        if(d){opts.separation=!opts.separation;save();}
        else if(!p->isConnected() && (!retryAt || now-retryAt>10000) && ConMan.rediscover(true))retryAt=now;
        break;
    case Power:edit^=1;break;
    case Pointer:case Slides:
        remoteKey=page==Pointer?1:d<0?2:d>0?3:4;
        if(remoteOK){clicked=now;if(page==Slides)slide=(slide+(d<0?2:1))%3;}
        break;
    default:leave();break;
    }
}
void Station::remote(uint32_t now){
    static char line[50];static unsigned len=0;
    if(now-remoteAt>1200){remoteOK=false;remoteKey=0;}
    static uint32_t ready=0;
    if(!remoteOK && now-ready>600){printf("PAD READY\n");fflush(stdout);ready=now;}
    char buf[64];int n=read(STDIN_FILENO,buf,sizeof(buf));
    for(int i=0;i<n;i++){
        if(buf[i]!='\n'){if(len<sizeof(line)-1)line[len++]=buf[i];continue;}
        line[len]=0;len=0;
        if(strncmp(line,"PAD ",4) || strlen(line)!=36 || strspn(line+4,"0123456789abcdef")!=32)continue;
        int x=0,y=0;
        if(page==Pointer){
            if(fabsf(spin)>.06f)x=std::clamp(int(-spin*29),-75,75);
            if(fabsf(turn)>.06f)y=std::clamp(int(turn*29),-75,75);
        }
        if(x || y)activity=now;
        char msg[72],sig[65];
        snprintf(msg,sizeof(msg),"PAD3 %.32s %d %d %d",line+4,x,y,remoteKey);
        (void)sig;
        remoteAt=now;remoteOK=true;remoteKey=0;
    }
}
void Station::loop(){
    uint32_t now=nowMs();
    if(page==Horizon && sample!=attitude.last){
        auto cfg=static_cast<Settings*>(Services.get(Service::Settings));
        attitude.step(sample,pitch,roll,normal,spin,turn,twistZ,cfg && cfg->get().screenRotate);
    }
    Event e{};
    while(queue.get(e,0)){
        auto k=*static_cast<Input::Data*>(e.data);free(e.data);
        if(k.action==Input::Data::Release){
            if(k.btn==Input::Select && hold){
                hold=false;gesture=now;
                if(now-pressed>=420)adjust=true;
                else handle(Input::Select,now);
            }
            continue;
        }
        activity=now;
        if(k.btn==Input::Alt){
            if(adjust){adjust=hold=false;gesture=now;continue;}
            if(active && page!=Tape){leave();continue;}
            transition([](){return std::make_unique<MainMenu>();});return;
        }
        if(page==Tape && active && k.btn==Input::Select){
            if(adjust){adjust=false;gesture=now;continue;}
            hold=true;pressed=now;continue;
        }
        if(hold)continue;
        if(adjust){
            if(k.btn==Input::Up || k.btn==Input::Down){
                handset()->volume(k.btn==Input::Up);clicked=now;
            }
            continue;
        }
        handle(k.btn,now);
    }
    if(active && page==Motion){
        bool before=FieldWalk::busy();
        FieldWalk::tick(now);
        if(before && !FieldWalk::busy())autoSleep(true);
    }
    if(active && (page==Pointer || page==Slides))remote(now);
    if(active && now-activity>180000){if(page==Tape)adjust=hold=false;else leave();}
    if(now-last<(active || now-reveal.stamp<220?40u:105u))return;
    if(active && !hold && !adjust && opts.motion && page==Tape && fabsf(spin)>3.2f && now-gesture>1150){
        if(spin<0)handset()->doMediaNext();else handset()->doMediaPrev();gesture=now;
    }
    if(active && page!=Tape && page!=Motion && opts.motion && page!=Space && page!=Maze && page!=Alarms && impact>2.5f && now-shook>110){
        if(now-shook>450)shakes=0;
        shook=now;if(++shakes>=3)leave();
    }
    draw(now);last=now;
}
void Station::draw(uint32_t now){
    int t=(now/80)%60000;
    char buf[52]{};
    constexpr int sets[]={Prints::Moss,Prints::Saffron,Prints::Steel,Prints::Plum,Prints::Horizon,Prints::Teal,Prints::Marine,Prints::Space,Prints::Saffron,Prints::Moss,Prints::Ember,Prints::Indigo,Prints::Candy,Prints::Teal,Prints::AfterDark};
    s.clear(sets[page]);s.sky(t);
    const char* hint="SELECT OPEN";
    auto p=handset();
    switch(page){
    case Tape:{
        auto m=p->tape();
        bool play=p->getMediaState()==MediaState::Playing;
        float elapsed=m.elapsed+(play?(now-m.sampled)*.001f*m.rate:0);
        s.tape(play?t:0,m.duration>0?elapsed/m.duration:0);
        s.rect(0,82,128,24,0);ticker(s,83,m.title.empty()?"NO TRACK":m.title,now/330,5);
        ticker(s,95,m.artist.empty()?"IPHONE / AMS":m.artist,now/370,11);
        if(active && (adjust || (hold && now-pressed>=420))){
            s.rect(4,66,120,40,1);
            for(int i=0;i<20;i++){
                int h=4+i;
                int c=m.volume<0?((t/2)%20==i?5:3):i*5<m.volume?(i<13?11:i<17?6:7):2;
                s.rect(9+i*5,95-h,4,h,c);
            }
            if(m.volume>=0)snprintf(buf,sizeof(buf),"VOLUME %d%%",m.volume);
            else strcpy(buf,"IPHONE VOLUME");
            s.center(96,buf,5);
        }
        if(adjust && clicked && now-clicked<240)s.rect(7,68,112,2,6);
        hint=adjust?"ROCK / SEL DONE":hold && now-pressed>=420?"RELEASE FOR VOL":play?"PAUSE / HOLD VOL":"PLAY / HOLD VOL";break;
    }
    case Focus:{
        int remaining=timerEnd?std::max<int64_t>(0,(timerEnd-esp_timer_get_time()+999999)/1000000):(timerMode?300:1500);
        if(timerMode)s.paper=Prints::Indigo;
        s.clockFace(remaining,t);s.box(18,89,92,14,0);s.center(91,timerMode?"BREAK / 05 MIN":"WORK / 25 MIN",5);
        if(timerEnd)s.disk(64+int(42*cosf(t*.08f)),65-int(fabsf(42*sinf(t*.08f))),2,11);
        hint=timerEnd?"SELECT CANCEL":"ROCK MODE / SEL GO";break;
    }
    case Chrono:{
        unsigned ms=total+(started?now-started:0);
        // Photofinish timing strip with independent lap memory.
        s.rect(0,15,128,92,0);
        for(int i=0;i<7;i++)for(int j=0;j<2;j++)for(int edge:{3,97})
            if((i+j)%2)s.rect(edge+4*i,18+4*j,4,4,5);
        s.center(18,started?"RUNNING":ms?"STOPPED":"READY",started?11:6);
        s.panel(4,29,120,31,3,1);
        snprintf(buf,sizeof(buf),"%02u:%02u:%02u",ms/3600000%100,ms/60000%60,ms/1000%60);
        s.text(9,36,buf,5,2);
        snprintf(buf,sizeof(buf),"%02u",ms/10%100);s.text(107,42,buf,6);
        for(int i=0;i<50;i++)s.rect(13+2*i,55,1,2,unsigned(i*20)<ms%1000?7:3);
        int tick=(ms/14)%152-12;
        for(int i=0;i<4;i++)s.rect(0,63+i*4,128,1,i==3?4:2);
        s.rect(tick-10,69,20,4,7);s.rect(tick-3,66,7,4,6);
        s.rect(tick-10,65,2,4,5);s.rect(tick-12,64,5,2,5);s.rect(tick+8,71,4,2,5);
        for(int x:{tick-6,tick+6}){s.disk(x,73,3,0);s.disk(x,73,1,5);}
        if(!lapCount)s.center(87,"NO LAPS",4);
        for(int i=0;i<3 && i<lapCount;i++){
            snprintf(buf,sizeof(buf),"L%02d %02u:%02u:%02u.%02u",(lapCount-i)%100,unsigned(laps[i])/3600000%100,unsigned(laps[i])/60000%60,unsigned(laps[i])/1000%60,unsigned(laps[i])/10%100);
            s.center(78+i*10,buf,i?4:11);
        }
        hint=started?"SEL STOP / LEFT LAP":"SEL GO / RIGHT CLR";break;
    }
    case Alarms:{
        int v=opts.alarm[alarm];
        for(int i=0;i<3;i++){
            int x=5+i*40;
            s.box(x,20,38,15,i==alarm?5:2);s.disk(x+7,27,3,opts.enabled&(1<<i)?11:3);
            snprintf(buf,sizeof(buf),"0%d",i+1);s.text(x+17,23,buf,i==alarm?0:5);
        }
        s.panel(5,39,118,45,4,1);
        for(int j=0;j<2;j++){
            int x=10+j*57;
            s.box(x,44,51,33,edit==1+j?6:5);
            snprintf(buf,sizeof(buf),"%02d",j==0?v/60:v%60);s.text(x+8,47,buf,0,3);
            s.rect(x,60,51,1,3);s.rect(x,58,2,5,0);s.rect(x+49,58,2,5,0);
        }
        for(int y:{54,66})s.rect(63,y,2,2,t%12<6?11:3);
        bool on=opts.enabled&(1<<alarm);
        int dx=on?int(2*sin(t*.42)):0;
        s.disk(21+dx,94,4,on?6:3);s.rect(17+dx,94,9,5,on?6:3);s.rect(15+dx,98,13,1,5);s.rect(20+dx,100,3,1,5);
        s.box(37,88,72,16,edit==3?6:1);s.text(45,91,on?"DAILY ON":"DAILY OFF",edit==3?0:on?11:5);
        hint=edit==1?"HOUR / SEL NEXT":edit==2?"MINUTE / SEL NEXT":edit==3?"ON/OFF  SEL SAVE":"ROCK SLOT / SEL EDIT";break;
    }
    case Horizon:
        if(attitude.valid() && now-sample<240){
            s.horizon(attitude.bank,attitude.elevation);
            snprintf(buf,sizeof(buf),"BANK %+d  EL %+d",int(lroundf(attitude.bank*57.29578f)),int(lroundf(attitude.elevation*57.29578f)));
        }else{
            s.ring(64,59,30,4);s.rect(44,39,40,40,1);s.box(44,39,40,40,6);
            s.center(55,"UP",5);strcpy(buf,"HOLD FACE UPRIGHT");
        }
        hint=buf;break;
    case Motion:{
        if(active){hint=FieldWalk::draw(s,now);break;}
        s.rect(0,15,128,93,1);
        for(int i=0;i<13;i++){int x=i*12-(t%12),h=10+(i*7)%23;s.rect(x,58-h,10,h,2);}
        s.rect(0,58,128,1,11);
        int q=t%12,j=22+q%3/2;
        for(int dir:{1,-1}){
            int d=dir*int(9*sinf(q*.5236f));
            for(int k=0;k<3;k++){
                s.line(22+k,43,26+d/2+k,49,dir>0?6:4);
                s.line(26+d/2+k,49,21+d+k,56-abs(d)/4,dir>0?6:4);
                s.line(26+k,34,24-d/2+k,40,dir>0?5:10);
                s.line(24-d/2+k,40,23-d+k,35,dir>0?5:10);
            }
        }
        s.disk(31,j+4,4,5);for(int a=0;a<6;a++)s.line(26+a,32,20+a,44,11);
        s.box(44,20,80,34,0);snprintf(buf,sizeof(buf),"%u",unsigned(steps));s.right(117,24,"STEPS",4);
        int z=strlen(buf)>6?1:2;s.text(117-int(strlen(buf))*6*z,35,buf,5,z);
        unsigned top=1;for(auto n:history)top=std::max(top,unsigned(n));
        for(int i=0;i<12;i++){int h=1+28*history[11-i]/top;s.rect(6+10*i,91-h,7,h,i==11?7:10);s.rect(6+10*i,91-h,7,1,i==11?6:11);}
        snprintf(buf,sizeof(buf),"EST %u M / IMU",unsigned(steps*.74f));s.center(95,buf,5);
        if(!FieldWalk::counterOK()){s.rect(0,92,128,14,0);s.center(95,"SENSOR UNAVAILABLE",7);}
        hint="5 MIN PER BAR";break;
    }
    case Maze:
        break;
    case Space:
        game.asteroids(s,std::clamp(-spin*.38f,-1.f,1.f),active,t);hint=game.ended?"HIT / ROCK RETRY":"TWIST / SEL FIRE";break;
    case Light:{
        s.disk(64,61,43,3);s.disk(64,61,40,0);
        for(int r=36;r>=12;r-=4)s.ring(64,61,r,r%8?6:14);
        for(int j=0;j<12;j++){
            float a=j*.5236f+t*.014f;
            s.line(64+int(13*cosf(a)),61+int(13*sinf(a)),64+int(32*cosf(a+.5f)),61+int(32*sinf(a+.5f)),5);
        }
        s.disk(64,61,11,6);s.disk(64,61,8,13);hint="BACK TO EXIT";break;
    }
    case Power:{
        auto bat=static_cast<Battery*>(Services.get(Service::Battery));
        int pct=bat?bat->getPerc():0;
        s.panel(7,22,114,60,4,1);
        for(int j=0;j<4;j++){
            int x=12+j*17;
            s.rect(x+4,28,6,4,5);s.box(x,31,14,42,0);
            int level=std::clamp(pct-j*25,0,25);
            for(int i=0;i<10;i++){
                int c=i*25<level*10?(pct<20?7:i<3?10:11):2;
                s.rect(x+2,68-4*i,10,3,c);
                if(c!=2 && (i+j+t/2)%14==0)s.rect(x+2,68-4*i,10,1,12);
            }
        }
        for(int i=0;i<8;i++){s.rect(94-i/2,31+i,8,1,6);s.rect(96-i/2,39+i,7-i,1,6);}
        snprintf(buf,sizeof(buf),"%d%%",pct);s.right(114,51,buf,5);
        for(int i=0;i<6;i++)s.rect(83+i*5,67,3,4,i<t/3%7?6:3);
        auto sm=static_cast<SleepMan*>(Services.get(Service::Sleep));
        if(edit && sm){
            auto up=uint64_t(esp_timer_get_time()/1000);
            snprintf(buf,sizeof(buf),"ON %us / %u LIFTS",unsigned((up-std::min(up,sm->asleepMs))/1000),sm->lifts);
        }else snprintf(buf,sizeof(buf),"UP %u MIN",unsigned(minutes));s.box(5,87,118,16,1);s.center(90,buf,5);
        if(!edit && t%60>=40)strcpy(buf,"ROCK / WAKE STATS");else if(edit)strcpy(buf,"SINCE BOOT / ROCK");else if(runtime)snprintf(buf,sizeof(buf),"EST %u MIN LEFT",unsigned(runtime));else strcpy(buf,"RUNTIME SAMPLING");
        hint=buf;break;
    }
    case Profiles:case Gestures:case Link:{
        bool linked=p->isConnected();
        if(page==Profiles){
            s.panel(6,20,116,63,5,1);for(int i=0;i<12;i++)s.rect(14+i*8,74,6,3,opts.profile && i<t%14?(i<7?11:i<10?6:7):2);
            for(int i=0;i<6;i++){
                int x=18+16*i;
                s.rect(x,32,3,37,3);
                for(int j=0;j<6;j++)s.rect(x+4,34+6*j,3,1,4);
                int h=opts.profile==0?61:opts.profile==3?54:34+int(24*fabsf(sinf(.13f*t+i)));
                s.rect(x-4,h,12,8,i<3?11:i==3?6:7);s.rect(x-3,h+3,10,1,0);
            }
        }else if(page==Gestures){
            for(int j=0;j<5;j++)s.line(26,63+4*j,97,31+4*j,3);
            for(int j=0;j<3;j++){
                int q=5*j+t%5;
                s.line(19-q/2,35,28-q/2,26,11);s.line(101+q/2,65,92+q/2,74,6);
            }
            s.rect(48,21,30,63,4);s.rect(43,31,40,43,5);s.rect(46,35,34,35,0);
            for(int i=0;i<30;i++){
                int y=52+int(10*sinf(i*.22f+t*.16f));
                s.rect(48+i,y,1,2,11);
                if(i%5==0)s.pt(48+i,52,4);
            }
            s.rect(48+t%30,37,1,30,6);
        }else s.robot(t,linked?0:2);
        s.rect(4,88,120,15,0);
        s.center(91,page==Profiles?modes[opts.profile]:page==Gestures?(opts.motion?"MOTION ON":"MOTION OFF"):(linked?"CONNECTED":retryAt && now-retryAt<10000?"RECONNECTING":ConMan.hasTransport()?"BT / NO ALERTS":"OFFLINE"),6);
        hint=page==Profiles?"ROCK TO MIX":page==Gestures?"ROCK TO TOGGLE":!linked?(retryAt && now-retryAt<10000?"CHECK IPHONE BT":"TAP TO RECONNECT"):opts.separation?"ROCK / LOSS ON":"ROCK / LOSS OFF";break;
    }
    case Pointer:case Slides:{
        if(page==Pointer){
            s.panel(6,19,116,66,4,0);
            for(int i=0;i<6;i++)s.rect(10,26+10*i,108,1,1);
            for(int i=0;i<11;i++)s.rect(14+10*i,23,1,58,1);
            int u=active?std::clamp(57-int(spin*12),15,94):55+int(29*sinf(t*.13f));
            int v=active?std::clamp(42+int(turn*8),26,57):42+int(14*cosf(t*.09f));
            s.rect(11,v,105,1,10);s.rect(u,22,1,58,10);
            if(now-clicked<500)s.ring(u,v,2+(now-clicked)/30,6);
            for(int j=0;j<16;j++)s.rect(u,v+j,j+1,1,5);
            for(int i=0;i<3;i++)s.line(u+5+i,v+11,u+11+i,v+21,6);
            s.rect(14,26,17,2,7);s.rect(14,30,8,2,11);
        }else{
            s.rect(0,22,128,60,1);
            for(int y:{23,76})for(int i=0;i<16;i++)s.rect(8*i+1,y,5,4,5);
            for(int i:{-1,0,1}){
                int x=24+86*i;
                s.box(x,30,80,43,2);
                int q=((active?slide:t/24)+i+3)%3;
                if(q==0){
                    s.disk(x+19,51,13,6);s.disk(x+19,51,7,2);
                    s.rect(x+35,41,34,4,5);for(int j=0;j<4;j++)s.rect(x+35,49+j*4,29-j*3,2,j?4:11);
                }else if(q==1){
                    for(int j=0;j<7;j++){int h=9+(5*j)%22;s.rect(x+7+j*10,67-h,7,h,j<3?11:j<5?6:7);}
                }else{
                    s.disk(x+51,46,10,7);s.wedge(x+30,38,0,24,29,10);s.wedge(x+51,48,0,18,19,11);
                }
            }
        }
        s.box(4,88,120,15,0);s.center(91,active?(remoteOK?"USB / LINKED":"USB / WAIT"):"USB / MAC",6);
        hint=page==Pointer?"TWIST / SEL CLICK":"LEFT BACK / RT NEXT";break;
    }
    }
    if(page==Maze){game.maze(s,-roll,pitch,active,t);hint=game.ended?"DOCKED / ROCK AGAIN":"TILT / ROCK RESET";}
    s.header(page-first+1,page==Motion&&active?"FIELD WALK":names[page],active);
    s.foot(active?hint:page==Motion?"SELECT FIELD WALK":page==Link && !p->isConnected()?"SELECT RECONNECT":"ROCK / SELECT OPEN",active);
    if(page==Light && active)s.rect(0,0,128,128,13);
    reveal.display(s,pixels,page*2+int(active),now,hold || (active && page==Light),[](unsigned rgb){return lv_color_hex(rgb);});
    lv_obj_invalidate(canvas);
}

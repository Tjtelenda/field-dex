#pragma once
#include <cstdint>
#include <cstring>
struct DeckState {
    char data[15]{}, ticket[9]{},nonce[33]{},actionId[9]{},result[16]{};
    uint32_t asked=0,received=0,issued=0,feedback=0;
    bool air=false;
    bool valid=false,pending=false,busy=false;
    int target=-1;
    char want=0;
    bool fresh(uint32_t now)const{return valid && now-received<12000;}
    bool can(int i,uint32_t now)const{
        return i>=0 && i<14 && i!=12 && !busy && fresh(now) && now-received<9000 && nonce[0] && (data[i]=='0'||data[i]=='1');
    }
    void status(const char* s,uint32_t now){
        auto n=strlen(s);if(n>15)n=15;memcpy(result,s,n);result[n]=0;feedback=now;
    }
    bool accept(const char* s,unsigned n,uint32_t now){
        if(busy && n>14 && n<30 && !memcmp(s,"RES2 ",5) && !memcmp(s+5,actionId,8) && s[13]==' '){
            for(unsigned i=14;i<n;i++)if(s[i]!=' ' && (s[i]<'A'||s[i]>'Z'))return false;
            char msg[16]{};memcpy(msg,s+14,n-14);
            if(strcmp(msg,"SENT")){busy=false;status(msg,now);}
            else{status("VERIFYING",now);ticket[0]=0;}
            return false;
        }
        if(!pending||now-asked>=8500||n!=59||memcmp(s,"D2 ",3)||memcmp(s+3,ticket,8)||s[11]!=' '||s[26]!=' ')return false;
        for(int i=0;i<14;i++){
            if(!s[12+i] || !strchr(i==13?"01?JLUO":"01?",s[12+i]))return false;
        }
        for(int i=27;i<59;i++)if(!s[i]||!strchr("0123456789abcdef",s[i]))return false;
        memcpy(nonce,s+27,32);memcpy(data,s+12,14);received=now;valid=true;pending=false;
        if(busy && target>=0 && target<14 && data[target]==want){busy=false;status("CONFIRMED",now);}
        return true;
    }
};

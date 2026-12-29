#pragma once
// International Red and Blue. Validate before consuming any party indices.
// Use the order table in the verified private cartridge rather than embedding a table.
static TeamRoster partyDraft;
static int partyCount;
static bool (*readParty)(void);
static bool partyParse(const uint8_t *ram,const uint8_t *order){
 if(playing!=1&&playing!=2&&playing!=3)return false;
 unsigned sum=0;
 for(int i=0x2598;i<=0x3523;i++)sum+=ram[i];
 if((sum&255)!=255)return false;
 const uint8_t *party=ram+0x2f2c;
 int n=*party;
 if(n<1||n>6||party[n+1]!=255)return false;
 TeamRoster next={.stamp=1,.badges=__builtin_popcount(ram[0x2602])};
 for(int i=0;i<n;i++){
  const uint8_t *r=party+8+44*i;
  if(!r[0]||r[0]>190||r[0]!=party[1+i]||r[33]<1||r[33]>100)return false;
  TeamSlot *slot=next.slots+i;
  slot->id=order[r[0]-1];slot->level=r[33];slot->reserved=0xb1;
  if(!slot->id||slot->id>151||!r[8])return false;
  for(int j=0;j<4;j++){
   if(r[8+j]>165)return false;
   slot->move[j]=r[8+j];
  }
 }
 partyDraft=next;partyCount=n;
 return true;
}

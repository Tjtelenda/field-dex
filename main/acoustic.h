#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#define STEPS 30
#define BINS 12
typedef struct{int8_t x[STEPS][BINS];} print_t;
static float cs[256],sn[256],dct[12][20];
static int edge[22];
static int fingerprint(const int16_t *a,int n,print_t *out){
 if(!edge[21]){
  for(int i=0;i<256;i++){cs[i]=cosf(i*0.024543693f);sn[i]=-sinf(i*0.024543693f);}
  for(int i=0;i<22;i++)edge[i]=i+1+(int)(90*(expf(i*.11f)-1)/9.1f);
  for(int i=0;i<12;i++)for(int k=0;k<20;k++)dct[i][k]=cosf(.15707963f*(i+1)*(k+.5f));
 }
 // Measure 10 ms AC energy. Ignore isolated button clicks and reject
 // constant-level interference before comparing any command, including MultiNet.
 int frames=n/160;
 if(frames<14||frames>500)return 0;
 uint16_t energy[500],floor[64]={0};
 int max=0,second=0,third=0;
 for(int i=0;i<frames;i++){
  const int16_t *v=a+i*160;int dc=0,e=0;
  for(int j=0;j<160;j++)dc+=v[j];
  dc/=160;
  for(int j=0;j<160;j++)e+=abs(v[j]-dc);
  e/=160;energy[i]=e;
  int bin=0;while(bin<63&&e>(bin+1)*(bin+1)*2)bin++;
  floor[bin]++;
  if(e>max){third=second;second=max;max=e;}
  else if(e>second){third=second;second=e;}else if(e>third)third=e;
 }
 int quiet=0,count=0;
 while(quiet<63&&(count+=floor[quiet])<=frames/8)quiet++;
 int noise=(quiet+1)*(quiet+1)*2;
 if(third<60||third<noise*2)return 0;
 int gate=third/24;
 if(gate<noise*3/2)gate=noise*3/2;
 int first=-1,last=0,active=0;
 for(int i=1;i<frames-1;i++){
  if(energy[i]<=gate||(energy[i-1]<=gate&&energy[i+1]<=gate))continue;
  if(first<0)first=i;
  active++;last=i;
 }
 if(active<9||last-first<13)return 0;
 int left=first*160,right=(last+1)*160-1;
 float features[STEPS][BINS],avg[BINS]={0};
 for(int f=0;f<STEPS;f++){
  float re[256],im[256]={0},bands[20];
  int start=left+(right-left)*f/(STEPS-1)-128;
  for(int j=0,k=0;j<256;j++){
   int i=start+j;re[k]=(i>0&&i<n?a[i]-.97f*a[i-1]:0)*(.54f-.46f*cs[j]);
   int bit=128;while(bit&&(k&bit)){k^=bit;bit>>=1;}k^=bit;
  }
  for(int m=1;m<256;m*=2)for(int j=0;j<256;j+=2*m)for(int k=0;k<m;k++){
   int u=j+k,v=u+m,h=k*128/m;
   float x=cs[h]*re[v]-sn[h]*im[v],y=cs[h]*im[v]+sn[h]*re[v];
   re[v]=re[u]-x;im[v]=im[u]-y;re[u]+=x;im[u]+=y;
  }
  for(int j=0;j<20;j++){
   float e=1;
   for(int k=edge[j];k<edge[j+2];k++)e+=re[k]*re[k]+im[k]*im[k];
   bands[j]=logf(e);
  }
  for(int j=0;j<BINS;j++){
   float v=0;for(int k=0;k<20;k++)v+=dct[j][k]*bands[k];
   features[f][j]=v;avg[j]+=v/STEPS;
  }
 }
 for(int f=0;f<STEPS;f++)for(int j=0;j<BINS;j++){
  float v=(features[f][j]-.85f*avg[j])*3;
  out->x[f][j]=v<-120?-120:v>120?120:(int)v;
 }
 return 1;
}
static int cost(const print_t *x,const print_t *y){
 int prev[STEPS+1],cur[STEPS+1];prev[0]=0;
 for(int j=1;j<=STEPS;j++)prev[j]=999999;
 for(int i=1;i<=STEPS;i++){
  cur[0]=999999;
  for(int j=1;j<=STEPS;j++){
   if(abs(i-j)>5){cur[j]=999999;continue;}
   int v=prev[j-1];if(prev[j]+12<v)v=prev[j]+12;if(cur[j-1]+12<v)v=cur[j-1]+12;
   for(int k=0;k<BINS;k++)v+=abs(x->x[i-1][k]-y->x[j-1][k]);
   cur[j]=v;
  }
  for(int j=0;j<=STEPS;j++)prev[j]=cur[j];
 }
 return prev[STEPS];
}

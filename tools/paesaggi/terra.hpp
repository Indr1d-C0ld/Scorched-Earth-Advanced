#pragma once
#include "vga.hpp"
namespace terra {
using namespace vga;
const Profile profilo{
   {0,581},{34,575},{78,545},{120,543},{144,554},{161,553},{191,587},
   {208,635},{228,646},{245,685},{272,702},{309,695},{320,685},{343,681},{387,710},{415,716},
   {468,694},{479,694},{788,694},{799,692},{826,688},{847,680},{871,655},
   {886,649},{904,623},{918,619},{934,607},{951,605},{960,602},{971,607},{985,607},
   {1004,619},{1011,632},{1025,635},{1033,657},{1052,666},{1065,680},{1074,679},
   {1093,690},{1117,694},{1130,694},{1443,694},{1467,696},{1516,723},{1541,728},
   {1580,722},{1626,688},{1679,671},{1714,653},{1747,649},{1768,617},{1794,605},
   {1812,603},{1835,589},{1850,593},{1874,574},{1920,565}};
inline bool piazzola(int x){return (x>=479&&x<=788)||(x>=1130&&x<=1443);}
std::array<int,W> quota;
struct Malta {
  double distanza, tessera, angolo;
};
// Celle sottili disposte lungo le faglie, bordo superiore chiaro e sottosquadro scuro.
Malta sfalda(double u,double v,int seme){
  int ix=int(floor(u)),iy=int(floor(v));
  double prima=100,seconda=101,valore=0,px=0,py=0;
  for(int j=iy-1;j<=iy+1;j++)for(int i=ix-1;i<=ix+1;i++){
    double x=u-i-0.5-sample(i,j,seme)*.45, y=v-j-0.5-sample(j,i,seme+1)*.43;
    double d=std::abs(y)+std::abs(x)*.68+std::abs(y+x)*.2;
    if(d<prima){seconda=prima;prima=d;valore=sample(i,j,seme+2);px=x;py=y;}
    else seconda=min(seconda,d);
  }
  return {seconda-prima,valore,-py-px*.43};
}
int roccia(int x,int y,int d){
  const double u=x+noise(x/26.,y/17.,6)*5+noise(x/4.,y/3.,9)*1.6;
  const double v=y+noise(x/78.,y/76.,2)*9+noise(x/18.,y/23.,100)*2.1+noise(x/3.,y/3.,2)*1.4;
  const double rnd0=sample(x,y,99),bloc=sample(x/2,y/2,777);
  double vena=v+.42*u+noise(x/166.,3,8)*24;

  double pietra=noise(x/42.,vena/15.,32)*.65+noise(x/81.,vena/23.,101)+noise(x/14.,vena/7.,41)*.32;
  double suolo=17+noise(u/32.,1,41)*11+noise(u/9.,y/8.,10)*6+noise(u/3.,y/2.,15)*1.5;
  if(x>845&&x<1074)suolo*=.45;
  bool terra=d<suolo, fredda=!terra&&(pietra>.44);
  bool quarzo=!terra&&pietra<-.9;
  int lo=terra||quarzo?160:(fredda?145:129);
  bool grande=d>25&&noise(x/86.,vena/42.,7)>.1;
  double L=grande?31.:14.,K=grande?11.:7.;
  if(terra)L=6,K=5;
  auto m=sfalda(u/L,(terra?v:vena)/K,lo);
  double profondita=clamp((y-680)/360.,0.,1.);
  double base=(terra?5.8:quarzo?5.3:(fredda?6.6:5.7))-profondita*2.9;
  double lume=base+2.7*m.tessera+noise(x/60.,y/40.,17)*1.75+noise(x/10.,vena/5.,4)*1.25;
  lume+=m.angolo*3+bloc*.45+rnd0*.83;
  if(m.distanza<.078)lume-=3;
  else if(m.distanza<.22&&m.angolo>.08)lume+=2.6;
  else if(m.angolo<-.38)lume-=1;
  if(terra&&d<10)lume-=max(0.,2.-abs(d-7)*.4);
  return lo+idx(lume,0,13);
}
void estrai(Canvas& c){
  gen.seed(33631);
  for(int x=0;x<W;x++){
    int y=ir(profilo(x)+3*noise(x/10.,1,155)+1.2*noise(x/3.,1,333)+sample(x,311)*.65);
    if(piazzola(x))y=694;
    quota[x]=y;
    for(int j=y;j<H;j++)c.at(x,j)=roccia(x,j,j-y);
  }
  // Pietre emerse, facce spezzate a tre toni e luce radente.
  for(int k=0;k<610;k++){
    int x=rnd(2,W-3);
    int h=rnd(2,7);
    if(!piazzola(x)&&rnd(0,4)==0)h=rnd(8,21);
    int a=clamp(x-h,0,W-1),b=clamp(x+h,0,W-1);
    int y=*std::max_element(quota.begin()+a,quota.begin()+b)+rnd(4,44);
    if(h>7)y+=h/2;
    int w=h*rnd(8,20)/12;
    int col=rnd(0,4)?145:129;
    c.poly({{x-w,y+2},{x-w/2,y-h},{x+w/2,y-h+1},{x+w,y+h/3},{x+w/2,y+h/2+2},{x-w+2,y+h/2}},130);
    c.poly({{x-w,y},{x-w/2,y-h},{x+w/2,y-h+1},{x+w,y+h/3},{x,y+h/3+1},{x-w+2,y+h/2}},col+4);
    c.poly({{x-w,y},{x-w/2,y-h},{x+w/2,y-h+1},{x,y-h/3},{x-w/2,y+2}},col+8);
    c.poly({{x-w+1,y-1},{x-w/2,y-h},{x+w/2,y-h+1},{x-w/2,y-h/2}},col+11);
    c.line(x-w/2,y-h,x+w/3,y-h,col+13);
  }
  for(int x=0;x<W;x++){
    int y=quota[x];
    for(int j=max(0,y-30);j<y;j++)c.at(x,j)=0;
    int e=ir(9+noise(x/21.,2,12)*4+noise(x/4.,2,62)*2+sample(x,17));
    int qx=quota[min(W-1,x+6)]-quota[max(0,x-6)];
    for(int j=0;j<e;j++){
      int n=idx(186-9.*j/e-qx*.32+noise(x/5.,j*.5,93)*2+sample(x,j,62)*1.5,176,188);
      if(j==e-1)n=129;
      c.p(x,y+j,n);
    }
    for(int d=0;d<3;d++)if(rnd(0,5)==1)c.p(x,y+d,rnd(186,188));
    if(rnd(0,95)==0){ // filamenti di radici
      int px=x;
      for(int j=e,t=rnd(e+4,e+21);j<t;j++){
        px+=rnd(-1,1);
        c.p(px+1,y+j,130);c.p(px,y+j,j<t-4?164:162);
        if(rnd(0,5)==0)c.line(px+1,y+j,px+3,y+j+2,162);
      }
    }
  }
  for(int x=1;x<W-1;x++){
    int y=quota[x],h=piazzola(x)?0:rnd(0,3);
    int a=rnd(0,12);
    if(!piazzola(x)&&a==0)h+=rnd(1,4);
    if(!piazzola(x)&&a==1)h+=rnd(2,4);
    for(int j=0;j<h;j++)c.p(x,y-j-1,idx(182+j+sample(x,j)*2,179,187));
    if(h>3&&a==1){
      int flower=rnd(0,3);int col=flower==0?190:flower==1?191:flower==2?189:175;
      c.p(x,y-h,col);
      c.p(x,y-h+1,col==190?128:col==191?49:169);
      if(x>803&&x<1110)c.p(x+1,y-h,col);
    }
  }
  for(int x=0;x<W;x++)if(piazzola(x))for(int j=0;j<694;j++)c.p(x,j,0);
}
}

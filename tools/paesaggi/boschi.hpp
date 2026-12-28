#pragma once
#include "vga.hpp"
namespace boschi {
using namespace vga;

void pino(Canvas& t,int x,int y,int h,int ombra,int luce){
  int w=max(1,h/6);
  t.line(x,y,x,y-h,ombra);
  if(h<5){t.p(x,y-h,luce);return;}
  for(int j=2;j<h-1;j++){
    int q=max(0,ir(w*(j+.5)/h+(j%3)*.35-0.4));
    int a=q+(rnd(0,2)==0),b=q+(rnd(0,3)==0);
    t.span(x-a,x+b,y-h+j,ombra);
    if(rnd(0,5))t.span(x-a,x-rnd(0,1),y-h+j,luce);
    if(a>2&&rnd(0,2))t.p(x-a,y-h+j+1,luce);
  }
  t.p(x,y-h,luce);
}
const Profile distanti{
  {0,483},{130,481},{166,500},{258,500},{315,512},{457,549},{566,538},{655,555},
  {691,547},{744,533},{790,531},{889,486},{910,484},{940,508},{1076,472},
  {1123,455},{1157,475},{1186,469},{1248,526},{1291,494},{1312,504},{1340,475},
  {1380,513},{1498,501},{1536,514},{1583,486},{1649,504},{1743,461},{1920,474}};
const Profile medi{
  {0,520},{50,481},{150,543},{220,510},{304,491},{350,493},{431,536},{493,523},
  {556,526},{610,558},{653,560},{738,587},{805,560},{836,557},{895,522},{955,546},
  {1008,518},{1050,519},{1099,489},{1183,538},{1216,548},{1249,556},{1331,505},
  {1376,501},{1447,468},{1491,454},{1527,478},{1632,524},{1694,533},{1831,543},{1920,486}};
const Profile vicini{
  {0,555},{120,501},{211,569},{248,554},{316,543},{403,585},{468,535},{499,525},
  {561,543},{589,569},{634,602},{683,614},{759,635},{856,613},{896,605},
  {932,578},{959,590},{1003,570},{1028,567},{1090,541},{1150,531},{1198,548},
  {1285,515},{1354,492},{1420,455},{1490,435},{1585,483},{1642,477},{1748,537},{1825,520},{1920,495}};
const Profile bassi{
  {0,541},{117,585},{205,607},{288,586},{340,597},{427,554},{506,563},{538,581},
  {603,624},{654,651},{727,661},{819,635},{929,655},{987,644},{1039,611},{1095,592},
  {1110,574},{1157,578},{1200,599},{1299,567},{1392,535},{1484,492},{1538,483},{1603,511},{1705,568},{1920,588}};
void fianco(Canvas& t,const Profile& linea,int piano,int base,int seme){
  gen.seed(seme);
  int hmax=6+piano*3;
  for(int x=0;x<W;x++){
    int a=clamp(ir(linea(x)+3.*noise(x/14.,1,seme)+1.4*noise(x/4.,1,seme+2)),0,H-1);
    for(int y=a;y<740;y++){
      int Y=y-a;
      double u=x+y*.21;
      double luce=noise(u/48.,y/45.,seme)*1.76+noise(u/11.,y/29.,seme+5)*.81+noise(u/6.,y/11.,seme)*.62+noise(x/3.,y/7.,seme+3)*.74;
      double nebbia=clamp((Y-20)*.048,0.,5.);
      double n=base+luce+nebbia+sample(x,y,seme)*.53;
      int tinta=idx(n,base-3,base+5);
      if(Y<5&&luce>.3)tinta+=1;
      t.p(x,y,tinta);
    }
    if(rnd(0,4)!=0)pino(t,x,a+rnd(1,5),rnd(3,hmax),rnd(base-2,base),rnd(base,base+2));
  }
  for(int k=0;k<6900;k++){
    int x=rnd(0,W-1);int y=ir(linea(x))+rnd(6,80);
    int h=rnd(4,hmax+6);
    int c=idx(t.get(x,y),base-3,base+3);
    int lum=c+(rnd(0,2)==0?1:0);
    int omb=c-rnd(0,1);
    double q=noise(x/52.,y/27.,seme+11)+noise(x/13.,y/11.,seme+19)*.41;
    if(piano>=2&&q>.06&&y<605&&(y<579||x>1385||x<556)){
      lum=idx(96.+q*5.,95,102);
      omb=idx(92.+q*2.,93,96);
      if(q>.61&&rnd(0,5))lum+=2;
    }
    if(y>=linea(x)+rnd(0,7))pino(t,x,y,h,omb,lum);
  }
}
void cascina(Canvas& t,int x,int y,int w,int h,int c){
  int f=w*2/5;
  t.box(x,y-h,x+w,y,99);
  t.box(x,y-h,x+f,y,105);
  t.box(x+f+1,y-h,x+f+1,y,86);
  t.poly({{x,y-h+1},{x+f/2,y-h-f/2},{x+f,y-h+1}},106);
  t.poly({{x+f/2,y-h-f/2},{x+w-f/2,y-h-f/2},{x+w+1,y-h+1},{x+f,y-h+1}},c);
  t.line(x+f/2,y-h-f/2,x+w-f/2,y-h-f/2,36);
  t.line(x-1,y-h,x+f/2,y-h-f/2,126);
  t.line(x+f,y-h,x+w,y-h,126);
  for(int i=1;i<w-1;i+=3)for(int j=2;j<h;j+=4){
    t.p(x+i,y-j,74);
    if(h>4)t.p(x+i,y-j-1,74);
  }
  t.line(x+2,y-2,x+2,y,75);
  t.line(x-1,y,x+w+1,y,93);
}
void borgo(Canvas& t,int X,int Y,int S,int seed){
  gen.seed(seed);
  // Prato, strada a tornanti e case di un villaggio di fondovalle.
  for(int x=X-S;x<=X+S;x++){
    int k=x-X;
    int a=ir(Y+sq(double(k)/S)*49+2*noise(x/11.,1,65)+noise(x/4.,2,30));
    int b=ir(Y+52+noise(x/16.,25)*4);
    for(int y=a;y<=b;y++){
      double n=noise(x/27.,y/4.,21)*1.27+noise(x/7.,y/2.,17)+sample(x,y,21)*.75;
      int c=idx(102-(y-a)*.10+n,94,105);
      if(y-a<6)c=idx(112.+n,110,115);
      t.p(x,y,c);
    }
  }
  int x=X+19,y=Y+4;
  for(int j=0;j<4;j++){
    int xx=X+rnd(-70,40),yy=y+rnd(4,9);
    t.line(x,y,xx,yy,103);t.line(x,y+1,xx,yy+1,104);
    x=xx;y=yy;
  }
  for(int k=0;k<155;k++){
    int x=X+rnd(-S,S);
    int y=ir(Y+sq(double(x-X)/S)*49)+rnd(-1,15);
    if(abs(x-X)>53||y<Y+4)pino(t,x,y,rnd(6,20),rnd(74,76),rnd(94,99));
  }
  for(int k=-45;k<54;){
    int w=rnd(7,16);
    cascina(t,X+k,Y+4+rnd(0,2),w,rnd(5,9),rnd(126,128));
    k+=w+rnd(0,3);
  }
  int u=X+10,l=Y+5;
  cascina(t,u-21,l,34,11,127);
  // Campanile in pietra chiara e tetto d'ardesia.
  t.box(u-4,l-29,u+4,l,86);
  t.box(u-4,l-29,u,l,106);
  t.line(u-4,l-27,u+4,l-27,86);
  t.box(u-3,l-25,u-2,l-22,74);t.box(u+1,l-25,u+2,l-22,76);
  t.line(u-5,l-20,u+4,l-20,102);
  t.poly({{u-6,l-29},{u,l-46},{u+6,l-29}},74);
  t.poly({{u-5,l-29},{u,l-46},{u,l-29}},61);
  t.line(u,l-46,u,l-50,74);t.line(u-1,l-49,u+1,l-49,74);
  t.p(u,l-50,68);
  for(int j=0;j<12;j++){
    int x=X+rnd(-65,58);
    int d=ir(sq(double(x-X)/S)*30);
    int y=Y+12+rnd(-3,6)+d;
    if(j%2)pino(t,x,y,rnd(7,14),94,96);
    else cascina(t,x,y,rnd(6,14),rnd(3,6),rnd(126,128));
  }
  for(int j=0;j<213;j++){
    int x=X+rnd(-S,S),y=Y+ir(sq(double(x-X)/S)*26)+rnd(26,50);
    pino(t,x,y,rnd(6,16),rnd(76,80),rnd(79,81));
  }
}
void laghetto(Canvas& t){
  gen.seed(125);
  for(int y=633;y<H;y++){
    for(int x=0;x<W;x++){
      double bordo=652.+noise(x/96.,3)*14+noise(x/8.,4)*1.5;
      if(y<bordo)continue;
      double brill=noise(x/125.,y/15.,64)*.47+noise(x/6.,y/1.,528)*.44;
      int c=idx(123.-.024*(y-bordo)+brill+noise(x/28.,y/40.,77)*.51,119,124);
      if(y>740)c=idx(80.-.036*(y-740)+brill,74,80);
      if(y<bordo+2)c=124;
      t.p(x,y,c);
    }
  }
  for(int i=0;i<680;i++){
    int x=rnd(1,W-1),y=rnd(656,817);int c=rnd(121,125);if(t.get(x,y)<119||t.get(x,y)>125)continue;
    if(y<694&&c==125)c=123;
    t.span(x,x+rnd(2,15),y,c);
  }
}
#include "quinta.hpp"
void valle(Canvas& t){
  fianco(t,distanti,0,79,527);
  fianco(t,medi,1,77,340);
  fianco(t,vicini,2,75,15);
  fianco(t,bassi,3,77,38);
  laghetto(t);
  quinta(t);
}
}

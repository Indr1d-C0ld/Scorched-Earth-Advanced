// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "vga.hpp"
namespace rame {
using namespace vga;
constexpr int soleX=1094,soleY=475,raggio=43,orizzonte=529;
// Questi indici sorgente sono assenti dai pixel della valle e dal suolo.
constexpr int liberi[]={26,27,28,29,57,69,70,87,88,89,90,91,107,108,109,115,116,117,118,143,144,159,174};
constexpr uint32_t toni[]={
 0x384784,0x514b8c,0x67528b,0x885188,0xad527d,0xcc5773,0xe55c67,0xf56758,
 0xff7b51,0xff9852,0xffaf5e,0xffca76,0xffdf97,
 0x15325a,0x184365,0x225578,0x356682,0x527492,0x837293,0xb97289,0xdd777a,0xf49375,0xffb377
};
inline auto tavolozza(){
 std::array<uint32_t,192> pal;
 std::copy_n(colors,192,pal.begin());
 static_assert(std::size(liberi)==std::size(toni));
 for(size_t i=0;i<std::size(liberi);i++)pal[liberi[i]]=toni[i];
 return pal;
}
template<size_t N>int tinta(const int(&scala)[N],double v){return scala[idx(v,0,int(N)-1)];}
inline double gauss(double u){return exp(-u*u);}
void vespro(Canvas& t){
 constexpr int f[]={1,2,3,4,26,27,28,29,57,69,70,87,88,89,90,91,107,39,40,41};
 for(int y=0;y<orizzonte;y++)for(int x=0;x<W;x++){
   double a=gauss((x-soleX)/490.)*gauss((y-soleY)/172.);
   double d=std::hypot(double(x-soleX),double(y-soleY));
   double col=.7+y*.018+max(0.,(y-235)*.014)+a*2.7+gauss(d/105.)*3.1;
   col+=.91*dither(x,y)+.14*noise(x/93.,y/8.);
   int c=tinta(f,col);
   if(d<raggio+.25) c=y<soleY+7?71:y<soleY+22?41:y<soleY+33?40:39;
   t.p(x,y,c);
 }
}
// Dorsali delle nubi scolpite in masse. Rame e oro segnano i lembi bassi.
void banco(Canvas& t,int x,int y,int larg,int alt,int seed,int inclinazione){
 gen.seed(seed);
 constexpr int ombra[]={42,43,44,45,46,29,57,69,70,63,64,65,66,67};
 for(int j=0;j<46;j++){
   int u=rnd(0,larg);
   double k=std::sin(u*3.141592/larg);
   int cx=x+u,cy=y+u*inclinazione/larg-ir(alt*k*.08)+rnd(-alt/6,alt/8);
   int h=max(3,ir(alt*(.1+.77*k)*rnd(26,100)/100.));
   int w=rnd(h,3*h)+rnd(3,larg/12);
   for(int a=-w;a<=w;a++){
     int X=cx+a;
     double z=sqrt(max(0.,1.-sq(double(a)/w)));
     double n=noise(X/13.,j,seed)*.10+noise(X/4.,j,seed)*.06+noise(X/1.7,j)*.035;
     int top=cy-ir(h*(z+n)),low=cy+ir(h*(.16*z-n*.4));
     for(int Y=top;Y<=low;Y++){
       double b=double(Y-top)/max(1,low-top);
       double e=double(a)/w*(cx<soleX?1:-1);
       double tono=1.5+(y-130)*.011+b*2.8+e*.72+.67*noise(X/11.,Y/4.,seed)+.26*noise(X/3.,Y/1.5);
       if(Y<=top+1)tono+=e>.1?1.8:0.;
       if(low-Y<2)tono+=1.75+(e>0);
       if(Y==low&&e>.2)tono+=1.3;
       if(X<0||X>=W||Y<0||Y>=orizzonte)continue;
       t.p(X,Y,tinta(ombra,tono+.4*dither(X,Y)));
     }
   }
 }
 for(int j=0;j<48;j++){
   int a=rnd(-larg/8,larg),Y=y+a*inclinazione/larg+rnd(-alt/5,alt/3);
   int c=tinta(ombra,rnd(5,9)+(y>390));
   int len=rnd(7,larg/3);
   for(int k=0;k<len;k++)if(sample(k,Y,seed)>.75||k<len*.8)t.p(x+a+k,Y+k*inclinazione/larg,c);
 }
}
void cielo(Canvas& t){
 vespro(t);
 banco(t,120,143,557,61,24,-19);
 banco(t,1129,179,379,37,11,15);
 banco(t,1410,269,488,97,48,31);
 banco(t,-80,363,583,112,22,-18);
 banco(t,411,402,245,39,19,-9);
 banco(t,513,233,324,35,94,-13);
 banco(t,702,324,227,29,42,-7);
 banco(t,1198,394,353,64,52,16);
 banco(t,1596,450,322,37,33,10);
 banco(t,834,454,119,13,91,0);
 banco(t,1174,454,109,11,54,0);
 // Velo di umidità davanti al sole basso, poche fenditure allineate.
 gen.seed(721);
 for(int j=0;j<55;j++){
   int x=rnd(885,1180),y=rnd(473,522),w=rnd(8,160);
   if(y<495&&j%6)continue;
   for(int u=0;u<w;u++){
     int X=x+u;
     int c=t.get(X,y);
     bool disco=c==71||c==40||c==41||c==39;
     if(sample(u,j)>.7||(u>w/6&&u<w*5/6))t.p(X,y,disco?107:j%2?174:90);
   }
 }
}
void mare(Canvas& t){
 constexpr int acqua[]={72,108,109,115,116,117,118,143,144,159,174,90,91,107,39,40,41};
 gen.seed(37);
 for(int y=orizzonte;y<H;y++){
   double k=double(y-orizzonte),q=std::sqrt(k+1);
   double scia=sample(y/2,8)*q*1.1+sample(y,14)*q;
   for(int x=0;x<W;x++){
     double d=x-soleX;
     double onda=1.4*noise(x/(4+q*.5),y*.89,22)+noise(x/42.,y/2.,18)+.6*sample(x/2,y,42);
     double riflesso=gauss((d+scia)/(22+q*2.8));
     double foschia=3.0*exp(-k/27.);
     double tono=3.95+foschia+2.62*gauss(d/345.)-.013*k+onda;
     tono+=riflesso*(4.4+3.1*noise(x/22.,y*1.32,54)+1.2*sample(y,83));
     int c=tinta(acqua,tono+.37*dither(x,y));
     t.p(x,y,c);
   }
 }
 // Frange di spuma, con profili meno fitti e più larghi in primo piano.
 for(int i=0;i<6200;i++){
   int x=rnd(0,W-1),y=rnd(orizzonte+1,H-1);
   double q=std::sqrt(y-orizzonte);
   int len=rnd(2,5+ir(q));
   bool zona=abs(x-soleX)<330;
   int c=zona?acqua[rnd(6,9)]:acqua[rnd(3,5)];
   if(y>780)c=acqua[rnd(1,3)];
   t.span(x,x+len,y,c);
   if(i%4==0)t.span(x+len/2,x+len+4,y+1,zona?117:115);
 }
 for(int i=0;i<890;i++){
   int y=rnd(orizzonte+1,879),k=y-orizzonte;
   int x=soleX+ir((sample(i,67)+sample(y,39)*.3)*std::sqrt(k+3)*rnd(2,11));
   int l=rnd(1,5+k/15);int c=acqua[rnd(11,16)];
   if(abs(x-soleX)>40+std::sqrt(k)*2)c=acqua[rnd(7,12)];
   t.span(x,x+l,y,c);
   if(i%5==0)t.span(x+3,x+l+4,y+1,174);
 }
}
} // namespace rame

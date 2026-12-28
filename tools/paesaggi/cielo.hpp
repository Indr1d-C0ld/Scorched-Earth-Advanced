#pragma once
#include "vga.hpp"
namespace cielo {
using namespace vga;

void cielo(Canvas& t){
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    double lum=y*.031+1.6+max(0.,(y-275)*.029)+(870.-x)/1200.+.82*dither(x,y);
    t.at(x,y)=idx(lum,1,27);
  }
  gen.seed(18);
  // Sfilacci lunghi sottovento.
  for(int i=0;i<136;i++){
    int x=rnd(0,W-1),y=rnd(140,506),w=rnd(24,240);
    if(rnd(0,4)!=0&&y<362)continue;
    int a=t.get(x,y);
    for(int u=0;u<w;u++){
      int Y=ir(y-u*.079+noise((x+u)/19.,y)*1.44);
      if(sample(u,y,i)<.3&&a<=23)t.p(x+u,Y,a+3);
      if(sample(u,y,49)<-.32&&a<=23)t.p(x+u,Y+1,a+2);
    }
  }
}
void nube(Canvas& t,int x,int y,int w,int h,int seed){
  // Incudini e cirri sparsi. Le parti inferiori scivolano in nastri violetti.
  gen.seed(seed);
  double S=ir(h*.7);
  for(int j=0;j<15;j++){
    int xx=x+rnd(-w/4,3*w/4),yy=y+rnd(-h/12,h/5);
    int l=rnd(w/16,w/2);
    int tinta=rnd(31,35);
    int sp=rnd(1,max(1,h/16));
    for(int i=0;i<l;i++){
      double u=double(i)/l;
      int Y=ir(yy-.035*(xx+i-x)+noise((xx+i)/13.,j)*1.48);
      if(sample(i,j)>-.93)t.p(xx+i,Y,tinta);
      if(u>.3&&u<.72)t.span(xx+i,xx+i,Y+1,tinta+1);
      if(u>.5&&u<.97)for(int k=2;k<sp;k++)t.p(xx+i,Y+k,tinta+1);
    }
  }
  for(int j=0;j<32;j++){
    int cx=rnd(0,w);
    double p=std::sin(cx*3.14159/w);
    int hh=max(2,ir(rnd(3,10)*S*.1*(.20+p*.56+.42*noise(cx/60.,1,seed)+.26)));
    int ww=rnd(hh,hh*2);
    int yy=ir(y-rnd(0,hh/3)+h*.17*(1-p)-h*.22*p);
    for(int u=-ww;u<=ww;u++){
      int X=x+cx+u;
      int Y=ir(yy-.035*(X-x));
      double z=sqrt(max(0.,1.-sq(double(u)/ww)));
      double n=noise(X/6.,j,seed)*.052*hh+noise(X/2.5,j,seed)*.052*hh;
      int a=ir(Y-z*hh+n),b=ir(Y+z*hh*.34+.65*n);
      for(int l=a;l<=b;l++){
        double r=double(l-a)/max(b-a,1);
        double uv=double(u)/ww;
        double shade=39.12-r*6.8-uv*3.1+noise(X/10.,l/5.,seed)*1.62+noise(X/4.,l/2.,seed+5)*.8+sample(X,l)*.48;
        if(l>=b-1)shade=33.5+.55*noise(X/20.,j);
        if(l<=a+1&&u<ww*.36)shade+=1.2;
        if(r>.93&&sample(X,l,34)>.63)continue;
        int old=t.get(X,l);
        if(old>=35&&r>.47&&l<Y)continue;
        t.p(X,l,idx(shade,30,41));
      }
    }
  }
}
void atmosfera(Canvas& t){
  cielo(t);
  nube(t,-23,273,241,74,39);
  nube(t,255,281,256,60,8);
  nube(t,1088,123,371,24,15);
  nube(t,1562,314,333,67,112);
  nube(t,1681,213,284,120,64);
  nube(t,444,408,284,58,552);
   nube(t,721,357,201,22,42);
  nube(t,1189,299,354,48,6);
  nube(t,437,474,263,18,639);
  nube(t,245,391,272,32,55);
  nube(t,1354,415,256,28,291);
}
} // namespace cielo

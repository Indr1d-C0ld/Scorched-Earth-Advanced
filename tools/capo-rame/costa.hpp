// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "tramonto.hpp"
namespace rame {
void isole(Canvas& t,const Profile& linea,int a,int b,int y,int c,int seed){
 for(int x=a;x<=b;x++){
   int top=ir(linea(x)+3*noise(x/7.,seed)+1.55*sample(x,seed));
   for(int v=top;v<=y;v++)t.p(x,v,c+int((v-top)>4&&noise((x+v*.45)/13.,v/13.,seed)>.44));
   if(top<y&&linea(x-5)>linea(x)+2)t.p(x,top,62);
   if(x%2==0&&top<y-8)t.span(x,x+3,y+1+int(hash(x)%5),c);
 }
}
void distanza(Canvas& t){
 isole(t,{{0,460},{220,428},{314,465},{427,441},{570,505},{665,505},{746,481},{823,490},{867,512},{907,517},{956,532}},0,956,529,57,38);
 isole(t,{{1190,531},{1274,513},{1294,494},{1316,488},{1341,494},{1401,469},{1478,451},{1539,480},{1684,442},{1721,416},{1920,442}},1190,W-1,529,57,41);
 isole(t,{{0,447},{80,420},{170,455},{320,505},{462,460},{620,484},{674,527}},0,674,533,46,87);
 isole(t,{{1276,533},{1334,520},{1397,513},{1422,494},{1448,490},{1515,511},{1557,513},{1678,430},{1810,441},{1920,422}},1276,W-1,532,46,29);
 for(int i=0;i<93;i++){
   int x=rnd(0,W-1),y=rnd(524,536);
   if(x<983||x>1229)t.span(x,x+rnd(2,24),y,rnd(0,1)?118:143);
 }
}
inline std::array<int,W> quota{};
void scoglio(Canvas& t,const Profile& linea,int a,int b,int base,int seed,bool erba=true){
 constexpr int f[]={108,42,43,44,45,46,47,48,59,61,63,65};
 for(int x=a;x<=b;x++){
   const int Y=base+ir(4*noise(x/38.,1,seed)+2*noise(x/12.,1,seed)+sample(x,2));
   const int top=ir(linea(x)+3*noise(x/12.,1,seed)+1.5*noise(x/3.,2,seed)+sample(x,seed)*.9);
   if(top>Y)continue;
   quota[x]=top;
   const int segno=x<soleX?1:-1;
   double lum=segno*(linea(x+4)-linea(x-4))/9.;
   for(int y=top;y<=Y;y++){
     const int z=y-top;
     double u=(x-segno*y*.3+noise(x/20.,y/8.,seed)*5+noise(x/4.,y/5.,seed)*1.7);
     double n=noise(u/18.,y/35.,seed)+.5*noise(u/6.,y/13.,seed);
     double e=4.+n*2.35+noise(x/5.,y/4.,seed)*1.2+sample(x,y,seed)*.45;
     e+=std::clamp(lum*2.5,-1.7,2.)-1.6*double(z)/(Y-top+1);
     if(noise(u/3.,y/22.,seed)<-.6)e-=2;
     if(noise((u+segno*2)/3.,y/20.,seed)>.68)e+=1.75;
     if(z<4)e+=1;
     int c=tinta(f,e);
     if(z<5&&erba)c=z<2?(lum>.12?103:96):(z==4?92:93);
     if(z==0&&lum>.2)c=65;
     if(y>=Y-1)c=108;
     t.p(x,y,c);
   }
   for(int j=0;j<18;j++){
     int X=x+ir(sample(x/5,j)*j*.65);
     if(sample(x/7,j*3,seed)-j*.027>-.6)t.p(X,Y+j+1,j<5?108:115);
   }
   if((x+seed)%7==0){
      int w=rnd(3,14);t.span(x,x+w,Y+1,117);
      t.span(x+3,x+w+3,Y+2,(x%3?118:65));
   }
   if(erba&&x%3==0&&top<Y-8){
     int h=rnd(1,6);
     for(int k=0;k<h;k++){
       t.span(x-k/3,x+k/3,top-h+k,92);
       if(k==h-1)t.p(x+segno,top-h+k,99);
     }
   }
 }
}
void barca(Canvas& t,int x,int y,int h,int c){
 int w=h*3/5;
 t.line(x,y,x-1,y-h,42);
 t.poly({{x-2,y-h+2},{x-w+2,y-3},{x-2,y-4}},c);
 t.poly({{x+1,y-h*4/5},{x+w/2,y-5},{x+1,y-4}},c==65?62:36);
 t.line(x-2,y-h+3,x-w+2,y-3,67);
 t.line(x-2,y-h/2,x-w/3,y-5,66);
 t.span(x-w,x+w/2+2,y-2,42);
 t.span(x-w+2,x+w/2,y-1,108);
 t.span(x-w+4,x+w/2-2,y,42);
 for(int j=0;j<h/3;j++)if(j%3!=1)t.span(x-w/2+rnd(-2,2),x+rnd(1,5),y+2+j,j<2?108:118);
 t.span(x-w-3,x-w+2,y+2,37);
}
void casa(Canvas& t,int x,int y,int w,int h,int lato=1){
 int tetto=w/4,ombra=lato>0?x:x+w*2/3;
 t.box(x,y-h,x+w,y,42);t.box(x+1,y-h+1,x+w-1,y-1,67);
 t.box(ombra+1,y-h+1,ombra+w/3-1,y-1,47);
 t.poly({{x-1,y-h},{x+w/4,y-h-tetto},{x+w*3/4,y-h-tetto},{x+w+2,y-h+1}},126);
 t.poly({{x+w/2,y-h},{x+w*3/4,y-h-tetto},{x+w+2,y-h+1}},128);
 t.span(x+w/4,x+w*3/4,y-h-tetto,65);
 for(int u=x+3;u<x+w-2;u+=5)for(int v=y-h+3;v<y-2;v+=6){
   t.box(u,v,u+1,v+2,43);if((u+v)%2==0)t.p(u,v,67);
 }
 t.span(x,x+w,y-1,45);
}
void faro(Canvas& t,int x,int y){
 constexpr int latte[]={42,44,46,47,48,50,51,52,157,67,68,71};
 constexpr int rosso[]={42,136,137,126,126,127,127,128,63,64,65,66};
 for(int h=0;h<99;h++){
   int w=18-h/14;
   for(int u=-w;u<=w;u++){
     bool banda=(h>=18&&h<34)||(h>=60&&h<76)||(h>92);
     double v=4.8+u*5.7/w+.35*dither(u,h);
     if(h%7==0&&v<8)v-=.45;
     if((u+13*(h/7))%11==0)v-=.26;
     if(h>86)v-=2.2;
     if(u==w)v=11;
     t.p(x+u,y-h,banda?tinta(rosso,v):tinta(latte,v));
   }
 }
 for(int h:{42,81}){
   t.box(x+4,y-h-5,x+8,y-h+4,65);t.box(x+4,y-h-5,x+7,y-h+3,42);
   t.span(x+5,x+6,y-h-6,43);
   t.line(x+6,y-h-4,x+6,y-h-1,118);t.span(x+3,x+9,y-h+4,126);
 }
 t.box(x-5,y-12,x+3,y,44);t.box(x-3,y-11,x+2,y,42);t.box(x-2,y-10,x+1,y-8,91);
 t.box(x-21,y-2,x+21,y+2,43);t.span(x-21,x+21,y-2,65);
 const int Y=y-98;
 for(int u=-15;u<=15;u+=5)t.line(x+u,Y+2,x+u,Y+9,43);
 t.box(x-18,Y+8,x+18,Y+10,42);t.span(x-18,x+18,Y+8,137);
 t.span(x+4,x+18,Y+8,65);t.span(x-16,x+16,Y+2,42);
 t.box(x-10,Y-12,x+10,Y+6,42);t.box(x-8,Y-10,x+8,Y+3,169);
 t.box(x-5,Y-9,x+7,Y+2,172);t.box(x-2,Y-7,x+5,Y+1,174);
 t.box(x,Y-6,x+4,Y,71);t.line(x+2,Y-6,x+2,Y,71);
 for(int u:{-6,-3,6})t.line(x+u,Y-10,x+u,Y+3,u<0?137:128);
 t.span(x-11,x+11,Y+3,42);
 t.poly({{x-13,Y-12},{x-8,Y-19},{x,Y-22},{x+8,Y-19},{x+14,Y-11}},42);
 t.poly({{x-5,Y-13},{x,Y-21},{x+7,Y-18},{x+11,Y-12}},127);
 t.line(x+1,Y-21,x+10,Y-14,64);
 t.span(x-13,x+13,Y-12,42);t.span(x+5,x+13,Y-13,65);
 t.line(x,Y-29,x,Y-21,42);t.span(x-1,x+1,Y-24,126);
}
void cipresso(Canvas& t,int x,int y,int h){
 if(quota[x])y=quota[x]+2;
 t.line(x,y,x,y-h,42);
 int w=h/9;
 for(int u=-w;u<=w;u++){
   int a=y-h+ir(sq(double(u)/w)*h*.48)+rnd(0,4);
   for(int v=a;v<y-3-abs(u);v++){
     int c=(u*(x<soleX?1:-1)>0?95:92)+int(noise(u/2.,v/4.,x)>.12);
     if(abs(u)==w&&sample(v,x)<.2)continue;
     if(u*(x<soleX?1:-1)==w)c=99;
     t.p(x+u,v,c);
   }
 }
}
void porto(Canvas& t){
 gen.seed(651);
 scoglio(t,{{0,459},{90,426},{160,460},{185,477},{218,481},{250,505},{300,516},{335,540},{436,548},{479,575}},0,479,574,63);
 for(int i=0;i<27;i++)cipresso(t,rnd(64,213),rnd(467,496),rnd(15,38));
 for(int i=0;i<9;i++)cipresso(t,rnd(209,325),rnd(501,516),rnd(13,25));
 for(int y=500;y<=542;y+=14)for(int x=150+(y-500)*2;x<246+(y-500)*4;x+=18){
   casa(t,x,y+rnd(-2,3),rnd(15,24),rnd(10,18));
 }
 // Campanile e orologio sopra il borgo dei pescatori.
 int x=273;
 t.box(x-7,460,x+7,521,42);t.box(x-6,461,x+6,521,67);t.box(x-6,461,x-2,521,48);
 t.poly({{x-10,461},{x,435},{x+10,461}},126);
 t.poly({{x-1,460},{x,435},{x+9,460}},128);
 t.line(x,429,x,438,42);t.span(x-3,x+3,432,42);
 t.box(x,465,x+3,473,42);t.box(x-5,465,x-3,473,43);
 for(int y:{462,475,489})t.span(x-8,x+8,y,126);
 for(int u=-5;u<=5;u++)for(int v=-5;v<=5;v++){
   int d=u*u+v*v;if(d<=24)t.p(x+u,482+v,d>=15?42:68);
 }
 t.line(x,482,x+2,480,42);t.line(x,482,x-2,481,42);
 for(int x=127;x<397;x+=29)casa(t,x,555,29,rnd(13,27));
 for(int x=161;x<502;x+=11){
   int h=rnd(2,6);t.box(x,564,x+9,574,43);t.span(x,x+10,564,66);
   t.line(x+3,564,x+3,564-h,42);t.box(x+3,564-h,x+4,565-h,43);
   for(int i=0;i<11;i++)if(i%3)t.span(x,x+rnd(2,12),574+i,115);
 }
 // Pontile con le barche alla fonda.
 for(int x:{345,390,428,450,480}){
   int h=rnd(25,49);
   t.line(x,562,x,562-h,42);
   t.line(x,566-h,x-10,562,45);t.line(x,566-h,x+13,562,47);
   t.span(x,x+6,563-h,128);t.span(x,x+4,564-h,126);
   t.poly({{x-14,555},{x+14,555},{x+9,563},{x-9,563}},108);
   t.span(x-13,x+13,556,66);t.span(x-11,x+11,559,126);
   t.span(x-10,x+10,560,127);
 }
 // Ocra e argento fra i riflessi spezzati delle facciate.
 for(int i=0;i<250;i++){
   int x=rnd(231,490),y=rnd(577,607);
   t.span(x,x+rnd(1,6),y,y>594?116:(i%4?117:159));
 }
 scoglio(t,{{0,517},{53,495},{113,501},{178,525},{208,563},{222,597},{264,613},{276,627}},0,276,620,92);
 for(int i=0;i<24;i++)cipresso(t,rnd(84,206),rnd(526,559),rnd(18,42));
 barca(t,336,642,62,67);barca(t,529,605,27,65);
}
void levante(Canvas& t){
 // La torre di guardia si affaccia sulla costa orientale.
 scoglio(t,{{1341,554},{1388,543},{1409,527},{1470,513},{1490,494},{1510,483},{1550,485},{1630,468},{1657,470},{1680,428},{1780,444},{1920,451}},1341,W-1,554,47);
 for(int i=0;i<42;i++)cipresso(t,rnd(1557,1840),rnd(475,503),rnd(22,55));
 for(int i=0;i<25;i++)cipresso(t,rnd(1418,1637),rnd(520,536),rnd(12,21));
 int x=1526,y=484;
 t.box(x-16,y-42,x+16,y+1,42);
 for(int u=-15;u<=15;u++)for(int v=-41;v<0;v++){
   int c=u<-8?62:u<0?59:u<6?47:44;
   t.p(x+u,y+v,c+(hash((u+(v/3)%2*4)/6,v/3)%3==0));
 }
 for(int u=-18;u<=18;u+=6)t.box(x+u,y-49,x+u+3,y-43,u<0?60:43);
 t.box(x-19,y-44,x+19,y-42,43);t.span(x-19,x+18,y-44,64);
 t.box(x-8,y-35,x-5,y-26,42);t.box(x+4,y-35,x+6,y-26,42);
 t.box(x-3,y-13,x+4,y,42);t.box(x-2,y-15,x+3,y-6,42);
 t.line(x+8,y-45,x+8,y-70,42);t.poly({{x+8,y-69},{x+31,y-67},{x+8,y-62}},127);
 casa(t,1560,492,30,17,-1);casa(t,1587,495,36,19,-1);
 scoglio(t,{{1640,603},{1694,562},{1708,517},{1750,480},{1790,490},{1830,508},{1860,472},{1920,453}},1640,W-1,604,67);
 for(int i=0;i<27;i++)cipresso(t,rnd(1748,1918),rnd(490,515),rnd(19,54));
 scoglio(t,{{1503,597},{1510,580},{1519,572},{1526,522},{1531,521},{1536,515},{1541,535},{1544,556},{1557,568},{1568,590},{1584,600}},1503,1584,595,27,false);
 scoglio(t,{{1582,610},{1591,599},{1597,563},{1609,556},{1613,576},{1634,607}},1582,1634,606,28,false);
 barca(t,1466,613,48,68);barca(t,1644,644,26,65);
}
void scena(Canvas& t){
 cielo(t);mare(t);distanza(t);porto(t);levante(t);
 scoglio(t,{{568,581},{596,554},{634,545},{670,521},{708,510},{750,507},{774,494},{815,495},{823,507},{842,516},{845,533},{863,542},{881,573},{899,589}},568,899,583,9);
 for(int x:{656,667,675,685,752,758,820})cipresso(t,x,x<690?521:x<764?510:505,rnd(16,26));
 casa(t,692,511,28,16);casa(t,717,510,37,21);
 t.box(725,476,728,485,42);t.span(724,729,476,65);
 faro(t,790,493);
 for(int i=0;i<90;i++){
   int x=790+rnd(-9,9),y=rnd(591,628);
   if(i%3)t.span(x,x+rnd(1,4),y,i%4?117:143);
 }
 barca(t,938,553,16,67);barca(t,1215,566,24,65);barca(t,1287,594,39,67);
}
} // namespace rame

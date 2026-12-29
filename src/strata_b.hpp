// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "frame.hpp"
#include <algorithm>
namespace sea::strata_art {
inline unsigned grana(int x,int y,int sale=0){
    unsigned z=unsigned(x)*0x6ab8cc53u+unsigned(y)*0xdbc3a857u+unsigned(sale)*0x32b34731u;
    z=(z^(z>>16))*0x7feb352du;z=(z^(z>>15))*0x846ca68bu;
    return z^(z>>16);
}
inline Index zolla(int x,int y,int d,Index prima){
    if(d<9&&(d<=2||(prima>=111&&prima<=121)||(prima>=123&&prima<=124)))return prima;
    // Ombra porpora fino alla terra secca illuminata dall'alto.
    static constexpr Index bruno[]={122,141,143,142,146,130,132,127,135,125,138,140,139,154};
    const auto& colori=bruno;
    // Conserva l'illuminazione ampia della roccia dipinta a mano nel fondale.
    // Escludi i punti più chiari, riservati alle piccole inclusioni e alla vena.
    static constexpr int luce[]={
        0,1,3,2,5,4,6,7,8,7,9,10,10,10,9,8,10,10,10,5,7,8,9,10,10,10,10,2,1
    };
    unsigned n=grana(x,y),g=grana(x/3,y/2,1);
    int h=prima>=141&&prima<=169?luce[prima-141]:prima==122?0:prima==134?6:5;
    h=(h*3+13)/5+int(g%3)-1;
    if((n&3)==0)h+=(n&4)?-1:1;
    h-=std::min(2,d/140);
    if(d<11)h-=2;
    // Ciottoli a piccoli gruppi, chiari in alto, con ombra al piede.
    const int v=y+x/12,u=x+(v/9%2)*7;
    const auto cella=grana(u/14,v/9,12);
    int px=u%14-4-int(cella%6),py=v%9-2-int(cella/7%4);
    int r=int(cella>>8)%3+1;
    if((cella&7)<=4&&std::abs(px)+std::abs(2*py)<=r+1){
        h=(py<0||(!py&&px<0))?std::min(11,h+3+int(cella%3)):py>0?1:h-1;
    }
    if((n&255)==0)h+=4;
    return colori[std::clamp(h,0,13)];
}
inline Index venaViva(int x,int y,int dentro){
    // Facce compatte, luce da sinistra e occlusione breve alla base dei piani.
    static constexpr Index calcare[]={122,168,167,161,159,134,160,162,163,137,165,166,128,164};
    const auto& colori=calcare;
    double u=(x-y*.14)/10.5;
    double v=(y+x*.08)/23.;
    double primo=10.,secondo=11.,a=0.,b=0.;unsigned r=0;
    for(int j=int(v)-1;j<=int(v)+1;++j)for(int i=int(u)-1;i<=int(u)+1;++i){
        unsigned z=grana(i,j,10);
        double du=u-i-.20-(z%61)*.01,dv=v-j-.18-((z>>7)%65)*.01;
        double l=std::max(std::abs(du),std::abs(dv))+.32*(std::abs(du)+std::abs(dv));
        if(l<primo){secondo=primo;primo=l;a=du;b=dv;r=z;}
        else secondo=std::min(secondo,l);
    }
    double dif=secondo-primo;
    int faccia=a<-.17?4:a>.11?-2:1;
    int h=7+int((r>>15)%4)-2+faccia;
    if(a+b<-.36)++h;
    if(dif<.075)h=0;
    else if(dif<.22&&b+a*.51<-.04)h=std::min(13,h+4);
    else if(dif<.21&&b+a*.51>.20)h-=3;
    if(dentro==0&&dif>.08)h=std::min(13,h+3);
    if(dentro>=22)h-=dentro-21;
    if(grana(x,y)%13==0)--h;
    return colori[std::clamp(h,0,13)];
}
// depth = y minus the original ground row in this column.
// layer = -1 for earth or the index inside stone, starting at zero.
// This is a texture lookup. Material and air are owned by the match.
inline Index texel(Index native,int x,int y,int depth,int layer){
    if(layer>=0)return venaViva(x,y,layer);
    return zolla(x,y,depth,native);
}
}

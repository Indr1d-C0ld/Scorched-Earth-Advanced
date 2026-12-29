// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "frame.hpp"
#include <algorithm>
#include <cmath>

namespace sea::fragments {
// Replace only the secondary spray on a material-aware ground impact.
// The existing core, smoke, cratering and review clock remain untouched.
inline bool applies(duel::Strata mode,const duel::Event& e) {
    return mode!=duel::Strata::Off&&e.kind==duel::Hit::Ground&&e.layer>=-1;
}
namespace detail {
struct Toss { int dx,up,delay,size; };
constexpr Toss shards[]={
    {-162,108,0,8},{-96,184,10,11},{-31,148,34,7},
    {51,163,0,9},{106,193,23,11},{158,119,9,8},{123,86,30,6}
};
constexpr Toss clods[]={
    {-171,81,5,7},{-122,123,0,9},{-76,105,24,7},{-56,146,4,8},{-39,98,28,5},
    {32,107,0,6},{65,131,19,8},{107,104,28,6},{151,126,0,8},{176,63,34,6}
};
// Four values per chip, from the silhouette to the sun-facing edge.
// Space is empty. The thin edge stays on the lit face throughout the fall.
constexpr const char* forms[][10]={
    {"    00    ","   030    ","  03210   "," 032210   "," 0322110  "," 0222110  "," 012110   ","  0110    ","  010     ","   0      "},
    {"          ","       00 ","    00310 ","  0033210 "," 03222210 "," 0122100  ","  0110    ","   00     ","          ","          "},
    {"          ","          ","   0000   ","003333200 ","0122221100"," 0011100  ","   000    ","          ","          ","          "},
    {"          "," 00       "," 0300     "," 032200   ","  022220  ","  0112210 ","    01110 ","      00  ","          ","          "},
    {"          ","   000    ","  033200  "," 0332210  "," 02222110 "," 02112110 ","  011110  ","   0000   ","          ","          "},
    {"          ","    00    ","  00320   "," 0332200  "," 02212110 "," 01222110 ","  011110  ","    000   ","          ","          "}
};
inline void chip(Frame& f,const Camera& cam,int x,int y,int size,int pose,bool flip,bool stone){
    constexpr Index rock[]={Black,161,165,White},soil[]={Black,130,138,113};
    int left=cam.screenX(x-size*.5),top=cam.screenY(y-size*.5);
    int w=std::max(3,int(std::lround(cam.z*size)));
    for(int j=0;j<w;++j)for(int i=0;i<w;++i){
        auto code=forms[pose][(2*j+1)*5/w][(2*i+1)*5/w];
        if(code!=' ')f.put(left+(flip?w-i-1:i),top+j,stone?rock[code-'0']:soil[code-'0']);
    }
}
}
inline void draw(Frame& f,const Camera& cam,const duel::Event& e,const duel::Profile& floor,double t){
    if(t<0.||t>=.78||e.kind!=duel::Hit::Ground||e.layer< -1)return;
    const bool stone=e.layer>=0;
    const auto c=e.contact;
    const double spread=std::clamp(std::sqrt(e.radius/32.),.90,1.35);
    // Billows spread near the soil, in front of the game's rising plume.
    if(!stone){
        for(int k=0;k<12;++k){
            const double a=t-(k%6)*.014;
            if(a<=0||a>=.46)continue;
            double q=a/.46;
            int side=(k%2?1:-1);
            double off=(35+(k*31%53))*q*(2.-q);
            int x=cam.screenX(c.x+side*off*spread);
            int y=cam.screenY(c.y-3.-(16+k*7%25)*q-9*std::sin(q*3.14));
            int r=int(cam.z*(6+k*19%5)*std::sin(q*3.14)*(1.2-q*.58));
            if(r<1)continue;
            f.disc(x,y,r,Bronze);
            f.disc(x,y-r/4,std::max(1,r*4/5),k%3?Oak:138);
            f.disc(x-r/5,y-r/2,std::max(1,r/2),k%3?Copper:139);
            f.disc(x+side*r,y-r/3,std::max(1,r/3),k%3?Oak:138);
        }
    }
    const auto* set=stone?detail::shards:detail::clods;
    const int count=stone?int(std::size(detail::shards)):int(std::size(detail::clods));
    for(int i=0;i<count;++i){
        auto p=set[i];
        double a=t-.001*p.delay;
        if(a<=0.)continue;
        // World space, using the same downward acceleration as the scene.
        double px=c.x+p.dx*a*spread,py=c.y-p.up*a+270.*a*a;
        int x=int(std::lround(px)),y=int(std::lround(py));
        if(unsigned(x)>=duel::W||y>=floor[x])continue;
        double scale=std::clamp((.77-t)/.16,0.,1.);
        int s=int(std::lround(p.size*scale));
        if(s<3)continue;
        int pose=stone?((i+int(a*(6+i%4)))%4):4+((i+int(a*5))%2);
        detail::chip(f,cam,x,y,s,pose,p.dx<0,stone);
        if(!stone&&t<.49){
            int x2=cam.screenX(px-p.dx*.024),y2=cam.screenY(py+(i%3)*3+2);
            f.disc(x2,y2,std::max(1,int(1.6*cam.z)),Bronze);
            f.put(x2,y2,Amber);
        }
    }
}
}

// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "duel.hpp"
#include "warwick.hpp"
#include "rail.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <numbers>

namespace duel::contact {
// Encode a displacement inside the projectile disk. Zero means no contact.
constexpr int radius=10, d=2*radius+1;
constexpr int code(int x,int y){return 1+(y+radius)*d+x+radius;}
constexpr int dx(int n){return (n-1)%d-radius;}
constexpr int dy(int n){return (n-1)/d-radius;}
constexpr int distance2(int n){return n?dx(n)*dx(n)+dy(n)*dy(n):1000;}
static_assert(d*d<65536);
inline bool opaque(const masks::Source& s,bool barrel,int x,int y) {
    if(unsigned(x)>=unsigned(s.w)||unsigned(y)>=unsigned(s.h))return false;
    const int index=y*s.w+x;
    return ((barrel?s.barrel:s.body)[index/64]>>(index%64)) & 1;
}

// A collision plane is rasterised once per pose at one world pixel per texel.
// For each possible disk centre store the offset to its nearest opaque pixel.
// The fixed and rotating parts have independent caches, never one per pair.
struct Layer {
    int left,top,width,height,pitch=0;
    std::vector<std::uint16_t> data;
    int sample(int x,int y) const {
        x-=left;y-=top;
        if(unsigned(x)>=unsigned(width)||unsigned(y)>=unsigned(height))return 0;
        return data[y*width+x];
    }
    Layer(Piece piece,int side,bool tube,int angle,bool flat,bool large,int slope=0) {
        const int r=large?radius:projectileRadius;
        const auto& s=piece==Piece::Trebuchet?masks::warwick:
                      piece==Piece::Hwangja?masks::hwangja:masks::sources[int(piece)];
        const auto b=barrel(piece);
        const int west=piece==Piece::Paladin?-1:1,sign=side?-1:1;
        const double original[]={std::atan2(19.,58.),std::atan2(20.,59.),std::atan2(35.,105.),0.,std::atan2(22.,91.)};
        const double theta=angle*std::numbers::pi/180.;
        const double rotation=tube?theta-original[int(piece)]:sign*theta;
        const double cs=std::cos(rotation),sn=std::sin(rotation);
        const int span=tube?b.length+16:int(std::ceil(std::hypot(s.w*.5,s.h)));
        // Transform the first and last opaque texels in each source row.
        // One extra pixel covers rounding on the rotated native grid.
        int x0=span,y0=span,x1=-span,y1=-span;
        for(int row=0;row<s.h;++row) {
            int a=0,z=s.w-1;
            while(a<s.w&&!opaque(s,tube,a,row))++a;
            if(a==s.w)continue;
            while(z>a&&!opaque(s,tube,z,row))--z;
            for(int col:{a,z}) {
                const double u=tube?(col-s.w/2)*west-b.pivotX:(col+.5-s.w/2)*sign*west;
                const double v=tube?row-s.h-b.pivotY:row+.5-s.h;
                const double x=tube?(cs*u+sn*v)*sign:cs*u-sn*v-.5;
                const double y=tube?cs*v-sn*u:sn*u+cs*v-.5;
                x0=std::min(x0,int(std::floor(x))-1);x1=std::max(x1,int(std::ceil(x))+2);
                y0=std::min(y0,int(std::floor(y))-1);y1=std::max(y1,int(std::ceil(y))+2);
            }
        }
        x0=std::max(x0,-span);x1=std::min(x1,span);
        y0=std::max(y0,-span);y1=std::min(y1,span);
        left=x0-r;top=y0-r;width=x1-x0+2*r;height=y1-y0+2*r;
        const int stride=width;
        pitch=slope;
        const Rail rail(side,slope);
        const int px=sign*int(std::lround(rail.cs*b.pivotX-sign*rail.sn*b.pivotY));
        const int py=int(std::lround(sign*rail.sn*b.pivotX+rail.cs*b.pivotY));
        data.resize(width*height);
        for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x) {
            int ix,iy;
            if(tube){
                if(flat&&y+b.pivotY>=0)continue;
                ix=s.w/2+west*b.pivotX+int(std::round((cs*x*sign-sn*y)*west));
                iy=s.h+b.pivotY+int(std::round(sn*x*sign+cs*y));
                if(piece==Piece::Hwangja&&ix<s.w/2+b.pivotX&&rail.hides(x+px,y+py))continue;
            } else {
                ix=s.w/2+int(std::floor(cs*(x+.5)+sn*(y+.5)));
                iy=s.h+int(std::floor(cs*(y+.5)-sn*(x+.5)));
                if(sign!=west)ix=s.w-1-ix;
            }
            if(opaque(s,tube,ix,iy))data[(y-top)*stride+x-left]=code(0,0);
        }
        for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x) {
            const int pos=(y-top)*stride+x-left;
            if(data[pos]!=code(0,0))continue;
            if(data[pos-1]==code(0,0)&&data[pos+1]==code(0,0)&&
               data[pos-stride]==code(0,0)&&data[pos+stride]==code(0,0))continue;
            for(int j=-r;j<=r;++j)for(int i=-r;i<=r;++i) {
                const int sq=i*i+j*j;
                if(large?std::abs(j)>masks::stone[i+10]:sq>r*r)continue;
                auto& n=data[pos-j*stride-i];
                if(sq<distance2(n))n=static_cast<std::uint16_t>(code(i,j));
            }
        }
    }
};

// Retain only the three most recently used piece families on each thread.
// A live shot owns its two layers even if another query evicts its bank.
using Handle=std::shared_ptr<const Layer>;
inline Handle layer(Piece piece,int side,bool tube,int angle,bool flat,bool large,int slope=0) {
    struct Bank {
        int type=-1;
        std::uint64_t used=0;
        Handle map[2][2][3][91]{};
    };
    static thread_local std::array<Bank,3> banks;
    static thread_local std::uint64_t clock=0;
    auto* entry=&banks[0];
    for(auto& bank:banks){
        if(bank.type==int(piece)){entry=&bank;break;}
        if(bank.used<entry->used)entry=&bank;
    }
    if(entry->type!=int(piece)){*entry=Bank{};entry->type=int(piece);}
    entry->used=++clock;
    auto& p=entry->map[large][side][tube?1+int(flat):0][tube?angle:angle+45];
    if(!p||p->pitch!=slope)p=std::make_shared<Layer>(piece,side,tube,angle,flat,large,slope);
    return p;
}

struct Shape {
    Handle base,tube;
    int ox,oy,px,py;
    Shape(const Unit& u,int side,int angle,bool large=false)
        :base(layer(u.piece,side,false,u.pitch,false,large)),
         tube(u.piece==Piece::Trebuchet?Handle{}:layer(u.piece,side,true,angle,u.pitch==0,large,
                     u.piece==Piece::Hwangja?u.pitch:0)),
         ox(u.x),oy(u.y) {
        const auto p=pivot(u,side);
        px=ox+int(std::lround(p.x-ox));py=oy+int(std::lround(p.y-oy));
    }
    bool touch(Point centre,Point& pixel) const {
        const int x=int(centre.x),y=int(centre.y);
        const int a=base->sample(x-ox,y-oy),b=tube?tube->sample(x-px,y-py):0;
        if(!a&&!b)return false;
        int n=distance2(a)<=distance2(b)?a:b;
        pixel={double(x+dx(n)),double(y+dy(n))};
        return true;
    }
};
}

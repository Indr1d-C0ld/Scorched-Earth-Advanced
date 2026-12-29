// SPDX-License-Identifier: GPL-3.0-only
#include "scene.hpp"
#include "terrain.hpp"
#include "bot.hpp"
#include "contact.hpp"
#include <iostream>
#include <stdexcept>

using namespace duel;
using namespace sea;
namespace {
void require(bool ok,const char* msg) {
    if(!ok)throw std::runtime_error(msg);
}

void pixels(const Art& art) {
    Camera camera;
    int count=0;
    for(Piece piece:{Piece::Ballista,Piece::Napoleon,Piece::Paladin,Piece::Hwangja})
    for(int side:{0,1})
    for(int pitch:{-45,-37,-20,-1,0,1,20,37,45})
    for(int angle:{0,9,15,37,45,68,80,85}) {
        Unit u;u.piece=piece;u.x=960;u.y=630;u.pitch=pitch;u.aim.angle=angle;
        Frame f;art.armed(f,camera,u,side,angle);
        const contact::Shape shape(u,side,angle);
        for(int y=425;y<774;++y)for(int x=765;x<1156;++x) {
            Point hit;
            const bool touches=shape.touch({double(x),double(y)},hit);
            const bool drawn=f.at(camera.screenX(x),camera.screenY(y))!=0;
            require(drawn==(touches&&hit.x==x&&hit.y==y),"native alpha disagreement");
            if(!touches)continue;
            if(!f.at(camera.screenX(hit.x),camera.screenY(hit.y)))std::cerr<<int(piece)<<" side "<<side<<" pitch "<<pitch<<" angle "<<angle<<" at "<<x<<","<<y<<" marker "<<hit.x<<","<<hit.y<<"\n";
            require(f.at(camera.screenX(hit.x),camera.screenY(hit.y))!=0,"marker on air");
            require(std::hypot(x-hit.x,y-hit.y)<=projectileRadius,"marker beyond disk");
        }
        ++count;
    }
    std::cout<<count<<" poses compared with opaque native pixels\n";
}

void zooms(const Art& art) {
    // Every visible projection of an opaque native texel must remain
    // inside the drawing, including just before and after the size switch.
    int poses=0;
    for(Piece piece:{Piece::Ballista,Piece::Napoleon,Piece::Paladin,Piece::Hwangja}) {
        const int n=int(piece);
        for(std::size_t i=0;i<art.mini[n].data.size();++i) {
            Index color=art.miniFront[n].data[i];
            if(!color)color=art.miniTubes[n].data[i];
            if(!color)color=art.miniChassis[n].data[i];
            require(color==art.mini[n].data[i],"miniature layer mismatch");
        }
        for(int side:{0,1})
        for(int pitch:{-45,-37,0,26,43,45})
        for(int angle:{0,9,38,68,85}) {
            Unit u;u.piece=piece;u.x=side?1280:620;u.y=694;u.pitch=pitch;u.aim.angle=angle;
            const Camera native{double(u.x),double(u.y)-55.,1.};
            Frame reference;
            art.armed(reference,native,u,side,angle);
            std::vector<Point> solid;
            for(int y=0;y<Height;++y)for(int x=0;x<Width;++x)if(reference.at(x,y))
                solid.push_back({native.worldX(x),native.worldY(y)});
            for(double scale:{.5,.59,.63,.739,.74,.741,.85,.99,1.,1.001,1.25,2.,3.,4.}) {
                Camera c;c.set(u.x+.25,u.y-55.4,scale);
                Frame view;
                art.armed(view,c,u,side,angle);
                for(auto point:solid) {
                    const int x=c.screenX(point.x),y=c.screenY(point.y);
                    if(unsigned(x)<Width&&unsigned(y)<Height)
                        require(view.at(x,y)!=0,"missing projected contact");
                }
                ++poses;
            }
        }
    }
    std::cout<<poses<<" views with projected contact coverage\n";
}

void references(const Art& art) {
    for(int side:{0,1})
    for(Piece piece:{Piece::Ballista,Piece::Napoleon,Piece::Paladin}) {
        Settings s;s.pieces[side]=Piece::Napoleon;s.pieces[1-side]=piece;
        auto m=start(s,generateTerrain(art.base,111111));
        m.active=side;
        Aim shots[]={{38,73,Shot::Shell},{63,85,Shot::Shell},{68,83,Shot::Shell}};
        const auto e=play(m,shots[int(piece)]);
        auto& target=m.units[1-side];
        if(piece==Piece::Ballista) {
            require(e.kind==Hit::Ground&&target.cover&&target.hp==4,"air above winch");
        } else {
            require(e.target==1-side&&target.hp==3,"visible contact missed");
            Frame f;Camera c;
            art.armed(f,c,target,1-side,target.aim.angle);
            require(f.at(c.screenX(e.marker().x),c.screenY(e.marker().y))!=0,"wrong pixel");
        }
    }
}

void departures(const Art& art) {
    const auto terrain=generateTerrain(art.base,111111);
    for(int side:{0,1}) {
        Settings s;s.pieces[side]=Piece::Paladin;s.pieces[1-side]=Piece::Napoleon;
        auto flat=start(s,terrain);
        auto slope=flat;slope.active=1-side;
        play(slope,{5,98,Shot::Shell});
        require(slope.units[side].pitch==43,"inclined Paladin");
        for(int angle:{8,9,10}) {
            auto shot=slope;
            auto hit=play(shot,{angle,92,Shot::Low});
            require(hit.target==1-side&&hit.damage==1&&hit.seconds>.6,"outgoing muzzle contact");
        }
        flat.active=side;
        for(auto state:{flat,slope}) {
            auto hit=play(state,{85,18,Shot::Low});
            require(hit.target==side&&hit.damage==1&&hit.seconds>.45,"returning shot missed");
        }
    }
}

void changeOfAim(const Art& art) {
    auto m=start({},generateTerrain(art.base,358));
    for(int i=1;i<=8;++i) {
        auto aim=m.active?chooseBot(m):m.units[0].aim;
        require(play(m,aim).kind!=Hit::Invalid,"replay interrupted");
    }
    auto low=m,adjusted=m;
    require(m.turn==9&&m.units[0].pitch>0&&m.units[0].y>694,"expected drop");
    auto aim=m.units[0].aim;
    require(play(low,aim).kind==Hit::Ground,"unchanged shot should dig");
    ++aim.angle;
    require(play(adjusted,aim).target==1&&adjusted.winner==0,"corrected shot");
    play(low,chooseBot(low));
    require(low.winner==1,"reply after unchanged shot");
}
}
int main(int argc,char** argv) try {
    require(argc==2,"pass asset directory");
    const Art art(argv[1]);
    pixels(art);zooms(art);references(art);departures(art);changeOfAim(art);
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<'\n';return 1;
}

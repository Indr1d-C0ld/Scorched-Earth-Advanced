// SPDX-License-Identifier: GPL-3.0-only
#include "scene.hpp"
#include "terrain.hpp"
#include "bot.hpp"
#include "strata.hpp"
#include "strata_b.hpp"
#include <iostream>
#include <stdexcept>
using namespace duel;
using namespace sea;
namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
int area(const Profile& a,const Profile& b){int n=0;for(int x=0;x<W;++x)n+=b[x]-a[x];return n;}
Settings vein(unsigned seed=170343){
    Settings s;s.terrainSeed=seed;s.strata=Strata::Vein;
    return s;
}
void columns(const Art& art){
    for(int id=0;id<1000;id++){
        unsigned seed=(id*9893u)%1000000;
        auto map=generateTerrain(art.base,seed);
        auto m=start(vein(seed),map);
        require(m.ground==start({},map).ground,"unchanged surface");
        int count=0;
        for(int x=CrestLeft;x<=CrestRight;x++){
            const int y=m.ground[x],rock=m.rock[x-CrestLeft];
            require(rock>=y&&rock<=y+16&&layer(m,x,y-1)==-2,"cap or air");
            for(int j=0;j<40;j++)count+=int(layer(m,x,y+j)>=0);
        }
        require(count==7704,"equal rock area");
    }
    auto m=start(vein(),art.base);
    for(int x=CrestLeft;x<=CrestRight;x++){
        for(int depth=0;depth<=45;depth++){
            int top=m.ground[x]=art.base[x]+depth;
            for(int budget=0;budget<=90;budget++){
                int y=top;
                for(int points=budget;points>0;y++)points-=material(m,x,y)>=0?2:1;
                require(y==excavatedRow(m,x,top+budget),"column cost");
            }
        }
    }
}
void texels(const Art& art){
    const Profile profile=generateTerrain(art.base,170343);
    auto m=start(vein(),profile);
    Frame f;
    const Camera normal;
    require(profile[884]==679&&art.soil.at(884,647)==0&&art.soil.at(884,648)==117,"turf reference");
    for(bool cape:{false,true}){
        for(bool active:{false,true}){
            m.options.strata=active?Strata::Vein:Strata::Off;
            art.land(f,normal,profile,profile,cape,&m);
            const auto background=(cape?art.coastSky:art.sky).at(884,681);
            require(!active||layer(m,884,681)==0,"outcrop under turf");
            require(f.at(normal.screenX(884),normal.screenY(681))==(active?164:background),"turf coverage");
        }
    }
    int checks=0;
    for(bool cape:{false,true})for(double z:{.5,.63,.89,1.,1.12,1.5,2.,3.,4.}){
        Camera c;c.set(977.25,602.4,z);
        art.land(f,c,profile,profile,cape,&m);
        for(int x=0;x<Width;x++)for(int y=0;y<Height;y++){
            const int col=int(c.worldX(x+.5)),row=int(c.worldY(y+.5));
            int layerIndex=layer(m,col,row);
            if(layerIndex>=0){
                auto ink=strata_art::texel(0,col,row,row-profile[col],layerIndex);
                require(ink!=0&&f.at(x,y)==ink,"screen sample disagrees with rock");
                checks++;
            }else if(layerIndex==-2)
                require(f.at(x,y)==(cape?art.coastSky:art.sky).at(col,row),"solid in air");
        }
    }
    std::cout<<checks<<" projected rock texels, 18 views. Turf (884,681) replaced by rock, index 164.\n";
}
void seeded(const Art& art){
    const Profile ground=generateTerrain(art.base,170343);
    auto settings=vein();
    settings.pieces={Piece::Trebuchet,Piece::Hwangja};
    const auto original=start(settings,ground);
    Match m=original;
    auto first=play(m,{69,87,Shot::Boulder});
    require(first.layer==-1&&area(ground,m.ground)==467&&choices(m).size()==1,"opening cut");
    const auto cut=m.ground;
    auto restore=m;
    play(restore,{0,0,Shot::Ball,false,0});
    require(restore.rock==original.rock&&restore.ground==ground,"restore materials");
    play(restore,{69,87,Shot::Boulder});
    require(restore.ground==cut,"same cut on restored rock");
    play(m,{85,100,Shot::Ball});
    auto delayed=m;
    require(play(m,{7,98,Shot::Boulder}).layer>=0&&m.units[1].hp==4,"vein intercepts low shot");
    require(play(delayed,{5,100,Shot::Delayed}).kind==Hit::Launched,"delayed stone");
    const auto reply=chooseBot(delayed);
    require(reply.gap<0&&play(delayed,reply).target==0&&delayed.falling.kind==Hit::Ground&&
        delayed.units[0].hp==2&&delayed.units[1].hp==4,"computer uses existing obstacle");
    settings.twoWinds=true;
    m=start(settings,ground);
    play(m,{69,75,Shot::Boulder});play(m,{85,100,Shot::Ball});play(m,{5,100,Shot::Delayed});
    auto mark=m.pending[0];
    const auto repair=Aim{0,0,Shot::Ball,false,0};
    auto impact=predictReply(m,0,repair).impact;
    require(play(m,repair).kind==Hit::Repaired&&m.wind==-mark.wind&&m.upperWind==-mark.upperWind&&
            impact.layer==m.falling.layer&&impact.contact.x==m.falling.contact.x&&
            impact.contact.y==m.falling.contact.y&&impact.layer>=0,"restoration under changing winds");
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    Art art(argv[1]);columns(art);texels(art);seeded(art);
    std::cout<<"1000 profiles, 1343706 column budgets, repair, bot, both winds OK.\n";
}

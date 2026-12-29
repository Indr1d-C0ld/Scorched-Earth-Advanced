// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include <algorithm>
#include <cmath>

namespace sea {
using namespace duel;
using std::string;
using std::to_string;

void Game::drawMark(Frame& frame,const Pending& mark) const {
    const auto& cam=view;
    int col=mark.marked>=0?mark.platform:std::clamp(int(mark.contact.x),0,W-1);
    int xx=cam.screenX(col),yy=cam.screenY(state.ground[col]);
    int sx=xx<24?-1:xx>935?1:0,sy=yy<135?-1:yy>425?1:0;
    if(sx||sy) {
        int cx=std::clamp(xx,24,935),cy=std::clamp(yy,150,436);
        frame.disc(cx,cy,20,Black);frame.disc(cx,cy,18,Copper);frame.disc(cx,cy,16,Navy);
        double norm=std::hypot(sx,sy);
        for(int v=-14;v<=14;++v)for(int u=-14;u<=14;++u) {
            double along=(u*sx+v*sy)/norm, across=std::abs(u*sy-v*sx)/norm;
            if(along>=-9&&along<=1&&across<=2.5)frame.put(cx+u,cy+v,Flash);
            if(along>=0&&across<=(14-along)*.72)frame.put(cx+u,cy+v,Gold);
        }
        if(mark.marked>=0) {
            int tx=cx-(sx?sx*32:0),ty=cy-(sx?0:sy*32);
            frame.disc(tx,ty,11,Black);
            frame.centered(tx,ty-7,std::string(1,name(mark.marked)[0]),Flash);
        }
        return;
    }
    if(mark.marked>=0) {
        for(int ry=0;ry<3;++ry)for(int a=0;a<360;++a){
            double angle=a*.0174532925;
            frame.put(xx+int((21+ry)*std::cos(angle)),yy+int((5+ry)*std::sin(angle)),ry==1?Flash:Black);
        }
    }
    for(int i=0;i<2;++i){
        frame.line(xx-10,yy+12+i,xx,yy+2+i,i?Sun:Black);
        frame.line(xx+10,yy+12+i,xx,yy+2+i,i?Sun:Black);
    }
    if(mark.marked>=0) {
        frame.disc(xx,yy+20,11,Black);
        frame.centered(xx,yy+13,std::string(1,name(mark.marked)[0]),Flash);
    }

}

string Game::fallResult(const Event& e) const {
    switch(e.kind){
    case Hit::Unit:return string(name(e.target))+"  /  DANNO "+to_string(e.damage);
    case Hit::Ground:return options.strata==Strata::Off||(!assisted&&(!descending||!landed()))?"EVITATO  /  SCAVO":
                            e.layer>=0?"EVITATO  /  ROCCIA":"EVITATO  /  TERRA";
    case Hit::LeftField:return "EVITATO  /  FUORI CAMPO";
    default:return "CADUTA ANNULLATA";
    }
}

void Game::drawWarning(Frame& f) const {
    const bool announced=landed()&&prediction.kind==Hit::Launched;
    if(!announced&&!incoming()&&!descending)return;
    const int me=state.active,owner=incoming()?1-me:me;
    const auto& mark=announced&&!incoming()?next.pending[me]:state.pending[owner];
    if(mark.due&&(!descending||!landed()))drawMark(f,mark);
    string title,detail;
    if(descending){
        title="MACIGNO IN CADUTA   /   VENTO DI LANCIO";
        detail=fallResult(prediction);
    }else if(incoming()){
        const bool spent=(aim.move||state.units[me].cover)&&!next.units[me].cover;
        title="MACIGNO AL TURNO "+to_string(mark.due)+"  /  "+fallResult(resolved.falling);
        if(!willFall())detail="IL DUELLO FINISCE PRIMA DELLA CADUTA";
        else if(repairing()&&assisted&&phase==Phase::Aim)detail="FITTO / RESTA DOPO LA CADUTA    RADO / SCAVO";
        else if(announced)detail="SECONDO MACIGNO IN VOLO  /  TURNO "+to_string(next.pending[me].due);
        else if(spent)detail="IL TIRO CONSUMA IL RIPARO PRIMA DELLA CADUTA";
        else if(next.units[me].cover)detail="RIPARO DISPONIBILE ALLA CADUTA";
        else detail="NESSUN RIPARO  /  IL SEGNO RESTA SUL POSTO";
    }else{
        title="MACIGNO AL TURNO "+to_string(mark.due)+"  /  "+fallResult(estimate);
        detail="STIMA INIZIALE  /  LA RISPOSTA PUO CAMBIARE IL DANNO";
    }
    f.panel(135,78,690,54);
    f.centered(480,88,title,Gold);
    f.centered(480,109,detail,Ivory);
}
}

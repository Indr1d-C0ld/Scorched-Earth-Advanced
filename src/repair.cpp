// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include <algorithm>
#include <cmath>

namespace sea {
using namespace duel;
namespace {
const char* reason(Repair why){
    switch(why){
    case Repair::Spent:return "RIPARAZIONE GIÀ USATA";
    case Repair::Last:return "ULTIMO TURNO / PUOI TIRARE";
    case Repair::Closed:return "BRECCIA GIÀ CHIUSA";
    case Repair::Changed:return "SCAVO MODIFICATO";
    case Repair::Occupied:return "BRECCIA OCCUPATA";
    case Repair::Stone:return "MACIGNO SULLA BRECCIA";
    case Repair::Blocked:return "NESSUNA BRECCIA LIBERA";
    default:return "NESSUNA BRECCIA SULLA CRESTA";
    }
}
}
void Game::repairKey(SDL_Keycode k){
    noticeTime=0;
    if(k==SDLK_M&&repairing()){
        aim=beforeMove;
    }else{
        Repair why;
        auto list=choices(state,&why);
        if(list.empty()){
            notice=reason(why);noticeTime=2.;
            return;
        }
        if(k==SDLK_M){
            // Preserve the draft in case of cancellation. During repair the
            // actual unit keeps the same pose as at the start of the turn.
            beforeMove=aim;aim=state.units[state.active].aim;
            aim.gap=list.front();
        }else if(k==SDLK_LEFT||k==SDLK_RIGHT){
            const int index=int(std::find(list.begin(),list.end(),aim.gap)-list.begin());
            const int n=int(list.size());
            aim.gap=list[(index+n+(k==SDLK_LEFT?-1:1))%n];
        }else return;
    }
    preview();
}
void Game::drawRepairPanel(Frame& f) const {
    auto list=choices(state);
    const int n=int(list.size());
    const int index=1+int(std::find(list.begin(),list.end(),aim.gap)-list.begin());
    const auto number=std::to_string(index)+"/"+std::to_string(n);
    for(int x:{177,348,562,757})f.rect(x,476,1,44,Steel);
    f.centered(94,478,"RIPARA CRESTA",Gold);
    f.centered(94,500,"UNA VOLTA",Silver);
    f.centered(263,478,"BRECCIA",Silver);
    f.centered(263,500,n==1?number:"< "+number+" >",Cream);
    f.centered(454,478,"AL POSTO",Silver);
    f.centered(454,500,"DEL TIRO",Ivory);
    f.centered(656,478,"M  ANNULLA",Teal);
    f.centered(656,500,"TORNA AL TIRO",Silver);
    f.rect(769,476,171,44,Oak);
    f.centered(854,482,"SPAZIO",Ivory);
    f.centered(854,501,"RIPARA",Cream);
}

void Game::drawCut(Frame& f) const {
    const auto& cut=state.cuts[aim.gap];
    const int first=cut.left,last=first+int(cut.depth.size());
    const bool forecast=assisted&&willFall();
    int top=Height,bottom=0;
    bool visible=false;
    const int ymin=incoming()?135:77,ymax=462;
    for(int x=first;x<last;++x) {
        const int from=next.ground[x],to=state.ground[x];
        if(from>=to)continue;
        const int y0=view.screenY(from),y1=std::max(y0+1,view.screenY(to));
        top=std::min(top,y0);bottom=std::max(bottom,y1);
        const int a=view.screenX(x),b=std::max(a+1,view.screenX(x+1));
        if(b<0||a>=Width||y1<=ymin||y0>=ymax)continue;
        visible=true;
        const int keep=forecast?view.screenY(resolved.ground[x]):y0;
        for(int i=a;i<b;++i){
            for(int j=std::max(ymin,y0);j<std::min(ymax,y1);++j){
                const bool lost=forecast&&j<keep;
                const int stripe=(i+j)%(lost?8:4);
                if(stripe<=1)f.put(i,j,stripe==0?Black:lost?Gold:Teal);
            }
            f.put(i,y0-1,Black);f.put(i,y0,Ice);
        }
    }
    // A compact edge pointer never changes the view or selects a different gap.
    if(!visible){
        int x=view.screenX((first+last)/2),y=(top+bottom)/2;
        int cx=std::clamp(x,60,899),cy=std::clamp(y,ymin+16,ymax-16);
        const double a=std::atan2(y-cy,x-cx);
        const double cs=std::cos(a),sn=std::sin(a);
        f.disc(cx,cy,14,Black);f.disc(cx,cy,12,Navy);
        for(int v=-9;v<=9;++v)for(int u=-9;u<=9;++u){
            double along=cs*u+sn*v,across=std::abs(cs*v-sn*u);
            if((across<2&&along<=0)||(along>=-1&&across<=(9-along)*.7))
                f.put(cx+u,cy+v,Teal);
        }
    }
}
}

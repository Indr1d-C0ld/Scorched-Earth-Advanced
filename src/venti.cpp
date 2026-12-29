// SPDX-License-Identifier: GPL-3.0-only
#include "venti.hpp"
#include <array>
namespace sea::proof {
namespace {
// 25 x 11. The upper current has a ribbon tail, the lower one carries two vanes.
constexpr std::array<const char*,11> alta{{
".................#.......",
".................###.....",
".................#####...",
"....##########...#######.",
"#########################",
"#########################",
"#########################",
".................#######.",
".................#####...",
".................###.....",
".................#......."}};
constexpr std::array<const char*,11> bassa{{
".................#.......",
".................###.....",
".................#####...",
".................#######.",
"#########################",
"#########################",
"#########################",
"...#####..#####..#######.",
".................#####...",
".................###.....",
".................#......."}};
constexpr std::array<const char*,11> calma{{
".........................",
".........................",
".........................",
".........................",
"......#############......",
"......#############......",
"......#############......",
".........................",
".........................",
".........................",
"........................."}};
void bordo(Frame& f,int x,int y,int v,bool alto) {
    freccia(f,x,y,v,alto,true);
}
bool libero(const Frame& f,const Art& art,const Game& g,int x,int y) {
    const auto& cam=g.camera();
    const auto& sfondo=g.atCape()?art.coastSky:art.sky;
    for(int j=y-19;j<=y+19;++j) for(int i=x<Width/2?0:Width-36;i<(x<Width/2?36:Width);++i){
        if(unsigned(i)>=Width||unsigned(j)>=Height)return false;
        int px=int(cam.worldX(i+.5)),py=int(cam.worldY(j+.5));
        if(py>=g.match().ground[px]||f.at(i,j)!=sfondo.at(px,py))return false;
    }
    return true;
}
void memoria(Frame& f,Venti old) {
    f.panel(9,78,119,54);
    f.disc(32,90,6,Black);f.disc(32,90,5,Smoke);
    f.disc(31,89,4,Ash);f.disc(30,88,2,Pearl);
    f.text(48,87,"LANCIO",Ivory,1);
    f.text(24,101,"ALTO",Ice,1);f.text(24,116,"BASSO",Cream,1);
    freccia(f,78,104,old.alto,true,false);freccia(f,78,119,old.basso,false,false);
    f.text(101,100,std::to_string(std::abs(old.alto)),White,1);
    f.text(101,115,std::to_string(std::abs(old.basso)),White,1);
}
}
void freccia(Frame& f,int x,int y,int v,bool alto,bool bordo) {
    const auto& s=!v?calma:alto?alta:bassa;
    Index ink=!v?Silver:alto?Ice:Cream;
    Index luce=!v?White:alto?White:Ivory;
    Index ombra=!v?Lake:alto?Teal:Gold;
    for(int p=bordo?0:1;p<2;++p)for(int j=0;j<11;++j)for(int i=0;i<25;++i){
        if(s[j][i]!='#')continue;
        int u=x+(v<0?12-i:i-12),w=y+j-5;
        if(!p) f.rect(u-1,w-1,3,3,Black);
        else f.put(u,w,j==0||s[j-1][i]=='.'?luce:j==10||s[j+1][i]=='.'?ombra:ink);
    }
}
void disegna(Frame& f,const Art& art,const Game& g,Segnali s){
    if(!s.hud||s.stile==Variante::Spento)return;
    const int y=g.camera().screenY(s.quota);
    const auto v=s.turno;
    f.rect(350,36,260,19,Midnight);
    f.text(362,38,"ALTO",Ice);  freccia(f,431,45,v.alto,true,false);
    f.text(452,38,std::to_string(std::abs(v.alto)),White);
    f.rect(478,38,2,14,Steel);
    f.text(494,38,"BASSO",Cream);freccia(f,574,45,v.basso,false,false);
    f.text(596,38,std::to_string(std::abs(v.basso)),White);
    if(s.memoria && *s.memoria!=v)memoria(f,*s.memoria);
    if(s.stile!=Variante::Margini)return;
    if(y<=0)f.rect(494,53,58,2,Cream);
    else if(y>=Height)f.rect(362,53,46,2,Ice);
    else for(int x:{20,Width-21})if(libero(f,art,g,x,y)) {
        bordo(f,x,y-11,v.alto,true);bordo(f,x,y+11,v.basso,false);
        int start=x<Width/2?0:Width-11;
        f.rect(start,y-1,11,3,Black);f.rect(start,y,10,1,Ivory);
    }
}
}

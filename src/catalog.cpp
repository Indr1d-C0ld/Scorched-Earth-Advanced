// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "sound.hpp"
#include <string>

namespace sea {
namespace {
using duel::Piece;
using duel::Shot;
using std::string;

struct Card {
    const char *tab,*title,*period,*history1,*history2;
    Shot primary,secondary;
    const char *cost1,*cost2,*move1,*move2,*move3;
};
constexpr Card cards[]={
    {"BALLISTA","BALLISTA ROMANA","ROMA ANTICA",
     "LE PRIME BALLISTE AVEVANO UN TELAIO",
     "DI LEGNO CON RINFORZI IN FERRO.",
     Shot::Stone,Shot::Stone,
     "PUOI TIRARE UNA PIETRA","A OGNI TURNO.",
     "LA BALLISTA RESTA SUL POSTO.",
     "HA UN RIPARO INIZIALE ANCHE",
     "CON MOVIMENTO DISATTIVATO."},
    {"NAPOLEON","NAPOLEON MODELLO 1857","XIX SECOLO",
     "CANNONE A TRAINO ANIMALE CON CANNA",
     "DI BRONZO SU UN AFFUSTO DI LEGNO.",
     Shot::Ball,Shot::Shell,
     "PALLA PIENA A OGNI TURNO.","UNA SOLA GRANATA PER DUELLO.",
     "UN SOLO CAMBIO DI PIAZZOLA.",
     "RINUNCI AL TIRO DEL TURNO",
     "PER OTTENERE UN RIPARO."},
    {"PALADIN","M109A6 PALADIN","ETÀ CONTEMPORANEA",
     "SEMOVENTE CINGOLATO CON SISTEMI",
     "ELETTRONICI A BORDO.",
     Shot::Low,Shot::High,
     "DOPO UN TIRO PESANTE DEVI","FARE UN TIRO NORMALE.",
     "UN SOLO CAMBIO DI PIAZZOLA.",
     "OTTIENI UN RIPARO E TIRI",
     "SUBITO UN COLPO NORMALE."},
    {"TRABUCCO","TRABUCCO DI WARWICK","REPLICA MODERNA",
     "IL MODELLO RIPRENDE DISEGNI DEI",
     "SECOLI XIII E XIV.",
     Shot::Boulder,Shot::Delayed,
     "UN MACIGNO ENTRO IL TURNO 10.", "CADE DOPO LA RISPOSTA.",
     "FERMO. MASSO A OGNI TURNO.",
     "TRE DANNI SUL SEGNO. DUE SE",
     "COLPISCE FUORI DAL SEGNO."},
    {"HWANGJA","HWANGJA CHONGTONG","COREA JOSEON / 1587",
     "IL BRONZO RECA UNA DATA E RILIEVI","SIMILI AI NODI DEL BAMBÙ.",
     Shot::Ball,Shot::Ball,"","","","",""}
};
constexpr const char* shots[]={"PIETRA","PALLA PIENA","GRANATA","NORMALE","PESANTE","MASSO","MACIGNO"};
constexpr int firstTab=220,tabStep=144,tabWidth=138,tabCount=std::size(cards);
string number(int n){return "0"+std::to_string(n+1);}
constexpr int bottom=479;

void keycap(Frame& f,int x,int y,int w,const string& label,bool selected=false) {
    f.rect(x,y,w,34,Black);
    f.rect(x+1,y+1,w-2,31,selected?Oak:Steel);
    f.rect(x+1,y+1,w-2,1,selected?Cream:Lilac);
    f.rect(x+2,y+18,w-4,13,selected?Bronze:Navy);
    f.centered(x+w/2+1,y+11,label,Black);
    f.centered(x+w/2,y+9,label,selected?Ivory:Silver);
}

void displayCase(Frame& f,const Image& img,const Card& c,int scale) {
    constexpr int center=257,base=350;
    f.panel(8,67,498,309);
    f.rect(17,77,480,34,Navy);
    f.centered(center+2,86,c.title,Black,3);
    f.centered(center,84,c.title,Cream,3);
    // Graduated, dithered blue backing. Every sprite texel has an integer footprint.
    for(int y=113;y<base;++y) for(int x=17;x<497;++x) {
        const int u=x-center,v=(y-290)*2;
        const int dist=u*u+v*v+((x^y)&1)*4900+((x&2)^(y&2))*850;
        f.put(x,y,dist<34000?Lake:dist<62000?Steel:dist<96000?Navy:Midnight);
    }
    for(int side:{-1,1}) {
        for(int i=0;i<20;++i) {
            const int tick=side*(i%5==0?10:4);
            f.line(center+side*232,122+i*11,center+side*232-tick,122+i*11,i%5==0?Copper:Steel);
        }
        f.line(center+side*215,121,center+side*230,121,Oak);
    }
    f.rect(17,base-10,480,10,Soot);
    f.rect(17,base,480,3,Copper);
    f.rect(17,base+3,480,8,Oak);
    f.rect(17,base+11,480,5,Bronze);
    f.rect(17,base+1,480,1,Cream);
    for(int x=20;x<495;x+=8) f.rect(x,base+5,3,3,Bronze);
    for(int i=0;i<4;++i)f.rect(82+13*i,base-2-i,350-26*i,3+2*i,Black);
    for(int y=0;y<img.h;++y) for(int x=0;x<img.w;++x) {
        const auto color=img.at(x,y);
        if(color)f.rect(center+(x-img.w/2)*scale,base+(y-img.h)*scale,scale,scale,color);
    }

    f.panel(8,380,498,94);
    f.text(28,396,"STORIA",Gold);
    f.text(142,396,c.period,Silver);
    f.rect(28,418,456,1,Steel);
    f.text(28,427,c.history1,Ivory);
    f.text(28,448,c.history2,Ivory);
}

void mark(Frame& f,int x) {
    // Folded bookmark at the top left. The active card has a separate baseline and arrow.
    f.rect(x,12,14,14,Black);
    f.rect(x+1,13,12,9,Teal);f.rect(x+1,13,12,1,Ice);
    f.rect(x+3,14,1,7,Surf);f.rect(x+10,14,1,7,Surf);
    for(int k=0;k<5;k++)for(int s:{0,1}) {
        int u=x+(s?12-k:1);
        f.rect(u-1,21+k,k+3,1,Black);
    }
    for(int k=0;k<4;k++)for(int s:{0,1}){
        int u=x+(s?8+k:1);f.rect(u,21+k,5-k,1,Teal);
    }
}
void hillside(Frame& f,int x,bool restored,int dy){
    // Pixel drawing of the two states of the same fictional crest.
    constexpr int upper[]={37,36,35,34,32,31,30,29,25,24,20,19,17,14,12,11,8,7,7,5,4,3,4,4,6,9,11,12,16,19,21,23,24,26,29,30,31,33,35,35,36,37};
    constexpr int lower[]={37,36,35,34,32,31,30,29,25,24,20,19,17,14,12,11,8,7,7,14,19,24,26,27,26,24,21,15,16,19,21,23,24,26,29,30,31,33,35,35,36,37};
    int y=256+dy;
    f.rect(x-1,y-1,170,48,Black);f.rect(x,y,168,46,Steel);
    f.rect(x,y+14,168,32,Lake);
    for(int i=0;i<42;++i){
        int h=(restored?upper:lower)[i],u=x+4*i;
        f.rect(u,y+h,4,46-h,Black);f.rect(u,y+h+2,4,44-h,Umber);
        f.rect(u,y+h+3,4,4,i%4==0?Oak:Bronze);
        f.rect(u,y+h+6,4,3,i%3==0?Soot:Smoke);
        f.rect(u,y+h,4,2,restored&&h<lower[i]?Teal:Gold);
        if(i%3==1)f.rect(u+1,y+h+2,2,1,Cream);
        if(!restored&&upper[i]<lower[i]&&i%2==0)f.rect(u,y+upper[i],4,2,White);
        if(i%2==1&&h<30)f.rect(u-2,y+h+11,5,2,Soot);
    }
}
void repairCard(Frame& f){
    f.text(535,168,"RIPARA CRESTA",Gold);
    f.text(827,168,"IN PROVA",Teal);
    f.text(535,188,"M AL POSTO DEL TIRO. UNA VOLTA",Ivory);
    f.text(535,208,"RIPRISTINA UNO SCAVO FINO AL",Ivory);
    f.text(535,228,"PROFILO INIZIALE DELLA CRESTA.",Ivory);
    f.rect(527,250,409,83,Navy);
    f.centered(623,258,"SCAVO",Silver);f.centered(839,258,"RIPRISTINO",Silver);
    hillside(f,539,false,22);hillside(f,755,true,22);
    f.rect(717,299,19,5,Gold);
    for(int i=0;i<11;++i)f.rect(735+i,291+i,1,21-i*2,Gold);
    f.text(535,347,"IL RIVALE PUÒ SUPERARE LA CRESTA",Ivory);
    f.text(535,368,"O SCAVARLA DI NUOVO.",Ivory);
    f.text(535,390,"SLITTA FERMA. NESSUN RIPARO.",Teal);
    f.rect(527,412,409,50,Navy);
    f.centered(731,420,"LA SLITTA E QUESTA MOSSA SONO",Silver);
    f.centered(731,440,"INVENZIONI DEL GIOCO.",Silver);
}

void rules(Frame& f,const Card& c,bool locked) {
    f.panel(511,67,441,407);
    f.rect(520,77,423,34,Navy);
    f.centered(663,86,"REGOLE DI GIOCO",Black,3);
    f.centered(662,84,"REGOLE DI GIOCO",Cream,3);
    const bool sled=c.primary==Shot::Ball&&c.secondary==Shot::Ball;
    const int row=sled?118:124;
    f.text(535,row,"TIRO",Silver);
    f.centered(754,row,"DANNO",Silver);
    f.centered(876,row,"SCAVO",Silver);
    auto shotRow=[&](Shot shot,int y){
        const auto stats=duel::stats(shot);
        f.rect(527,y-6,409,26,Navy);
        f.text(535,y,shots[int(shot)],Ivory);
        f.centered(754,y,shot==Shot::Delayed?"2 / 3":std::to_string(stats.damage),Gold);
        f.centered(876,y,std::to_string(stats.radius)+" PX",Teal);
    };
    if(sled){
        shotRow(c.primary,141);
        return repairCard(f);
    }
    shotRow(c.primary,152);
    if(c.primary!=c.secondary)shotRow(c.secondary,181);
    f.text(535,211,"RAGGIO DI SCAVO IN PIXEL.",Silver);
    f.rect(529,236,405,1,Steel);
    f.text(535,248,"CADENZA E SCORTE",Gold);
    f.text(535,272,c.cost1,Ivory);
    f.text(535,293,c.cost2,Ivory);
    f.rect(529,318,405,1,Steel);
    f.text(535,330,"MOVIMENTO",Gold);
    const bool mobile=c.primary!=Shot::Stone&&c.primary!=Shot::Boulder;
    f.text(691,330,locked?"DISATTIVATO":mobile?"ATTIVO":"POSTAZIONE FISSA",locked?Orange:Teal);
    if(locked&&mobile){
        f.text(535,354,"RESTI SULLA STESSA PIAZZOLA.",Ivory);
        f.text(535,375,"NESSUN RIPARO DISPONIBILE.",Ivory);
    } else {
        f.text(535,354,c.move1,Ivory);
        f.text(535,375,c.move2,Ivory);
        f.text(535,396,c.move3,Ivory);
    }
    f.rect(527,423,409,40,Navy);
    f.centered(731,427,c.primary==Shot::Boulder?"NESSUN RIPARO INIZIALE.":"IL RIPARO ASSORBE UN PUNTO",Silver);
    f.centered(731,445,c.primary==Shot::Boulder?"TAB   MASSO O MACIGNO":"AL PROSSIMO CENTRO.",Silver);
}
}

void Game::openCatalog(){
    catalogPin=-1;
    catalogOrigin=phase;
    catalogSide=phase==Phase::Setup&&cursor==Berto?1:0;
    catalogItem=int(options.pieces[catalogSide^int(swapped&&!series())]);
    phase=Phase::Catalog;
}
void Game::catalogKey(SDL_Keycode k,bool enter){
    if(k==SDLK_ESCAPE){catalogPin=-1;phase=catalogOrigin;}
    else if(k==SDLK_F){
        if(catalogPin<0)catalogPin=catalogItem;
        else {catalogItem=catalogPin;catalogPin=-1;}
    }
    else if(k==SDLK_TAB)catalogSide^=1;
    else if(k==SDLK_LEFT||k==SDLK_UP)catalogItem=(catalogItem+tabCount-1)%tabCount;
    else if(k==SDLK_RIGHT||k==SDLK_DOWN)catalogItem=(catalogItem+1)%tabCount;
    else if(k>=SDLK_1&&k<=SDLK_5)catalogItem=int(k-SDLK_1);
    else if(enter) {
        options.pieces[catalogSide^int(swapped&&!series())]=Piece(catalogItem);
        catalogPin=-1;
        prepare(catalogSide);
        sound::play(sound::Cue::Confirm);
    }
}
void Game::catalogTap(float x,float y){
    if(y>=18&&y<52&&x>=firstTab&&x<firstTab+tabCount*tabStep&&int(x-firstTab)%tabStep<tabWidth)
        catalogItem=int(x-firstTab)/tabStep;
    if(y>=77&&y<111&&x>=805&&x<943)key(SDLK_F);
    if(y<bottom+10||y>=bottom+44)return;
    if(x>=18&&x<210) key(SDLK_ESCAPE);
    else if(x>=218&&x<402) key(x<310?SDLK_LEFT:SDLK_RIGHT);
    else if(x>=410&&x<624) key(SDLK_TAB);
    else if(x>=632&&x<942) key(SDLK_RETURN);
}
void Game::drawCatalog(Frame& f) const {
    f.rect(0,0,Width,Height,Black);
    f.panel(8,8,944,54);
    f.centered(112,17,"CATALOGO",Bronze,3);f.centered(111,15,"CATALOGO",Gold,3);
    f.centered(111,40,"1-5 / 5",Silver);
    for(int i=0;i<tabCount;++i){
        int x=firstTab+i*tabStep;
        keycap(f,x,18,tabWidth,std::to_string(i+1)+" "+cards[i].tab,i==catalogItem);
        if(i==catalogItem){
            f.rect(x+6,47,tabWidth-12,2,Gold);
            for(int j=0;j<6;++j)f.rect(x+tabWidth/2-5+j,50+j,11-2*j,1,Ivory);
        }
        if(i==catalogPin)mark(f,x+7);
    }
    const Card& c=cards[catalogItem];
    if(catalogItem==int(Piece::Trebuchet))displayCase(f,art.trebuchet,c,2);
    else displayCase(f,art.units[catalogItem],c,catalogItem==int(Piece::Paladin)?2:3);
    rules(f,c,!options.movement);
    keycap(f,805,77,138,catalogPin<0?"F FISSA":catalogItem==catalogPin?"F LIBERA":"F TORNA "+number(catalogPin));
    if(catalogPin>=0)f.rect(807,78,134,2,Teal);
    f.panel(8,bottom,944,54);
    keycap(f,18,bottom+10,192,"ESC  INDIETRO");
    keycap(f,218,bottom+10,184,"<  SFOGLIA  >");
    keycap(f,410,bottom+10,214,"TAB  CAMBIA LATO");
    keycap(f,632,bottom+10,310,"",true);
    portrait(f,642,bottom+15,players[catalogSide],catalogSide,0,1);
    const string confirm=string("INVIO ")+(catalogSide?"DX ":"SX ")+first(catalogSide)+" / "+number(catalogItem);
    f.centered(802,500,confirm,Black);
    f.centered(801,498,confirm,Ivory);
}
}

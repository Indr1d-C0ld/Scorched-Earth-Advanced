// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "venti.hpp"
#include "intenzioni.hpp"
#include <algorithm>
#include <array>
#include <string>

namespace sea {
namespace {
using namespace duel;
using std::string;
const char* pieces[]={"BALLISTA","NAPOLEON","PALADIN","TRABUCCO","HWANGJA"};
const char* fields[]={"CRESTA 631","VALICO","VETTA","DUE CRINALI","SELLA LATERALE"};
const char* positions[]={"CLASSICO","RAVVICINATO","AVANTI A SIN.","AVANTI A DES."};
const char* strengths[]={"DEBOLE","MEDIA","FORTE"};
const char* winds[]={"CALMO","VERSO SINISTRA","VERSO DESTRA","RAFFICHE"};
const char* shots[]={"PIETRA","PALLA PIENA","GRANATA","NORMALE","PESANTE","MASSO","MACIGNO"};
void hint(Frame& f,int y,const std::string& str){
    f.centered(481,y+2,str,Black);
    f.centered(480,y,str,Ivory);
}
void option(Frame& f,int x,int y,int w,std::string_view item,bool focus){
    if(focus){
        f.rect(x,y,w,31,Black);f.rect(x+1,y+1,w-2,29,Oak);
        f.rect(x+2,y+2,w-4,25,Bronze);f.rect(x+2,y+1,w-4,1,Gold);
        f.rect(x+2,y+3,w-4,13,Oak);
        f.text(x+13,y+8,">",Cream);
        f.text(x+w-24,y+8,"<",Cream);
    } else {
        f.rect(x,y+30,w,1,Navy);
    }
    f.centered(x+w/2,y+9,item,Black);f.centered(x+w/2,y+8,item,focus?Ivory:Silver);
}
void crest(Frame& f,int x,int y,Index color){
    for(int i=0;i<7;++i) {
        f.rect(x-6+i,y+i,13-2*i,1,color);
        f.rect(x-6+i,y-i,13-2*i,1,color);
    }
    f.rect(x-2,y-2,5,5,Umber);f.rect(x-1,y-1,2,2,White);
}
const char* timeLabel(CpuTime t){
    return t==CpuTime::One?"1 SEC":t==CpuTime::Three?"3 SEC":"MANUALE";
}
void clockButton(Frame& f,CpuButton box,CpuTime time){
    const int cx=box.x+box.w/2;
    f.panel(box.x,box.y,box.w,box.h);
    f.rect(box.x+4,box.y+4,box.w-8,box.h-8,Steel);
    f.centered(cx,box.y+box.h/2-12,"F3  TEMPO CPU",Ice,1);
    f.centered(cx,box.y+box.h/2-2,timeLabel(time),Cream);
}
void logo(Frame& f){
    const string title="SCORCHED EARTH";
    for(int y=5;y>=1;--y) {
        for(int x=-2;x<=2;++x) f.centered(480+x,43+y,title,Black,6);
    }
    f.centered(480,44,title,Umber,6);
    for(int dx:{-2,2})for(int dy:{-2,2})f.centered(480+dx,41+dy,title,Black,6);
    f.centered(480,41,title,Ivory,6);
    for(int y=42;y<83;++y)for(int x=226;x<736;++x){
        auto& p=f.data[y*Width+x];
        if(p==Ivory) p=y<50?Cream:y<60?Gold:y<64?Bronze:y<77?Amber:Gold;
    }
    f.centered(481,100,"A D V A N C E D",Black,3);
    f.centered(480,98,"A D V A N C E D",Cream,3);
    for(int dx:{-1,1}) {
        int begin=480+dx*152,end=480+dx*249;
        f.line(begin,106,end,106,Black);f.line(begin,108,end,108,Cream);
        f.line(begin,109,end,109,Oak);
        crest(f,end,108,Gold);
    }
}

}
void Game::drawScore(Frame& f) const {
    // The scoreboard stays in player order even when their portraits swap in the valley.
    const string field=generated?"SEME "+mapCode():fields[int(options.field)];
    f.panel(226,62,508,397);
    f.centered(480,79,field,Teal);
    string title=!swapped?"FINE ANDATA":score.winner()==2?"SERIE PARI":
                 string("VINCE ")+first(score.winner());
    f.centered(480,106,title,Cream,3);
    f.rect(244,140,472,1,Steel);
    if(!swapped) {
        for(int i=0;i<2;++i){
            int x=258+233*i;
            portrait(f,x,157,players[i],i,score.outward[i]>score.outward[i^1]?2:0);
            f.text(x+65,158,full(i),i?Orange:Teal);
            f.text(x+65,181,std::to_string(score.outward[i]),Ivory,3);
        }
        f.rect(244,221,472,1,Steel);
        f.centered(480,235,"APRE "+string(first(1))+" / "+string(pieces[int(options.pieces[0])]),Cream);
        f.centered(480,259,string(first(0))+" / "+string(pieces[int(options.pieces[1])]),Silver);
        const int gap=std::abs(score.outward[0]-score.outward[1]);
        const string behind=first(score.outward[0]>score.outward[1]);
        const string hint=gap==0?"DECIDE IL RITORNO":
                          gap==4?behind+" PAREGGIA SOLO CON +4":
                          behind+" PAREGGIA CON +"+std::to_string(gap)+" E VINCE CON +"+std::to_string(gap+1);
        f.rect(245,286,470,34,Steel);
        f.centered(480,296,hint,Ivory);
    } else {
        const auto& row=score.returning;
        f.centered(480,155,row[0]==row[1]?"RITORNO PARI":
                   string("VINCE IL RITORNO / ")+first(row[0]<row[1]),Silver);
        for(int i=0;i<2;++i){
            int x=524+126*i;
            portrait(f,x-53,182,players[i],i,score.winner()==i?2:0,1);
            f.centered(x+11,188,first(i),i?Orange:Teal);
        }
        f.text(275,217,"ANDATA",Silver);
        f.text(275,247,"RITORNO",Silver);
        f.rect(245,276,470,45,Steel);
        f.text(275,290,"TOTALE",Cream);
        for(int i=0;i<2;++i){
            int x=524+126*i;
            f.centered(x,217,std::to_string(score.outward[i]),Ivory);
            f.centered(x,247,std::to_string(row[i]),Ivory);
            f.centered(x,287,std::to_string(score.total(i)),score.winner()==i?Gold:Ivory,3);
        }
    }
    const char* mid[]={"GIOCA IL RITORNO","ABBANDONA SERIE"};
    const char* end[]={"NUOVA SERIE","PREPARA PARTITA","MENU"};
    for(int i=0;i<(swapped?3:2);++i)
        option(f,310,SeriesButtonsY+36*i,340,swapped?end[i]:mid[i],cursor==i);
    if(!swapped)f.centered(480,424,"STESSO CAMPO, POSTI INVERTITI",Silver);
}

void Game::drawMenu(Frame& f) const {
    art.land(f,view,state.ground,initial,coast,&state);
    for(int i=0;i<2;++i) art.piece(f,view,state.units[i],i);
    if(phase==Phase::Title){
        logo(f);
        f.panel(295,TitleY-13,370,237);
        constexpr const char* labels[]={"DUELLO RAPIDO","PREPARA PARTITA","CATALOGO","COME SI GIOCA","SFIDE","ESCI"};
        for(int i=0;i<count();++i)option(f,310,TitleY+36*i,340,labels[i],cursor==i);
    } else if(phase==Phase::Setup) {
        drawBadges(f);
        if(hasComputer())clockButton(f,CpuSetup,cpuDelay);
        // Independent, idempotent shortcuts. The cards describe one shared
        // backdrop, leaving both player selectors and every setup row intact.
        for(int i=0;i<2;++i){
            const int x=BadgeX+i*BadgeStep,y=LandscapeY;
            const bool selected=coast==bool(i);
            const auto& picture=i?art.coastSky:art.sky;
            f.panel(x,y,BadgeW,LandscapeH);
            f.rect(x+5,y+5,BadgeW-10,LandscapeH-10,selected?Oak:Navy);
            f.rect(x+6,y+6,53,42,Black);
            const int sx=i?655:970,sy=i?342:315;
            for(int u=0;u<51;++u)for(int v=0;v<40;++v)
                f.put(x+7+u,y+7+v,picture.at(sx+u*5,sy+v*6));
            f.rect(x+64,y+8,17,17,selected?Bronze:Steel);
            f.text(x+67,y+10,i?"R":"D",Ivory);
            f.text(x+86,y+13,"PAESAGGIO",selected?Cream:Silver,1);
            if(selected)crest(f,x+161,y+16,Gold);
            f.text(x+64,y+29,i?"CAPO RAME":"DOLOMITI",selected?Ivory:Silver);
        }
        f.panel(224,6,512,480);
        f.text(253,17,"PREPARA PARTITA",Cream);
        f.rect(449,11,108,26,Steel);
        f.centered(503,17,"S  SEME",Ice);
        f.rect(563,11,161,26,Bronze);
        f.centered(643,17,"C  CATALOGO",Ivory);
        art.preview(f,state,240,41,coast);
        const char* labels[]={full(0),full(1),"TERRENO","SCHIERAMENTO",
            "VENTO","INTENSITÀ","MOVIMENTO","MIRA","MODALITÀ","AVVERSARIO"};
        const bool layered=options.twoWinds;
        const bool calm=!layered&&options.wind==Wind::Calm;
        const int strength=layered?options.layerStrength:options.strength;
        f.panel(BadgeX,WindButtonY,BadgeW,WindButtonH);
        f.rect(BadgeX+6,WindButtonY+5,BadgeW-12,23,layered?Oak:Steel);
        f.rect(BadgeX+12,WindButtonY+7,18,18,layered?Bronze:Navy);
        f.text(BadgeX+16,WindButtonY+9,"V",Ivory);
        f.text(BadgeX+39,WindButtonY+9,"DUE VENTI",layered?Cream:Silver);
        if(layered)crest(f,BadgeX+158,WindButtonY+16,Gold);
        f.centered(BadgeX+90,WindButtonY+31,"LE CORRENTI SI INVERTONO",layered?Ivory:Silver,1);
        f.centered(BadgeX+90,WindButtonY+42,"OGNI 2 TURNI",layered?Gold:Silver,1);
        const int right=BadgeX+BadgeStep;
        const bool layeredSoil=options.strata!=Strata::Off;
        f.panel(right,WindButtonY,BadgeW,WindButtonH);
        f.rect(right+6,WindButtonY+5,BadgeW-12,23,layeredSoil?Oak:Steel);
        f.rect(right+12,WindButtonY+7,18,18,layeredSoil?Bronze:Navy);
        f.text(right+16,WindButtonY+9,"G",Ivory);
        f.text(right+39,WindButtonY+9,"STRATI",layeredSoil?Cream:Silver);
        f.text(right+129,WindButtonY+9,layeredSoil?"SÌ":"NO",layeredSoil?Teal:Ivory);
        f.centered(right+90,WindButtonY+31,"LA ROCCIA SI SCAVA",layeredSoil?Ivory:Silver,1);
        f.centered(right+90,WindButtonY+42,"PIÙ LENTAMENTE",layeredSoil?Gold:Silver,1);
        const string values[]={pieces[int(options.pieces[0])],pieces[int(options.pieces[1])],
             generated?"SEME "+mapCode():fields[int(options.field)],positions[int(options.deployment)],winds[int(options.wind)],
             calm?"NON ATTIVA":strengths[strength-1],
             options.movement?"ATTIVO":"DISATTIVO",assisted?"ARCADE":"TATTICA",
             practice()?"ALLENAMENTO":series()?"ANDATA E RITORNO":"DUELLO",intento::modi[int(controller)]};
        static_assert(std::size(values)==Begin&&std::size(labels)==Begin);
        for(int i=0;i<Begin;++i){
            int y=SetupY+SetupStep*i;
            bool focus=cursor==i,locked=calm&&i==Intensity;
            f.rect(236,y,488,SetupStep-2,focus?Steel:Navy);
            f.text(253,y+6,series()&&i<2?string(i?"DX ":"SX ")+first(i):labels[i],focus?White:locked?Lilac:Silver);
            if(layered&&i==Weather){
                f.text(436,y+6,"ALTO",Ice);
                proof::freccia(f,501,y+13,state.upperWind,true,false);
                f.text(521,y+6,std::to_string(std::abs(state.upperWind)),White);
                f.text(553,y+6,"BASSO",Cream);
                proof::freccia(f,631,y+13,state.wind,false,false);
                f.text(650,y+6,std::to_string(std::abs(state.wind)),White);
            }else f.centered(575,y+6,values[i],i==0?Teal:i==1?Orange:locked?Lilac:Cream);
            if(!locked){
                f.text(412,y+6,"<",focus?Gold:Lake);f.text(697,y+6,">",focus?Gold:Lake);
            }
        }
        option(f,236,SetupY+SetupStep*Begin,488,series()?"INIZIA SERIE":"INIZIA DUELLO",cursor==Begin);
        option(f,236,SetupY+SetupStep*Back,488,"INDIETRO",cursor==Back);
    } else {
        art.land(f,view,next.ground,initial,coast,&state);
        for(int i=0;i<2;++i) if(next.units[i].hp) art.armed(f,view,next.units[i],i,next.units[i].aim.angle);
        if(challenge.active){drawChallengePanel(f,false);return;}
        if(series()) {
            drawScore(f);
            f.panel(146,493,668,36);
            hint(f,504,"VINCE CHI CONSERVA PIÙ INTEGRITÀ IN DUE MANCHE");
            return;
        }
        f.panel(234,generated?104:122,492,generated?270:252);
        for(int i=0;i<2;++i)portrait(f,252+408*i,141,playerID(i),i,next.winner==i?2:0);
        if(generated) f.centered(480,118,"SEME "+mapCode(),Teal);
        f.centered(480,147,next.winner==2?"PAREGGIO":string("VINCE ")+name(next.winner),Cream,3);
        f.centered(480,182,"INTEGRITÀ   "+std::to_string(next.units[0].hp)+" - "+std::to_string(next.units[1].hp),Silver);
        const char* labels[]={"RIVINCITA CAMBIA LATO","RIPETI IDENTICA","PREPARA PARTITA","MENU"};
        for(int i=0;i<4;++i)option(f,310,213+36*i,340,labels[i],cursor==i);
    }
    f.panel(146,493,668,36);
    hint(f,504,phase==Phase::Setup&&cursor==Weather&&options.twoWinds?"< >  SCAMBIA I VERSI INIZIALI    V  VENTO UNICO":
              phase==Phase::Setup&&cursor==Weather?"< >  SCEGLI IL VENTO    V  DUE VENTI":
              phase==Phase::Setup&&cursor==Opponent?intento::aiuti[int(controller)]:
              phase==Phase::Setup&&hasTrebuchet()&&controller==Controller::Classic?"COMPUTER IN PROVA  /  CONFRONTA POCHE MIRE":
              phase==Phase::Setup&&cursor==Terrain?"< >  PROFILO    S  SCEGLI IL SEME    ESC  INDIETRO":
              phase==Phase::Setup&&cursor==Intensity&&!options.twoWinds&&options.wind==Wind::Calm?"VENTO CALMO    SCEGLI UNA DIREZIONE O RAFFICHE":
              phase==Phase::Setup&&series()?"AL RITORNO SCAMBIATE I POSTI. I PEZZI RESTANO.":
              phase==Phase::Setup?"FRECCE  CAMBIA    INVIO  CONFERMA    ESC  INDIETRO":
                                  "FRECCE  SCEGLI    INVIO  CONFERMA    F1  AIUTO");
}

void Game::drawGuide(Frame& f) const {
    f.panel(142,42,676,456);
    f.centered(480,64,guideDetails?"I CINQUE PEZZI":"COME SI GIOCA",Cream,3);
    if(guideDetails){
        struct Section { const char *title,*a,*b; };
        const Section rows[]={
          {"BALLISTA","TIRA OGNI TURNO E RESTA FERMA.","IL RIPARO ASSORBE UN PUNTO AL PRIMO CENTRO."},
          {"NAPOLEON","UNA GRANATA PER SCAVARE O PALLA PER COLPIRE.","LA MANOVRA DÀ RIPARO MA CONSUMA IL TURNO."},
          {"PALADIN","DOPO IL PESANTE SERVE UN TIRO NORMALE.","IN MANOVRA SOLO NORMALE. OTTIENI UN RIPARO."},
          {"TRABUCCO","MASSO A OGNI TURNO O UN MACIGNO ENTRO IL 10.","IL MACIGNO CADE DOPO LA RISPOSTA DEL RIVALE."},
          {"HWANGJA","PALLA PIENA O M PER RIPARARE UNA CRESTA.","SCEGLI CON < >. UN SOLO USO AL POSTO DEL TIRO."},
          series()?Section{"ANDATA E RITORNO","SCAMBIATE I POSTI. I PEZZI RESTANO.","SOMMATE LE INTEGRITÀ DELLE DUE MANCHE."}:
                   Section{"ALLENAMENTO","R NEL RIEPILOGO RIPRISTINA IL TURNO.","INVIO CONFERMA. CONTROLLI ENTRAMBI I LATI."},
          {"MIRA","ARCADE ANTICIPA IL PUNTO DI IMPATTO.","TATTICA MOSTRA SOLO LA PARTENZA DEL TIRO."}};
        for(int i=0;i<7;++i){
            int y=90+49*i;
            f.text(170,y,rows[i].title,Gold);
            f.text(170,y+16,rows[i].a,Ivory);
            f.text(170,y+32,rows[i].b,Silver);
        }
    } else {
    f.centered(480,101,"DUE GIOCATORI   /   QUATTRO PUNTI INTEGRITÀ",Teal);
    f.centered(480,123,"RIDUCI IL RIVALE A ZERO O RESTA IN VANTAGGIO",Silver);
    f.centered(480,144,"DOPO 12 TURNI. UN VARCO SERVE A ENTRAMBI.",Silver);
    f.rect(170,170,620,1,Steel);
    const char* commands[]={"SU / GIÙ","SINISTRA / DESTRA","TAB","M","SPAZIO","INVIO","W A S D / TRASCINA",
                             "ROTELLA / + -","0 / 1 / 2 / 3","H / F11 / ESC","F2"};
    const char* actions[]={"ANGOLO   MAIUSC PER 5 GRADI","FORZA    MAIUSC PER 5 PUNTI","TIRO O PROFILO DOPO IL COLPO",
                         "PREPARA O ANNULLA LA MANOVRA","CONFERMA IL TIRO O LA MANOVRA","PASSA IL TURNO DOPO IL TIRO",
                         "SPOSTA LA VISUALE","ZOOM LIBERO","MAPPA / DUELLO / PEZZI","PANNELLI / SCHERMO / PAUSA",muted?"RIATTIVA EFFETTI SONORI":"DISATTIVA EFFETTI SONORI"};
    for(int i=0;i<11;++i){
        int y=183+21*i;
        f.text(169,y,commands[i],Gold);f.text(422,y,actions[i],Ivory);
    }
    f.rect(166,CpuGuideY-3,628,20,Steel);
    f.text(169,CpuGuideY,string("F3 TEMPO CPU ")+timeLabel(cpuDelay),Gold);
    f.text(422,CpuGuideY,"1 S / 3 S / INVIO PER IL VIA",Ivory);
    }
    f.rect(170,438,620,1,Steel);
    f.centered(330,458,guideDetails?"TAB  COMANDI":"TAB  I CINQUE PEZZI",Gold);
    f.centered(635,458,"F1 O INVIO  INDIETRO",Teal);
}

void Game::drawHUD(Frame& f) const {
    const auto& shown=landed()?next:state;
    for(int i=0;i<2;++i){
        int x=i?711:9;
        Index ink=i?Orange:Teal;
        bool active=state.active==i;
        const auto& unit=shown.units[i];
        f.panel(x,8,240,66);
        const bool hit=landed()&&prediction.kind==Hit::Unit&&prediction.target==i&&prediction.damage;
        portrait(f,x+(i?183:9),17,playerID(i),i,hit?1:0);
        int tx=x+(i?14:69);
        f.text(tx,18,name(i),active?Ivory:Silver);
        f.text(tx,38,pieces[int(unit.piece)],ink);
        const char* seat=cpuDelay==CpuTime::One?"CPU":cpuDelay==CpuTime::Three?"CPU 3S":"CPU M";
        f.text(tx+114,42,hasComputer()&&(i^int(swapped))?seat:"LOCALE",Silver,1);
        for(int j=0;j<4;++j){
            int bx=tx+21*j;
            f.rect(bx,56,18,8,Black);f.rect(bx+1,57,16,6,j<unit.hp?ink:Index(Steel));
            if(j<unit.hp)f.rect(bx+1,57,16,1,White);
        }
        if(unit.cover) f.text(tx+90,57,"RIPARO",Cream,1);
        if(active) {
            f.rect(x+10,71,220,2,ink);crest(f,tx+144,25,ink);
        }
    }
    if(generated){
        f.panel(306,8,348,66);
        f.text(326,18,"TURNO "+std::to_string(state.turn)+"/12",Cream);
        f.text(502,18,"SEME "+mapCode(),Teal);
    }else{
        f.panel(342,8,276,66);
        f.centered(480,18,"TURNO "+std::to_string(state.turn)+" / 12",Cream);
    }
    if(!options.twoWinds) {
        string wind=state.wind==0?"CALMO":(state.wind>0?"> ":"< ")+std::to_string(std::abs(state.wind));
        f.centered(480,38,"VENTO "+wind,Ivory);
    }
    if(series()) {
        f.centered(480,58,string(swapped?"RITORNO 2/2":"ANDATA 1/2")+"    F1   /   ZOOM "+std::to_string(int(std::lround(view.z*100)))+"%",Gold,1);
    } else f.centered(480,58,string(practice()?"ALLENAMENTO   /   ":"")+"F1  AIUTO   /   ZOOM "+std::to_string(int(std::lround(view.z*100)))+"%",practice()?Gold:Silver,1);

    drawWarning(f);
    if(phase==Phase::Action) return;
    f.panel(8,465,944,66);
    if(phase==Phase::Review) {
        string msg;
        switch(prediction.kind){
        case Hit::Launched:msg="MACIGNO IN VOLO";break;
        case Hit::Unit:msg=string(name(prediction.target))+(prediction.damage?"   -"+std::to_string(prediction.damage):"   RIPARO");break;
        case Hit::Ground:msg="TERRENO SCAVATO";break;
        case Hit::LeftField:msg="FUORI CAMPO";break;
        case Hit::Repaired:msg="CRESTA RIPARATA";break;
        case Hit::Moved:msg="MANOVRA COMPLETATA";break;
        default:msg="";break;
        }
        if(prediction.kind==Hit::Ground&&!prediction.path.empty()){
            int x=int(prediction.path.back().x);
            if(x>=0&&x<W&&x>800&&x<1120) msg="CRESTA COLPITA";
        }
        if(options.strata!=Strata::Off&&prediction.kind==Hit::Ground)
            msg+=prediction.layer>=0?" / ROCCIA":" / TERRA";
        f.text(33,479,msg,Cream);
        f.text(33,502,outline?"TAB  NASCONDI VECCHIO PROFILO":"TAB  MOSTRA VECCHIO PROFILO",Silver);
        f.centered(519,479,practice()?"R  RIPROVA IL TURNO":next.winner>=0?(series()?"FINE MANCHE":"DUELLO CONCLUSO"):"PROSSIMO TURNO",practice()?Gold:Silver);
        f.centered(519,502,willFall()?"CADUTA MACIGNO":next.winner>=0?"CLASSIFICA":name(next.active),Ivory);
        f.rect(663,476,271,43,Steel);f.centered(799,490,practice()?"INVIO  ACCETTA":"INVIO  CONTINUA",Cream);
        return;
    }
    const Unit& u=state.units[state.active];
    if(cpuTurn()) {
        clockButton(f,CpuClock,cpuDelay);
        if(cpuDelay==CpuTime::Manual){
            f.rect(CpuGo.x,CpuGo.y,CpuGo.w,CpuGo.h,Gold);
            f.rect(CpuGo.x+1,CpuGo.y+1,CpuGo.w-2,CpuGo.h-2,Bronze);
            f.centered(CpuGo.x+CpuGo.w/2,CpuGo.y+6,"INVIO",Cream);
            f.centered(CpuGo.x+CpuGo.w/2,CpuGo.y+26,"VIA",White);
        }
        if(controller==Controller::Corrector){
            string action=repairing()?"RIPARA CRESTA":movedOnly()?"MANOVRA":shots[int(aim.shot)];
            if(assisted&&options.strata!=Strata::Off&&aim.shot!=Shot::Delayed&&prediction.kind==Hit::Ground)
                action+=prediction.layer>=0?"  IMPATTO / ROCCIA":"  IMPATTO / TERRA";
            intento::riga(f,intent,state.active==0,full(1),action.c_str(),repairing()&&!incoming());
        }else if(hasTrebuchet()){
            f.centered(480,478,string(full(1))+"  /  CPU  /  "+(repairing()?"RIPARA CRESTA":movedOnly()?"MANOVRA":shots[int(aim.shot)]),Cream);
            const string why=next.winner==state.active?"PROVO A CHIUDERE SUBITO":
                repairing()?"RIPARO LA CRESTA PER FERMARE IL MACIGNO":
                movedOnly()?"RINUNCIO AL TIRO PER METTERMI AL RIPARO":
                aim.move?"AVANZO E CERCO RIPARO":aim.shot==Shot::Delayed?"È FERMO. POSSO RISCHIARE IL MACIGNO":
                incoming()?"RISPONDO PRIMA DELLA CADUTA":"PROVO IL CENTRO DIRETTO";
            f.centered(480,501,why,Silver);
        }else f.centered(480,490,string(full(1))+"   /   IL COMPUTER PRENDE LA MIRA",Cream);
        return;
    }
    if(repairing())return drawRepairPanel(f);
    for(int x:{177,348,562,757})f.rect(x,476,1,44,Steel);
    f.centered(93,478,"ANGOLO",Silver);
    f.centered(93,500,"< "+std::to_string(aim.angle)+"^ >",movedOnly()?Lake:Cream);
    f.centered(263,478,"FORZA",Silver);
    f.centered(263,500,"< "+std::to_string(aim.power)+" >",movedOnly()?Lake:Cream);
    f.centered(453,478,"TAB  TIRO",Silver);
    f.centered(453,500,movedOnly()?"NESSUN TIRO":shots[int(aim.shot)],Ivory);
    if(u.piece==Piece::Hwangja){
        const bool ready=!choices(state).empty();
        f.centered(656,478,"M  RIPARA",Silver);
        f.centered(656,500,!u.charge?"USATA":state.turn>=12?"FINE":ready?"DISPONIBILE":"NESSUN VARCO",ready?Teal:Lake);
    }else{
        f.centered(656,478,"M  MANOVRA",Silver);
        f.centered(656,500,aim.move?"ANNULLA":canMove(state)?"DISPONIBILE":u.moved?"USATA":"FERMO",canMove(state)?Teal:Lake);
    }
    f.rect(769,476,171,44,Oak);
    f.centered(854,482,"SPAZIO",Ivory);
    f.centered(854,501,movedOnly()?"SPOSTA":"FUOCO",Cream);
    if(noticeTime>0)hint(f,442,notice);
    else if(assisted&&options.strata!=Strata::Off){
        const auto& impact=lineOfFire.path.empty()?prediction:lineOfFire;
        if(impact.kind==Hit::Ground){
            f.panel(361,431,238,31);
            f.centered(480,439,impact.layer>=0?"IMPATTO / ROCCIA":"IMPATTO / TERRA",impact.layer>=0?Ice:Cream);
        }
    }
}
void Game::draw(Frame& f) const {
    if(dialog==Dialog::Abandon&&!inMatch()) art.land(f,view,next.ground,initial,coast,&state);
    else if(dialog==Dialog::Guide&&!inMatch()) art.land(f,view,state.ground,initial,coast,&state);
    else if(phase==Phase::Challenges) drawChallenges(f);
    else if(phase==Phase::Players) drawPlayers(f);
    else if(phase==Phase::Catalog) drawCatalog(f);
    else if(phase==Phase::Seed) drawSeed(f);
    else if(!inMatch()) drawMenu(f);
    else {
        drawField(f);
        if(hud){
            drawHUD(f);
            if(options.twoWinds){
                proof::Segnali arrows{proof::Variante::Margini,{state.upperWind,state.wind},true,{},WindLine};
                if(descending||incoming()){
                    const auto& stone=state.pending[descending?state.active:1-state.active];
                    arrows.memoria=proof::Venti{stone.upperWind,stone.wind};
                }
                proof::disegna(f,art,*this,arrows);
            }
            if(challenge.active&&dialog==Dialog::None)drawChallengeStatus(f);
        }
    }
    if(dialog==Dialog::Guide) drawGuide(f);
    if(dialog==Dialog::Abandon){
        f.panel(218,160,524,184);
        f.centered(480,181,"ABBANDONARE LA SERIE?",Cream,3);
        f.centered(480,218,"TUTTI I PUNTI ANDRANNO PERSI",Silver);
        option(f,310,ConfirmButtonsY,340,"CONTINUA",pauseChoice==0);
        option(f,310,ConfirmButtonsY+36,340,"ABBANDONA SERIE",pauseChoice==1);
    }
    if(dialog==Dialog::Pause&&challenge.active)drawChallengePanel(f,true);
    else if(dialog==Dialog::Pause&&series()){
        f.panel(248,119,464,268);
        f.centered(480,142,swapped?"PAUSA / RITORNO":"PAUSA / ANDATA",Cream,3);
        drawPausePair(f);
        constexpr const char* choices[]={"RIPRENDI","COME SI GIOCA","ABBANDONA SERIE"};
        for(int i=0;i<3;++i)option(f,310,PauseButtonsY+36*i,340,choices[i],pauseChoice==i);
        f.centered(480,345,generated?"SEME "+mapCode():fields[int(options.field)],Teal);
    } else if(dialog==Dialog::Pause){
        f.panel(248,119,464,generated?290:265);
        drawPausePair(f);
        if(generated) f.centered(480,378,"SEME "+mapCode(),Teal);
        f.centered(480,142,"PAUSA",Cream,3);
        constexpr const char* labels[]={"RIPRENDI","COME SI GIOCA","ABBANDONA E TORNA AL MENU","ESCI DAL GIOCO"};
        for(int i=0;i<4;++i)option(f,310,218+36*i,340,labels[i],pauseChoice==i);
    }
}
}

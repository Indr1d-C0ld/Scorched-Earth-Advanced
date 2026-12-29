// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "sound.hpp"
#include <string>

namespace sea {
namespace {
using namespace duel;
using std::string;
using std::to_string;
struct Card {
    const char *title,*quote1,*quote2,*objective,*rule,*hint1,*hint2;
    int rival;
    Piece playerPiece,cpuPiece;
    std::uint32_t seed;
    Deployment deployment;
    Wind wind;
};
constexpr Card cards[]={
    {"UN PASSO PRIMA","IL MOTORE È CALDO.","LA COLLINA PUÒ ASPETTARE.",
     "VINCI CON ALMENO 3 TACCHE.","USA SEMPRE IL NORMALE A 9/92.",
     "CON M VEDI LA NUOVA PIAZZOLA.","PREMI ANCORA M PER ANNULLARE.",
     1,Piece::Paladin,Piece::Napoleon,170301,Deployment::Standard,Wind::Calm},
    {"IL FISCHIO CAMBIA","LO SENTI? ADESSO FISCHIA","DALLA PARTE OPPOSTA.",
     "VINCI ENTRO IL TURNO 7. PRIMI 3 TIRI A 18/83.","AL QUARTO TIRO PUOI CAMBIARE SOLO LA FORZA.",
     "CONFRONTA IL VENTO CON IL TURNO 5.","MAIUSC E FRECCIA CAMBIANO LA FORZA DI 5.",
     0,Piece::Ballista,Piece::Napoleon,170376,Deployment::Close,Wind::Gusts},
    {"UNA SOLA GRANATA","SULLA MIA CARTA QUESTA CIMA","HA I MINUTI CONTATI.",
     "VINCI CON ALMENO 2 TACCHE.","RESTA FERMA E MANTIENI LA MIRA A 15/75.",
     "TAB IN MIRA CAMBIA MUNIZIONE.","UNA BRECCIA PUÒ SERVIRE ANCHE A TITO.",
     3,Piece::Napoleon,Piece::Ballista,170343,Deployment::Close,Wind::Calm},
    {"UNA TACCA DI TROPPO","UN CINGOLO E DUE BULLONI.","CI SIAMO QUASI.",
     "VINCI CON UN SOLO PESANTE.","NON AVANZARE. MANTIENI 9/92 IN OGNI TIRO.",
     "IL RIPARO ASSORBE UN PUNTO AL PRIMO CENTRO.","DOPO IL PESANTE DEVI USARE IL NORMALE.",
     2,Piece::Paladin,Piece::Paladin,170517,Deployment::LeftForward,Wind::Calm}
};
constexpr const char* guns[]={"BALLISTA","NAPOLEON","PALADIN"};
constexpr const char* positions[]={"CLASSICO","RAVVICINATO","AVANTI A SINISTRA"};
constexpr int Top=93, CardStep=85, Bottom=452;
Settings setup(const Card& card){
    Settings options;
    options.pieces={card.playerPiece,card.cpuPiece};
    options.wind=card.wind;
    options.strength=card.wind==Wind::Gusts?3:2;
    options.deployment=card.deployment;
    return options;
}
void button(Frame& f,int x,int y,int w,const string& label,bool focus){
    f.rect(x,y,w,34,Black);
    f.rect(x+1,y+1,w-2,31,focus?Oak:Steel);
    f.rect(x+1,y+1,w-2,1,focus?Gold:Lilac);
    f.rect(x+2,y+18,w-4,13,focus?Bronze:Navy);
    f.centered(x+w/2+1,y+11,label,Black);
    f.centered(x+w/2,y+9,label,focus?Ivory:Silver);
}
}

void Game::showChallenges(int id){
    phase=Phase::Challenges;
    challenge.id=id;
    challenge.hint=false;
    const auto& card=cards[id];
    challenge.field=duel::start(setup(card),duel::generateTerrain(art.base,card.seed));
}
void Game::challengeKey(SDL_Keycode k,bool enter){
    int id=challenge.id;
    if(k==SDLK_ESCAPE){
        phase=Phase::Title;cursor=ChallengesRow;
    } else if(enter) {
        sound::play(sound::Cue::Confirm);
        startChallenge();
    } else if(k==SDLK_TAB||k==SDLK_I)challenge.hint=!challenge.hint;
    else if(k==SDLK_LEFT||k==SDLK_UP)showChallenges((id+3)%4);
    else if(k==SDLK_RIGHT||k==SDLK_DOWN)showChallenges((id+1)%4);
    else if(k>=SDLK_1&&k<=SDLK_4)showChallenges(int(k-SDLK_1));
    else if(k>=SDLK_KP_1&&k<=SDLK_KP_4)showChallenges(int(k-SDLK_KP_1));
}
void Game::challengeTap(float x,float y){
    if(x>=39&&x<285&&y>=Top&&y<Top+4*CardStep){
        int row=int(y-Top)/CardStep;
        if(int(y-Top)%CardStep<76)showChallenges(row);
    }
    if(y<Bottom||y>=Bottom+34)return;
    if(x>=39&&x<285)key(SDLK_ESCAPE);
    else if(x>=336&&x<586)key(SDLK_TAB);
    else if(x>=600&&x<912)key(SDLK_RETURN);
}
void Game::startChallenge(){
    if(!challenge.active)personal={options,players,seed,format,generated,assisted,swapped,hud,controller};
    challenge.active=true;challenge.heavy=challenge.shots=0;challenge.violation.clear();
    const auto& card=cards[challenge.id];
    options=setup(card);seed=card.seed;
    players={challenge.id,card.rival};format=Format::Duel;
    assisted=generated=true;controller=Controller::Classic;swapped=false;
    pauseChoice=0;start();
}
void Game::leaveChallenge(bool returnToCards){
    options=personal.options;players=personal.players;seed=personal.seed;format=personal.format;
    generated=personal.generated;assisted=personal.assisted;controller=personal.controller;
    swapped=personal.swapped;hud=personal.hud;
    challenge.active=false;dialog=Dialog::None;pauseChoice=0;cursor=ChallengesRow;
    view=Camera{};drag=false;noticeTime=0;resetField();
    if(returnToCards)showChallenges(challenge.id);
    else phase=Phase::Title;
}

void Game::recordChallenge(){
    // Only a valid, committed human command reaches this point.
    const auto existing=challengeIssue();
    if(!existing.empty())challenge.violation=existing;
    if(!movedOnly())++challenge.shots;
    if(!movedOnly()&&aim.shot==Shot::High)++challenge.heavy;
    auto& reason=challenge.violation;
    if(!reason.empty())return;
    if(challenge.id==0){
        if(aim.shot!=Shot::Low)reason="HAI USATO IL PESANTE.";
        else if(aim.angle!=9||aim.power!=92)reason="MIRA DIVERSA DA 9/92.";
    } else if(challenge.id==1){
        if(aim.angle!=18)reason="ANGOLO DIVERSO DA 18.";
        else if(challenge.shots<=3&&aim.power!=83)reason="FORZA CAMBIATA NEI PRIMI 3 TIRI.";
    } else if(aim.move)reason="HAI LASCIATO LA PIAZZOLA.";
    else if(challenge.id==2){
        if(aim.angle!=15||aim.power!=75)reason="MIRA DIVERSA DA 15/75.";
    } else if(aim.angle!=9||aim.power!=92)reason="MIRA DIVERSA DA 9/92.";
    else if(challenge.heavy>1)reason="HAI LANCIATO DUE PESANTI.";
}
std::string Game::challengeIssue() const {
    if(!challenge.active)return {};
    if(!challenge.violation.empty())return challenge.violation;
    const auto& displayed=landed()?next:state;
    const int hp=displayed.units[0].hp;
    const bool finished=displayed.winner>=0;
    if(challenge.id==1&&(state.turn>7||(state.turn==7&&landed()&&displayed.winner!=0)))
        return "NESSUNA VITTORIA ENTRO IL TURNO 7.";
    if(challenge.id==0&&hp<3)return "INTEGRITÀ INFERIORE A 3 TACCHE.";
    if(challenge.id==2&&hp<2)return "INTEGRITÀ INFERIORE A 2 TACCHE.";
    if(finished&&displayed.winner!=0)return "SERVE UNA VITTORIA.";
    if(finished&&challenge.id==3&&challenge.heavy==0)return "NESSUN PESANTE LANCIATO.";
    return {};
}
bool Game::challengePassed() const {
    return challenge.active&&phase==Phase::Over&&next.winner==0&&challengeIssue().empty();
}

void Game::drawChallenges(Frame& f) const {
    const auto& c=cards[challenge.id];
    art.land(f,view,challenge.field.ground,challenge.field.ground,coast);
    f.panel(22,24,280,488);
    f.centered(162,44,"SFIDE",Gold,3);
    f.centered(162,71,"FRECCE O 1-4",Silver);
    for(int i=0;i<4;++i){
        const int y=Top+i*CardStep;
        const bool active=i==challenge.id;
        f.rect(39,y,246,76,active?Gold:Steel);
        f.rect(41,y+2,242,72,active?Umber:Navy);
        portrait(f,51,y+14,i,0);
        f.text(112,y+16,playerName(i),active?Ivory:Silver);
        f.text(112,y+43,to_string(i+1)+" / "+guns[int(cards[i].playerPiece)],active?Gold:Teal);
    }
    button(f,39,Bottom,246,"ESC  MENU",false);
    f.panel(312,24,626,488);
    cardPortrait(f,401,48,challenge.id,0);
    f.text(487,49,c.title,Cream,3);
    f.text(487,85,playerName(challenge.id),Teal);
    f.text(487,121,c.quote1,Ivory);
    f.text(487,145,c.quote2,Ivory);
    f.rect(336,192,576,65,Navy);
    f.centered(624,204,c.objective,Gold);
    f.centered(624,229,c.rule,Ivory);
    f.centered(624,272,string(guns[int(c.playerPiece)])+"   /   CPU "+playerName(c.rival)+"   /   "+guns[int(c.cpuPiece)],Silver);
    f.centered(624,296,"SEME "+to_string(c.seed)+"  /  "+positions[int(c.deployment)],Teal);
    f.centered(624,319,c.wind==Wind::Gusts?"VENTO A RAFFICHE / FORTE":"VENTO CALMO",Silver);
    if(challenge.hint){
        f.rect(336,353,576,78,Steel);
        f.centered(624,370,c.hint1,Cream);
        f.centered(624,395,c.hint2,Ivory);
    }else art.preview(f,challenge.field,384,353,coast);
    button(f,336,Bottom,250,challenge.hint?"TAB  CAMPO":"TAB  INDIZIO",challenge.hint);
    button(f,600,Bottom,312,"INVIO  INIZIA",true);
}
void Game::drawChallengeStatus(Frame& f) const {
    if(phase==Phase::Action)return;
    auto reason=challengeIssue();
    if(!reason.empty()){
        f.panel(165,80,630,34);
        f.centered(480,90,"SFIDA FALLITA / "+reason,Orange);
    }else{
        f.panel(302,79,356,23);
        f.centered(480,87,string("SFIDA / ")+cards[challenge.id].title+"    ESC  OBIETTIVO",Cream,1);
    }
}
void Game::drawChallengePanel(Frame& f,bool pause) const {
    const auto& c=cards[challenge.id];
    f.panel(170,pause?82:63,620,pause?374:393);
    f.centered(480,pause?97:81,string(pause?"PAUSA / ":"SFIDA / ")+c.title,Cream,3);
    f.centered(480,pause?126:113,"SEME "+mapCode()+"   /   TURNO "+to_string(state.turn),Teal);
    if(pause){
        f.centered(480,155,c.objective,Gold);
        f.centered(480,177,c.rule,Ivory);
    }else{
        for(int i=0;i<2;++i)portrait(f,198+516*i,139,playerID(i),i,next.winner==i?2:0);
        f.centered(480,140,next.winner==2?"DUELLO PARI":string("VINCE ")+name(next.winner),Ivory,3);
        f.centered(480,172,"INTEGRITÀ   "+to_string(next.units[0].hp)+" - "+to_string(next.units[1].hp),Silver);
    }
    const auto reason=challengeIssue();
    f.rect(191,203,578,63,reason.empty()?Pine:Maroon);
    f.centered(480,215,pause?(reason.empty()?"OBIETTIVO IN CORSO":"OBIETTIVO FALLITO"):
               challengePassed()?"OBIETTIVO RAGGIUNTO":"OBIETTIVO FALLITO",reason.empty()?Ice:Orange);
    string status="TIRI ESEGUITI  "+to_string(challenge.shots);
    if(challenge.id==3)status+="    PESANTI  "+to_string(challenge.heavy)+"/1";
    f.centered(480,239,reason.empty()?status:reason,Ivory);
    const char* actions[]={"RIPRENDI","RIPROVA","SFIDE","MENU"};
    for(int i=0;i<(pause?4:3);++i)
        button(f,310,ChallengeButtonsY+36*i,340,actions[i+int(!pause)],(pause?pauseChoice:cursor)==i);
    if(!pause)f.centered(480,415,"RIPROVA DAL PRIMO TURNO",Silver);
}
}

// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "sound.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace sea;
namespace {
void require(bool ok,const std::string& msg) {
    if(!ok) throw std::runtime_error(msg);
}
void check(bool ok) {
    if(!ok) throw std::runtime_error(SDL_GetError());
}
struct Screen {
    SDL_Window *window{};
    SDL_Renderer *renderer{};
    SDL_Texture *pixels{};
    std::vector<RGB> display=std::vector<RGB>(Width*Height);
    void open(bool hidden) {
        if(hidden) {
            SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
            SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
            SDL_SetHintWithPriority(SDL_HINT_RENDER_DRIVER,"software",SDL_HINT_OVERRIDE);
        }
        check(SDL_Init(SDL_INIT_VIDEO));
        sound::init();
        SDL_WindowFlags flags=SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
        if(hidden) flags|=SDL_WINDOW_HIDDEN;
        check(SDL_CreateWindowAndRenderer("Scorched Earth Advanced",Width,Height,flags,&window,&renderer));
        SDL_SetWindowMinimumSize(window,640,360);
        SDL_SetRenderVSync(renderer,1);
        check(SDL_SetRenderLogicalPresentation(renderer,Width,Height,SDL_LOGICAL_PRESENTATION_LETTERBOX));
        pixels=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,Width,Height);
        check(pixels!=nullptr);
        check(SDL_SetTextureScaleMode(pixels,SDL_SCALEMODE_NEAREST));
    }
    void present(const Frame& f,const Palette& p) {
        for(size_t i=0;i<f.data.size();++i) display[i]=p.rgba[f.data[i]];
        check(SDL_UpdateTexture(pixels,nullptr,display.data(),Width*sizeof(RGB)));
        check(SDL_RenderClear(renderer));check(SDL_RenderTexture(renderer,pixels,nullptr,nullptr));
        check(SDL_RenderPresent(renderer));
    }
    ~Screen() {
        sound::shutdown();
        if(pixels) SDL_DestroyTexture(pixels);
        if(renderer) SDL_DestroyRenderer(renderer);
        if(window) SDL_DestroyWindow(window);
        SDL_Quit();
    }
};

void exerciseSeries(const Art& art,const fs::path& output) {
    using Pair=std::array<int,2>;
    // Duplicate reports cannot accumulate points. The returning player on the
    // left is Berto, also when the two sides happen to use the same weapon.
    for(int a=0;a<=4;++a)for(int b=0;b<=4;++b)
    for(int c=0;c<=4;++c)for(int d=0;d<=4;++d) {
        SeriesScore score;
        duel::Match end;
        end.units[0].hp=a;end.units[1].hp=b;
        score.record(false,end);score.record(false,end);
        end.units[0].hp=c;end.units[1].hp=d;
        score.record(true,end);score.record(true,end);
        const int difference=a+d-b-c;
        require(score.outward==Pair{a,b}&&score.returning==Pair{d,c}&&
                score.total(0)==a+d&&score.total(1)==b+c&&
                score.winner()==(difference==0?2:int(difference<0)),"Attribuzione punti serie");
    }

    Game g(art);
    auto shot=[&](const std::string& path){
        if(output.empty())return;
        Frame f;g.draw(f);f.save(output/("serie-"+path+".png"),art.palette);
    };
    auto click=[&](int x,int y,int n=1){
        SDL_Event e{};
        e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=float(x);e.button.y=float(y);e.button.clicks=Uint8(n);g.event(e);
    };
    auto row=[&](int index,int x=700){click(x,SetupY+index*SetupStep+10);};
    auto play=[&](bool adjust){
        for(int i=1;i<=12;++i){
            require(g.mode()==Phase::Aim&&g.match().turn==i,"Turno serie");
            if(g.cpuTurn())g.step(1.1);
            else {
                if(i==9&&adjust){g.key(SDLK_UP);shot("alzo");}
                g.key(SDLK_SPACE);
            }
            if(i==1){
                g.key(SDLK_ESCAPE);g.step(8.);
                require(g.mode()==Phase::Action,"Pausa conserva il tiro");
                g.key(SDLK_ESCAPE);
            }
            g.step(6.);g.key(SDLK_R);
            require(g.mode()==Phase::Review,"Nessuna riprova in serie");
            g.key(SDLK_RETURN);
            if(g.mode()==Phase::Over)return;
        }
        throw std::runtime_error("Mancata chiusura manche");
    };
    auto field=[&](const std::string& code){
        g.key(SDLK_S);
        for(char d:code)g.key(SDLK_0+d-'0');
        g.key(SDLK_RETURN);
    };
    auto sameOpening=[&](const duel::Match& initial){
        const auto& m=g.match();
        require(m.turn==1&&m.active==0&&m.options.pieces==initial.options.pieces&&
                m.wind==initial.wind&&m.ground==initial.ground&&m.options.wind==initial.options.wind&&
                m.options.strength==initial.options.strength&&m.options.deployment==initial.options.deployment&&
                m.options.movement==initial.options.movement,"Stesso campo, schieramento e vento");
        for(int side=0;side<2;++side){
            const auto& a=initial.units[side];const auto& b=m.units[side];
            require(a.x==b.x&&a.y==b.y&&a.pitch==b.pitch&&a.shell==b.shell&&a.piece==b.piece&&
                    a.cover==b.cover&&a.hp==b.hp&&a.highReady==b.highReady&&a.moved==b.moved&&
                    a.aim.angle==b.aim.angle&&a.aim.power==b.aim.power&&a.aim.shot==b.aim.shot,
                    "Ripristino dei mezzi nella serie");
        }
    };
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);field("000358");
    row(Mode,412);row(Opponent);
    require(g.series()&&!g.practice(),"Selezione serie con computer");
    shot("prepara");
    g.key(SDLK_C);g.key(SDLK_TAB);shot("catalogo");g.key(SDLK_ESCAPE);
    row(Begin);shot("andata");
    const auto base=g.match();
    play(true);
    require(g.scores().outward==Pair{1,0}&&!g.secondLeg(),"Andata 000358");
    shot("intervallo");
    g.key(SDLK_RETURN,true);click(480,SeriesButtonsY+13,2);
    require(g.mode()==Phase::Over&&!g.secondLeg(),"Conferma ripetuta o doppio clic");
    g.key(SDLK_ESCAPE);shot("conferma");g.key(SDLK_RETURN);
    require(g.mode()==Phase::Over&&!g.secondLeg(),"Annulla abbandono fra le manche");
    click(480,SeriesButtonsY+11);
    require(g.secondLeg()&&g.cpuTurn()&&g.mapCode()=="000358","Berto CPU apre il ritorno");
    sameOpening(base);shot("ritorno");g.key(SDLK_ESCAPE);shot("pausa");g.key(SDLK_ESCAPE);
    play(false);shot("risultato");
    require(g.secondLeg()&&g.scores().outward==Pair{1,0},"Punti dell'andata conservati");
    require(g.scores().returning==Pair{0,4}&&g.scores().winner()==1,
            "Berto rimonta dal lato del Napoleon");
    g.key(SDLK_RETURN);
    require(!g.cpuTurn()&&!g.secondLeg()&&g.scores().outward==Pair{}&&
            g.scores().returning==Pair{},"Nuova serie riparte da zero");
    sameOpening(base);

    // Also cover a local series with a full four-point comeback.
    g.key(SDLK_ESCAPE);click(480,PauseButtonsY+79);click(480,ConfirmButtonsY+44);
    require(g.mode()==Phase::Title,"Abbandono confermato");
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);row(Opponent,412);row(Begin);play(false);
    require(g.scores().outward==Pair{0,4},"Massimo scarto all'andata");
    shot("quattro");g.key(SDLK_RETURN);play(false);
    require(g.scores().returning==Pair{4,0}&&g.scores().winner()==2,"Rimonta e pari");
    shot("pari");g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    require(g.mode()==Phase::Setup&&g.settings().pieces==base.options.pieces,"Pezzi sulle piazzole");
    field("792021");row(Deploy);row(Weather,412);row(Intensity);row(Begin);
    const auto gusts=g.match();
    require(gusts.options.wind==duel::Wind::Gusts,"Raffiche attive");
    g.key(SDLK_M);g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
    for(int i=2;i<=12&&g.mode()!=Phase::Over;++i){
        g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
    }
    require(g.mode()==Phase::Over,"Fine andata a raffiche");
    g.key(SDLK_RETURN);sameOpening(gusts);
    require(g.secondLeg()&&g.mapCode()=="792021","Ritorno a raffiche");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    require(g.mode()==Phase::Title&&!g.secondLeg()&&g.scores().outward==Pair{},"Rinuncia al ritorno");
    g.key(SDLK_RETURN);
    require(!g.series()&&!g.cpuTurn()&&g.mapCode().empty(),"Duello rapido dopo la serie");
    std::cout<<"OK 625 combinazioni, serie locale, computer, abbandono, raffiche e ripristini.\n";
}

void exerciseHandoff(const Art& art) {
    for(bool series:{false,true})for(int kind=0;kind<6;++kind) {
        Game g(art);
        if(series) {
            g.key(SDLK_DOWN);g.key(SDLK_RETURN);
            for(int i=0;i<Mode;++i)g.key(SDLK_DOWN);
            g.key(SDLK_LEFT);g.key(SDLK_DOWN);g.key(SDLK_DOWN);
        }
        g.key(SDLK_RETURN);g.key(SDLK_SPACE);g.step(6);
        require(g.series()==series&&g.mode()==Phase::Review,"Riepilogo locale");
        auto key=[&](SDL_Keycode code,Uint64 ms){
            SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;
            e.key.timestamp=ms*1000000;e.key.key=code;g.event(e);
        };
        auto click=[&](int x,int count,Uint64 ms){
            SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;
            e.button.timestamp=ms*1000000;e.button.button=SDL_BUTTON_LEFT;
            e.button.x=float(x);e.button.y=510;e.button.clicks=Uint8(count);g.event(e);
        };
        const auto button=kind==1?SDLK_SPACE:kind==2?SDLK_KP_ENTER:SDLK_RETURN;
        if(kind<3){key(button,1000);key(button,1033);}
        else {
            const int x=kind==4?710:848;
            click(x,1,1000);click(x,kind==5?1:2,kind==3?1350:1025);
        }
        require(g.mode()==Phase::Aim&&g.match().turn==2&&!g.controls().move,"Doppia conferma");
        if(kind==0)key(SDLK_SPACE,1040);
        if(kind==1){key(SDLK_UP,1040);key(SDLK_SPACE,1045);}
        if(kind==2)key(button,1283);
        if(kind==3)click(848,1,1650);
        if(kind==4){click(848,1,1040);}
        if(kind==5)key(SDLK_RETURN,1040);
        require(g.mode()==Phase::Action,"Primo comando intenzionale");
    }
}

void exerciseStarts(const Art& art) {
    // Drive the same timestamped SDL events as an actual double press.
    auto enterAim=[](Game& g) {
        auto key=[&](SDL_Keycode code,Uint64 ms) {
            SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;
            e.key.timestamp=ms*1000000;e.key.key=code;g.event(e);
        };
        key(SDLK_RETURN,1000);key(SDLK_RETURN,1033);
        require(g.mode()==Phase::Aim&&g.match().turn==1,"Avvio senza sparo involontario");
        key(SDLK_SPACE,1040);
        require(g.mode()==Phase::Action,"Spazio subito dopo l'avvio");
    };
    for(int origin=0;origin<4;++origin) {
        Game g(art);
        if(origin==1||origin==2) {
            g.key(SDLK_RETURN);g.key(origin==1?SDLK_ESCAPE:SDLK_F1);
        } else if(origin==3) {
            g.key(SDLK_DOWN);g.key(SDLK_RETURN);
            for(int i=0;i<Begin;++i)g.key(SDLK_DOWN);
        }
        enterAim(g);
    }

    auto finish=[](Game& g) {
        for(int i=0;i<12&&g.mode()!=Phase::Over;++i) {
            g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
        }
        require(g.mode()==Phase::Over,"Risultato locale");
    };
    for(bool repeat:{false,true}) {
        Game g(art);g.key(SDLK_RETURN);finish(g);
        if(repeat)g.key(SDLK_DOWN);
        enterAim(g);
        require(g.match().units[0].piece==(repeat?duel::Piece::Napoleon:duel::Piece::Paladin),
                "Rivincita o ripetizione");
    }
    Game series(art);series.key(SDLK_DOWN);series.key(SDLK_RETURN);
    for(int i=0;i<Mode;++i)series.key(SDLK_DOWN);
    series.key(SDLK_LEFT);series.key(SDLK_DOWN);series.key(SDLK_DOWN);series.key(SDLK_RETURN);
    finish(series);enterAim(series);
    require(series.secondLeg(),"Avvio del ritorno");
    finish(series);enterAim(series);
    require(series.series()&&!series.secondLeg(),"Avvio nuova serie");
}

void exerciseExamples(const Art& art,const fs::path& output) {
    auto capture=[&](const Game& g,const std::string& path){
        if(output.empty())return;
        Frame f;g.draw(f);f.save(output/(path+".png"),art.palette);
    };
    auto prepare=[](Game& g,const std::string& code,int option){
        g.key(SDLK_DOWN);g.key(SDLK_RETURN);g.key(SDLK_S);
        for(char d:code)g.key(SDLK_0+d-'0');
        g.key(SDLK_RETURN);
        for(int i=Terrain;i<option;++i)g.key(SDLK_DOWN);
        g.key(SDLK_RIGHT);
        for(int i=option;i<Begin;++i)g.key(SDLK_DOWN);
        g.key(SDLK_RETURN);
    };
    Game g(art);
    prepare(g,"111111",Mode);
    for(int i=0;i<2;++i)g.key(SDLK_DOWN,false,true);
    for(int i=0;i<4;++i)g.key(SDLK_RIGHT,false,true);
    for(int i=0;i<3;++i)g.key(SDLK_RIGHT);
    g.key(SDLK_SPACE);g.step(6.);g.key(SDLK_RETURN);
    require(g.practice()&&g.match().units[1].pitch==43&&g.trajectory().target==0,"Uscita 9/92");
    g.preset(0);capture(g,"seme-uscita");
    g.key(SDLK_SPACE);g.step(6.);g.key(SDLK_R);
    require(g.mode()==Phase::Aim&&g.trajectory().target==0,"Riprova in panoramica");
    g.key(SDLK_SPACE);g.step(6.);g.key(SDLK_RETURN);
    g.key(SDLK_UP,false,true);g.key(SDLK_RIGHT);
    require(g.match().units[0].hp==3&&g.match().units[1].hp==4&&
            g.trajectory().target==1&&g.trajectory().damage==2,"Risposta 10/99");
    capture(g,"seme-contatto");

    for(bool adjust:{false,true}) {
        Game match(art);prepare(match,"000358",Opponent);
        for(int i=1;i<=(adjust?9:10);++i) {
            if(i==9&&adjust) {
                capture(match,"sfida-000358-prima");
                match.key(SDLK_UP);capture(match,"sfida-000358-correzione");
            }
            if(match.cpuTurn())match.step(1.1);
            else match.key(SDLK_SPACE);
            match.step(6.);match.key(SDLK_RETURN);
        }
        require(match.mode()==Phase::Over&&match.trajectory().target==int(adjust),"Sfida 000358");
        capture(match,adjust?"sfida-000358-vittoria":"sfida-000358-sconfitta");
    }
}

void exercisePlayers(const Art& art,const fs::path& output) {
    Game g(art);
    auto shot=[&](const std::string& path){
        if(output.empty())return;
        Frame f;g.draw(f);
        require(std::find(f.data.begin(),f.data.end(),0)==f.data.end(),"Sfondo selezione incompleto");
        f.save(output/("volti-"+path+".png"),art.palette);
    };
    Uint64 clock=0;
    auto click=[&](int x,int y,int clicks=1){
        SDL_Event e{};
        e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        clock+=clicks>1?33000000ULL:600000000ULL;e.common.timestamp=clock;
        e.button.x=float(x);e.button.y=float(y);e.button.clicks=Uint8(clicks);g.event(e);
    };
    auto row=[&](int index,int x=700){click(x,SetupY+index*SetupStep+10);};
    auto pair=[&](int a,int b){
        require(g.playerID(0)==a&&g.playerID(1)==b&&a!=b,"Coppia attesa "+std::to_string(a)+"/"+std::to_string(b)+", trovata "+std::to_string(g.playerID(0))+"/"+std::to_string(g.playerID(1)));
    };
    auto play=[&](bool adjust){
        for(int i=1;i<=12;++i){
            require(g.mode()==Phase::Aim&&g.match().turn==i,"Turno con personaggi");
            if(g.cpuTurn())g.step(1.1);
            else {
                if(i==9&&adjust)g.key(SDLK_UP);
                g.key(SDLK_SPACE);
            }
            g.step(6.);
            require(g.mode()==Phase::Review,"Riepilogo con personaggi");
            if(adjust&&!g.series()){
                if(i==1)shot("impatto");
                if(g.trajectory().kind==duel::Hit::Unit&&g.trajectory().damage)
                    shot(g.trajectory().target?"tito-colpito":"nora-colpita");
            }
            g.key(SDLK_RETURN);
            if(g.mode()==Phase::Over)return;
        }
        throw std::runtime_error("Mancata fine della partita");
    };
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);pair(0,1);
    g.key(SDLK_S);for(char c:std::string("000358"))g.key(SDLK_0+c-'0');g.key(SDLK_RETURN);
    const auto initial=g.match();
    g.key(SDLK_P);shot("scelta");
    g.key(SDLK_RIGHT);g.key(SDLK_TAB);g.key(SDLK_4);g.key(SDLK_ESCAPE);
    pair(0,1);
    click(813,100);click(122,193);click(790,480);pair(1,0);
    click(790,480,2);require(g.mode()==Phase::Setup,"Niente doppio comando sulla scelta");
    for(int left=0;left<4;++left)for(int right=0;right<4;++right)if(left!=right){
        click(104,128);g.key(SDLK_1+left);g.key(SDLK_TAB);g.key(SDLK_1+right);
        g.key(SDLK_RETURN);pair(left,right);
        require(g.mode()==Phase::Setup&&g.mapCode()=="000358"&&g.match().ground==initial.ground&&
                g.settings().pieces==initial.options.pieces,"La scelta conserva mappa e pezzi");
    }
    // Berto can take the first, local slot. Ada can be the second, CPU slot.
    g.key(SDLK_P);g.key(SDLK_KP_2);g.key(SDLK_TAB);g.key(SDLK_KP_1);g.key(SDLK_RETURN);
    pair(1,0);row(Opponent);row(Begin);
    require(!g.cpuTurn(),"Berto locale apre il duello");
    g.key(SDLK_SPACE);g.step(6.);g.key(SDLK_RETURN);
    require(g.cpuTurn()&&g.playerID(g.match().active)==0,"Ada al computer");shot("ada-cpu");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);row(Opponent,260);
    row(Deploy);row(Weather);row(Intensity);row(Move);row(Assist);row(Mode);
    const auto custom=g.settings();
    g.key(SDLK_P);g.key(SDLK_LEFT);g.key(SDLK_TAB);g.key(SDLK_3);g.key(SDLK_RETURN);
    require(g.practice()&&g.settings().deployment==custom.deployment&&g.settings().wind==custom.wind&&
            g.settings().strength==custom.strength&&g.settings().movement==custom.movement&&
            g.mapCode()=="000358","Conserva le opzioni personalizzate");
    row(Deploy,260);row(Intensity,260);row(Weather,260);row(Move);row(Assist);row(Mode,260);
    click(104,128);click(550,210);click(550,92);click(805,200);
    shot("coppia");click(800,479);pair(2,3);
    click(800,151);click(96,182);click(112,475);pair(2,3);
    row(Opponent);shot("prepara");
    g.key(SDLK_C);g.key(SDLK_TAB);shot("catalogo");g.key(SDLK_ESCAPE);
    row(Begin);pair(2,3);shot("duello");
    play(true);shot("vittoria");
    g.key(SDLK_RETURN);pair(3,2);shot("rivincita");
    require(g.cpuTurn()&&g.mapCode()=="000358","La CPU segue Tito nella rivincita");
    g.key(SDLK_H);g.key(SDLK_ESCAPE);shot("pausa");g.key(SDLK_ESCAPE);g.key(SDLK_H);
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);pair(2,3);
    row(Mode,412);row(Begin);play(true);shot("intervallo");
    require(g.scores().outward==std::array<int,2>{1,0},"Nora vince l'andata");
    g.key(SDLK_RETURN);pair(3,2);shot("ritorno");
    require(g.cpuTurn()&&g.mapCode()=="000358"&&g.match().ground==initial.ground,
            "Tito CPU apre il ritorno sul terreno iniziale");
    g.key(SDLK_ESCAPE);shot("pausa-serie");g.key(SDLK_ESCAPE);
    play(false);shot("risultato");
    require(g.scores().returning==std::array<int,2>{0,4}&&g.scores().winner()==1,
            "Tito vince 4-1 con le regole originali");
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);row(Opponent,260);
    g.key(SDLK_P);g.key(SDLK_4);g.key(SDLK_RETURN);pair(3,2);
    row(Begin);play(false);g.key(SDLK_RETURN);
    pair(2,3);require(!g.cpuTurn(),"Nora apre localmente il ritorno");
    play(false);shot("pari");
    require(g.scores().winner()==2,"Serie locale pari");
    g.key(SDLK_ESCAPE);g.key(SDLK_RETURN);pair(0,1);
    require(!g.cpuTurn()&&!g.series()&&g.mode()==Phase::Aim&&g.mapCode().empty(),"Duello rapido predefinito");
    std::cout<<"OK 12 coppie, annullamento, scambio, rivincita, CPU e serie locale.\n";
}

void exerciseCpuTime(const Art& art,const fs::path& output) {
    for(bool corrector:{false,true})for(bool mouse:{false,true}){
        Game g(art);
        auto k=[&](SDL_Keycode key){g.key(key);};
        auto hold=[&](SDL_Keycode key){g.key(key,true);};
        auto image=[&](std::string name){
            Frame f;g.draw(f);
            if(!output.empty()&&corrector&&mouse&&!name.empty())
                f.save(output/("tempo-"+name+".png"),art.palette);
            return f.data;
        };
        auto press=[&](int ms,bool again=false){
            SDL_Event e{};
            if(mouse){
                e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
                e.button.x=892;e.button.y=495;e.button.clicks=again?2:1;
            }else{
                e.type=SDL_EVENT_KEY_DOWN;e.key.key=SDLK_RETURN;
            }
            e.common.timestamp=Uint64(ms)*1000000;g.event(e);
        };
        auto click=[&](int x,int y,int ms,int count=1){
            SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
            e.button.timestamp=Uint64(ms)*1000000;e.button.x=float(x);e.button.y=float(y);
            e.button.clicks=Uint8(count);g.event(e);
        };
        k(SDLK_DOWN);k(SDLK_RETURN);k(SDLK_R);
        k(SDLK_F3);require(g.cpuTime()==CpuTime::One&&!g.hasComputer(),"Nessun tempo in locale");
        click(696,SetupY+Opponent*SetupStep+10,100);
        if(corrector)k(SDLK_RIGHT);
        const auto initial=g.settings().strata;
        click(890,510,200);click(890,510,240,2);
        require(g.cpuTime()==CpuTime::Three&&initial==g.settings().strata,"Un doppio clic cambia un solo tempo");
        click(890,450,500);
        require(g.cpuTime()==CpuTime::Three&&initial!=g.settings().strata,"Strati resta indipendente");
        k(SDLK_G);hold(SDLK_F3);
        require(g.cpuTime()==CpuTime::Three&&initial==g.settings().strata,"Ripetizione F3 ignorata");
        k(SDLK_F3);image("prepara");
        require(g.cpuTime()==CpuTime::Manual,"Attesa di conferma");
        click(696,SetupY+Begin*SetupStep+10,800);k(SDLK_SPACE);g.step(7.);
        require(g.mode()==Phase::Review,"Prima risposta");
        press(1000);press(1040,true);hold(SDLK_RETURN);g.step(12.);
        require(g.cpuTurn()&&g.mode()==Phase::Aim&&g.match().turn==2,"Doppia conferma fermata");
        const auto choice=g.controls();
        const auto decision=g.intention();
        const auto prediction=g.trajectory();
        k(SDLK_H);const auto clean=image("");
        k(SDLK_0);k(SDLK_UP);k(SDLK_SPACE);k(SDLK_M);k(SDLK_TAB);
        require(g.mode()==Phase::Aim&&g.camera().z==.5,"Solo camera durante l'attesa");
        k(SDLK_1);require(clean==image(""),"H ripristina la scena senza pulsanti");k(SDLK_H);
        k(SDLK_F1);g.step(10.);k(SDLK_RETURN);
        k(SDLK_ESCAPE);g.step(10.);k(SDLK_ESCAPE);
        require(g.mode()==Phase::Aim&&g.cpuTime()==CpuTime::Manual,"Pausa e guida senza tiro");
        click(65,495,1500);g.step(.97);
        k(SDLK_F3);g.step(2.98);k(SDLK_ESCAPE);g.step(9.);k(SDLK_ESCAPE);
        require(g.mode()==Phase::Aim&&g.cpuTime()==CpuTime::Three,"Scelta nuova, tempo intero");
        image("tre");
        k(SDLK_F3);g.step(30.);
        const auto& current=g.controls();
        const auto& shot=g.trajectory();
        require(g.mode()==Phase::Aim&&g.cpuTime()==CpuTime::Manual&&g.intention()==decision&&
                current.angle==choice.angle&&current.power==choice.power&&current.shot==choice.shot&&
                current.move==choice.move&&current.gap==choice.gap&&g.confirmedShots()==0&&
                shot.kind==prediction.kind&&shot.damage==prediction.damage&&shot.seconds==prediction.seconds&&
                shot.contact.x==prediction.contact.x&&shot.contact.y==prediction.contact.y,
                "Nessuna nuova scelta durante l'attesa");
        image("manuale");
        if(!mouse)k(SDLK_H);
        press(1800);require(g.mode()==Phase::Action,"Partenza manuale");
        g.step(7.);press(1840,true);
        require(g.mode()==Phase::Review,"Conferma non ripetuta sul riepilogo");
        if(!mouse)k(SDLK_H);
        press(2700);require(g.mode()==Phase::Aim&&g.match().turn==3,"Turno umano dopo la CPU");
        k(SDLK_F1);click(300,CpuGuideY,2900);k(SDLK_ESCAPE);
        require(g.cpuTime()==CpuTime::One,"Selettore in guida");
        k(SDLK_F3);k(SDLK_SPACE);g.step(7.);k(SDLK_RETURN);
        for(int i=0;i<149;++i)g.step(.02);
        k(SDLK_F1);g.step(5.);k(SDLK_F1);
        require(g.mode()==Phase::Aim&&g.cpuTurn(),"Ancora in mira a 2980 ms");
        g.step(.02);require(g.mode()==Phase::Action,"Partenza a 3000 ms");
    }
    std::cout<<"OK tempo CPU, tastiera, mouse, guida, pausa, conferma e attesa.\n";
}

void exerciseChallenges(const Art& art,const fs::path& output,bool cape,CpuTime time=CpuTime::One){
    struct Run {int id;const char* path;const char* commands;int turns,human,cpu;bool pass;};
    constexpr Run runs[]={
        {0,"ada1","M",9,3,0,true},{0,"ada2",".M",6,0,4,false},{0,"ada3","",4,0,4,false},
        {1,"berto1","...R",7,1,0,true},{1,"berto2","",8,0,2,false},{1,"berto3","...r",9,1,0,false},
        {2,"nora1","TT",9,2,0,true},{2,"nora2","",4,0,3,false},{2,"nora3","T",6,0,4,false},
        {3,"tito1","..T",7,1,0,true},{3,"tito2","",6,0,2,false},{3,"tito3","T",6,0,1,false}
    };
    Game g(art);
    auto image=[&](std::string name=""){
        Frame f;g.draw(f);
        if(!name.empty()&&!output.empty())f.save(output/((cape?"costa-sfide-":"sfide-")+name+".png"),art.palette);
        return f.data;
    };
    auto k=[&](SDL_Keycode key){g.key(key);};
    auto cpu=[&]{
        require(g.cpuTime()==time,"Tempo CPU conservato nella sfida");
        if(time==CpuTime::Manual){
            g.step(8.);
            require(g.mode()==Phase::Aim,"Attesa nella sfida");
            k(SDLK_KP_ENTER);
        }else g.step(time==CpuTime::Three?3.:1.1);
        require(g.mode()==Phase::Action,"Tiro della sfida");
    };
    Uint64 timestamp=0;
    auto click=[&](int x,int y,int clicks=1){
        SDL_Event ev{};ev.type=SDL_EVENT_MOUSE_BUTTON_DOWN;ev.button.button=SDL_BUTTON_LEFT;
        timestamp+=clicks>1?33000000ULL:600000000ULL;ev.common.timestamp=timestamp;
        ev.button.x=float(x);ev.button.y=float(y);ev.button.clicks=Uint8(clicks);g.event(ev);
    };
    auto option=[&](int row,int x=700){click(x,SetupY+SetupStep*row+8);};
    // Preserve a non-default pair, setup, dormant wind strength and custom map.
    k(SDLK_DOWN);k(SDLK_RETURN);if(cape)k(SDLK_R);k(SDLK_P);k(SDLK_3);k(SDLK_TAB);k(SDLK_1);k(SDLK_RETURN);
    k(SDLK_S);for(char c:std::string("111111"))k(SDLK_0+c-'0');k(SDLK_RETURN);
    option(Weather);option(Intensity);option(Weather,260);option(Mode,260);option(Opponent);
    option(Ada);option(Berto);option(Berto);option(Move);option(Assist);option(Deploy);
    for(int i=0;i<int(time);++i)k(SDLK_F3);
    while(g.selection()!=Ada)k(SDLK_UP);
    const auto personal=image("prima");k(SDLK_ESCAPE);
    click(461,TitleY+ChallengesRow*36+12);click(461,TitleY+ChallengesRow*36+12,2);
    require(g.mode()==Phase::Challenges&&g.atCape()==cape,"Schede e paesaggio dal menu");
    int turns=0;
    for(const auto& r:runs){
        k(SDLK_1+r.id);
        const std::string prefix=r.path;
        std::vector<Index> card;
        if(r.pass){
            card=image(prefix+"-scheda");k(SDLK_TAB);image(prefix+"-indizio");k(SDLK_TAB);
        }
        click(780,460);click(780,460,2);
        require(g.mode()==Phase::Aim&&g.atCape()==cape&&g.playerID(0)==r.id&&g.playerID(1)==(r.id^1),"Avvio sfida");
        auto initial=image(r.pass?prefix+"-inizio":"");
        if(r.pass){
            Frame reference;
            art.preview(reference,g.match(),240,41,cape);
            for(int y=0;y<78;++y)
                require(std::equal(reference.data.begin()+(41+y)*Width+240,
                                   reference.data.begin()+(41+y)*Width+720,
                                   card.begin()+(353+y)*Width+384),"Stesso campo nella scheda e in preparazione");
        }
        k(SDLK_M);k(SDLK_M);k(SDLK_UP);k(SDLK_DOWN);k(SDLK_TAB);k(SDLK_TAB);
        require(g.challengeIssue().empty()&&!g.challengeHeavyShots(),"Regolazioni annullate");
        // Clear any transient feedback from a blocked move or a single ammo type.
        g.step(3.);
        const std::string script=r.commands;
        for(int i=1;i<=r.turns;++i){
            require(g.mode()==Phase::Aim&&g.match().turn==i&&g.cpuTurn()==(i%2==0),"Ordine sfida");
            if(i%2&&size_t(i/2)<script.size()){
                char c=script[i/2];
                if(c=='M')k(SDLK_M);
                if(c=='T')k(SDLK_TAB);
                if(c=='r'||c=='R')g.key(SDLK_RIGHT,false,c=='R');
            }
            auto check=g.match();
            duel::play(check,g.controls());
            if(i%2)k(SDLK_SPACE);else cpu();
            g.step(6.);++turns;
            require(g.mode()==Phase::Review,"Risposta sfida");
            if(i==r.turns)require(check.units[0].hp==r.human&&check.units[1].hp==r.cpu,"Integrità sfida");
            k(SDLK_RETURN);
        }
        require(g.mode()==Phase::Over&&g.atCape()==cape&&g.challengePassed()==r.pass,"Valutazione sfida");
        if(r.id==3)require(g.challengeHeavyShots()==int(!script.empty()),"Pesanti della sola persona");
        image(prefix+"-risultato");
        click(474,ChallengeButtonsY+8);click(474,ChallengeButtonsY+8,2);
        require(g.mode()==Phase::Aim&&g.match().turn==1&&g.challengeIssue().empty()&&
                !g.challengeHeavyShots()&&image()==initial,"Riprova sfida identica");
        k(SDLK_ESCAPE);click(479,ChallengeButtonsY+80);
        require(g.mode()==Phase::Challenges,"Torna alla scheda");
    }
    k(SDLK_4);k(SDLK_RETURN);
    for(int t=1;t<=5;++t){
        if(t==1||t==5)k(SDLK_TAB);
        if(t%2)k(SDLK_SPACE);else cpu();
        g.step(6.);
        if(t<5)k(SDLK_RETURN);
    }
    require(g.challengeHeavyShots()==2&&!g.challengeIssue().empty(),"Due Pesanti effettivi");
    image("due-pesanti");
    k(SDLK_ESCAPE);k(SDLK_DOWN);k(SDLK_DOWN);k(SDLK_RETURN);
    require(g.mode()==Phase::Challenges,"Dalla pausa alle schede dopo due Pesanti");
    for(int id=0;id<4;++id){
        k(SDLK_1+id);k(SDLK_RETURN);
        if(id==0)k(SDLK_TAB);
        if(id==1)k(SDLK_RIGHT);
        if(id>=2)k(SDLK_M);
        require(g.challengeIssue().empty(),"Una scelta non confermata non conta");
        k(SDLK_SPACE);g.step(6.);
        require(!g.challengeIssue().empty(),"Violazione registrata");
        if(id==1)image("vincolo");
        k(SDLK_ESCAPE);if(id==1)image("pausa");
        k(SDLK_DOWN);k(SDLK_RETURN);
        require(g.challengeIssue().empty()&&g.mode()==Phase::Aim&&g.match().turn==1,"Riprova dalla pausa");
        k(SDLK_H);image("pulita");k(SDLK_0);k(SDLK_1);k(SDLK_ESCAPE);
        click(480,ChallengeButtonsY+(id==3?108:72)+8);
    }
    require(g.mode()==Phase::Title,"Uscita dalla pausa verso menu");
    click(480,TitleY+45);
    require(g.mode()==Phase::Setup&&g.atCape()==cape&&g.settings().strength==3&&g.settings().wind==duel::Wind::Calm&&
            g.series()&&g.mapCode()=="111111"&&image("dopo")==personal,"Ripristino delle impostazioni personali");
    std::cout<<(cape?"Capo Rame. ":"Dolomiti. ")<<"OK 12 sfide, "<<turns<<" turni, 4 successi, 8 fallimenti, preferenze conservate.\n";
}

void exerciseLandscapes(const Art& art,const fs::path& output) {
    auto capture=[&](const Game& g,const std::string& path){
        Frame frame;g.draw(frame);
        require(std::find(frame.data.begin(),frame.data.end(),0)==frame.data.end(),"Fondale incompleto");
        if(!output.empty())frame.save(output/("costa-"+path+".png"),art.palette);
    };
    auto click=[](Game& g,int x,int y){
        SDL_Event e{};
        e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=float(x);e.button.y=float(y);e.button.clicks=1;
        g.event(e);
    };
    auto row=[&](Game& g,int index,int x=700){click(g,x,SetupY+index*SetupStep+10);};
    auto enterSetup=[](Game& g){
        g.key(SDLK_DOWN);g.key(SDLK_RETURN);
        require(g.mode()==Phase::Setup&&!g.atCape(),"Dolomiti predefinite");
    };
    Game coast(art);enterSetup(coast);
    const auto ground=coast.match().ground;
    coast.key(SDLK_R);capture(coast,"prepara");
    require(coast.atCape()&&coast.match().ground==ground,"R sceglie solo lo sfondo");
    click(coast,100,21);
    require(!coast.atCape(),"Scheda Dolomiti");
    click(coast,798,40);
    require(coast.atCape(),"Scheda Capo Rame");
    coast.key(SDLK_D);
    require(!coast.atCape(),"D sceglie Dolomiti");
    coast.key(SDLK_R);
    coast.key(SDLK_F1);coast.key(SDLK_D);coast.key(SDLK_F1);
    require(coast.atCape(),"La guida non cambia il paesaggio");
    row(coast,Begin);
    capture(coast,"duello");
    coast.key(SDLK_0);capture(coast,"panorama");
    coast.key(SDLK_HOME);coast.key(SDLK_H);capture(coast,"pulita");
    coast.key(SDLK_H);coast.key(SDLK_SPACE);coast.step(coast.trajectory().seconds+.145);
    capture(coast,"impatto");
    coast.step(6);coast.key(SDLK_RETURN);
    capture(coast,"risposta");
    coast.key(SDLK_ESCAPE);capture(coast,"pausa");coast.key(SDLK_ESCAPE);
    coast.key(SDLK_H);
    for(int i=0;i<30;++i)coast.key(SDLK_PLUS);
    require(coast.camera().z==Camera::Max,"Zoom sulla costa");
    std::array<bool,SDL_SCANCODE_COUNT> held{};
    held[SDL_SCANCODE_W]=held[SDL_SCANCODE_A]=true;
    coast.step(12.,held.data());
    require(coast.camera().left()==0&&coast.camera().top()==0,"Limite alto a sinistra");
    held.fill(false);held[SDL_SCANCODE_S]=held[SDL_SCANCODE_D]=true;
    coast.step(24.,held.data());
    require(coast.camera().worldX(Width)==duel::W&&coast.camera().worldY(Height)==duel::H,
            "Limite basso a destra");
    coast.key(SDLK_HOME);coast.key(SDLK_H);
    require(coast.atCape()&&coast.camera().z==1.,"Ritorno alla mira");

    // Run the same commands in independent games. Deliberately use different
    // cameras to catch any coupling between landscape, projection and outcome.
    int matched=0;
    for(const std::string code:{"000358","111111","792021"}){
        Game valley(art),cape(art);
        const bool series=code=="000358",training=code=="111111";
        auto both=[&](SDL_Keycode key){valley.key(key);cape.key(key);};
        auto compare=[&](){
            const auto& a=valley.match();const auto& b=cape.match();
            require(cape.atCape()&&!valley.atCape()&&valley.mode()==cape.mode()&&
                    valley.cpuTurn()==cape.cpuTurn()&&valley.mapCode()==code&&cape.mapCode()==code&&
                    a.turn==b.turn&&a.wind==b.wind&&a.active==b.active&&a.ground==b.ground&&
                    a.winner==b.winner,"Stesso campo e stato del turno");
            for(int i=0;i<2;++i){
                const auto& u=a.units[i];const auto& v=b.units[i];
                require(u.x==v.x&&u.y==v.y&&u.pitch==v.pitch&&u.piece==v.piece&&u.hp==v.hp&&
                        u.cover==v.cover&&u.moved==v.moved&&u.shell==v.shell&&u.highReady==v.highReady,
                        "Stessi mezzi, integrità e scorte");
            }
            const auto& u=valley.controls();const auto& v=cape.controls();
            require(u.angle==v.angle&&u.power==v.power&&u.shot==v.shot&&u.move==v.move,"Stessa mira");
            const auto& p=valley.trajectory();const auto& q=cape.trajectory();
            require(p.kind==q.kind&&p.target==q.target&&p.damage==q.damage&&p.radius==q.radius&&
                    p.seconds==q.seconds&&p.contact.x==q.contact.x&&p.contact.y==q.contact.y&&
                    p.path.size()==q.path.size(),"Stesso impatto");
            for(size_t n=0;n<p.path.size();++n)
                require(p.path[n].x==q.path[n].x&&p.path[n].y==q.path[n].y,"Stessa traiettoria");
        };
        for(auto* game:{&valley,&cape}){
            enterSetup(*game);
            game->key(SDLK_S);
            for(char digit:code)game->key(SDLK_0+digit-'0');
            game->key(SDLK_RETURN);
            if(series){row(*game,Mode,412);row(*game,Opponent);}
            if(training){row(*game,Mode);row(*game,Ada,412);}
            if(!series&&!training){row(*game,Weather,412);row(*game,Intensity);}
            if(game==&cape)game->key(SDLK_R);
            row(*game,Begin);
        }
        compare();
        if(training){
            both(SDLK_SPACE);valley.step(6);cape.step(6);
            capture(cape,"allenamento");both(SDLK_R);compare();
            require(cape.mode()==Phase::Aim&&cape.match().turn==1,"Riprova in riva al mare");
        }
        for(int leg=0;leg<(series?2:1);++leg){
            if(leg){both(SDLK_RETURN);compare();capture(cape,"ritorno");}
            for(int turn=1;turn<=12&&valley.mode()!=Phase::Over;++turn){
                valley.preset(1);cape.preset(turn%4);
                if(series&&!leg&&turn==9)both(SDLK_UP);
                compare();++matched;
                if(valley.cpuTurn()){valley.step(1.1);cape.step(1.1);}
                else both(SDLK_SPACE);
                valley.step(6);cape.step(6);
                require(valley.mode()==Phase::Review&&cape.mode()==Phase::Review,"Riepiloghi");
                both(SDLK_RETURN);compare();
            }
            require(valley.mode()==Phase::Over,"Chiusura della manche");
        }
        capture(cape,"esito-"+code);
        if(series){
            require(cape.scores().outward==valley.scores().outward&&
                    cape.scores().returning==valley.scores().returning&&
                    cape.scores().winner()==1,"Stesso esito di serie");
        }
        both(SDLK_RETURN);compare();
        require(cape.mode()==Phase::Aim&&cape.match().turn==1,"Nuova serie o rivincita");
    }
    std::cout<<"OK paesaggi, "<<matched<<" turni identici su tre semi, cambio lato, allenamento e serie.\n";
}

void exerciseWinds(const Art& art,const fs::path& output){
    Game g(art);
    auto k=[&](SDL_Keycode key){g.key(key);};
    auto row=[&](int n){
        for(int i=0;i<NumRows&&g.selection()!=n;++i)k(SDLK_DOWN);
        require(g.selection()==n,"Riga vento");
    };
    auto capture=[&](std::string file){
        if(output.empty())return;
        Frame f;g.draw(f);f.save(output/("venti-"+file+".png"),art.palette);
    };
    k(SDLK_DOWN);k(SDLK_RETURN);row(Weather);
    for(auto w:{duel::Wind::Left,duel::Wind::Right,duel::Wind::Gusts,duel::Wind::Calm}){
        k(SDLK_RIGHT);require(g.settings().wind==w,"Ciclo del vento");
    }
    k(SDLK_LEFT);k(SDLK_DOWN);k(SDLK_RIGHT);k(SDLK_UP);k(SDLK_RIGHT);
    k(SDLK_V);require(g.match().upperWind==3&&g.match().wind==-3,"Prima coppia");
    k(SDLK_LEFT);k(SDLK_DOWN);k(SDLK_RIGHT);k(SDLK_V);
    require(!g.settings().twoWinds&&g.settings().wind==duel::Wind::Calm&&g.settings().strength==3,"Intensità in attesa");
    k(SDLK_UP);k(SDLK_LEFT);k(SDLK_V);
    require(g.match().upperWind==-5&&g.match().wind==5,"Ripristino verso e intensità");
    k(SDLK_ESCAPE);k(SDLK_S);k(SDLK_2);k(SDLK_RETURN);
    require(!g.settings().twoWinds&&g.settings().wind==duel::Wind::Gusts,"Vento della sfida");
    k(SDLK_ESCAPE);k(SDLK_DOWN);k(SDLK_DOWN);k(SDLK_RETURN);
    require(g.mode()==Phase::Challenges&&g.settings().twoWinds&&g.match().wind==5,"Ritorno dalla sfida");
    k(SDLK_ESCAPE);k(SDLK_UP);k(SDLK_UP);k(SDLK_UP);k(SDLK_RETURN);
    require(g.mode()==Phase::Setup,"Ritorno in preparazione");
    row(Weather);k(SDLK_RIGHT);k(SDLK_DOWN);k(SDLK_LEFT);
    k(SDLK_S);for(char c:std::string("170343"))k(SDLK_0+c-'0');k(SDLK_RETURN);
    row(Mode);k(SDLK_RIGHT);capture("prepara");row(Begin);k(SDLK_RETURN);
    require(g.practice()&&g.match().upperWind==3,"Allenamento due venti");
    auto adjust=[&](int angle,int power){
        for(int i=0;i<90&&g.controls().angle!=angle;++i)k(g.controls().angle<angle?SDLK_UP:SDLK_DOWN);
        for(int i=0;i<100&&g.controls().power!=power;++i)k(g.controls().power<power?SDLK_RIGHT:SDLK_LEFT);
        require(g.controls().angle==angle&&g.controls().power==power,"Mira due venti");
    };
    auto shoot=[&](int target){
        auto before=g.match();
        const auto actual=duel::play(before,g.controls());
        const auto& preview=g.trajectory();
        require(preview.kind==actual.kind&&preview.target==target&&preview.target==actual.target&&
                preview.damage==actual.damage&&preview.path.size()==actual.path.size()&&
                preview.marker().x==actual.marker().x&&preview.marker().y==actual.marker().y,"Previsione due venti");
        k(SDLK_SPACE);g.step(7.);require(g.mode()==Phase::Review,"Risultato due venti");
    };
    k(SDLK_TAB);adjust(30,70);capture("basso");shoot(-1);capture("scavo");k(SDLK_R);
    adjust(65,70);capture("alto");k(SDLK_H);capture("pulita");k(SDLK_H);
    k(SDLK_0);capture("panorama");k(SDLK_1);shoot(1);capture("centro");k(SDLK_RETURN);
    adjust(75,87);shoot(-1);k(SDLK_RETURN);
    require(g.match().upperWind==-3&&g.match().wind==3,"Inversione");
    capture("inversione");const auto ground=g.match().ground;
    shoot(-1);capture("corto");k(SDLK_R);
    require(g.match().wind==3&&g.match().ground==ground,"R mantiene la coppia e il terreno");
    adjust(30,70);capture("cambio");shoot(1);k(SDLK_RETURN);
    require(g.mode()==Phase::Over&&g.match().turn==3,"Chiusura al turno 3");
    capture("risultato");k(SDLK_DOWN);k(SDLK_RETURN);
    require(g.match().turn==1&&g.match().wind==-3&&g.mapCode()=="170343","Ripeti identica");
    k(SDLK_ESCAPE);k(SDLK_DOWN);k(SDLK_DOWN);k(SDLK_RETURN);k(SDLK_RETURN);
    require(!g.settings().twoWinds&&g.match().wind==0,"Duello rapido calmo");
    std::cout<<"OK vento singolo, V, sfida, anteprima, riprova e cambio di arco.\n";
}

void exerciseHwangja(const Art& art,const fs::path& output){
    Game g(art);
    auto k=[&](SDL_Keycode key){g.key(key);};
    auto image=[&](std::string name){
        Frame frame;g.draw(frame);
        if(!output.empty())frame.save(output/("hwangja-"+name+".png"),art.palette);
        return frame.data;
    };
    auto click=[&](int x,int y){
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=x;e.button.y=y;g.event(e);
    };
    auto wheel=[&](int amount){
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_WHEEL;e.wheel.y=amount;g.event(e);
    };
    using duel::Piece;
    const auto title=image("menu");
    k(SDLK_C);k(SDLK_5);
    const auto free=image("scheda");
    k(SDLK_F);image("fissa");k(SDLK_1);image("torna");k(SDLK_F);
    require(free==image("libera"),"Rientro sulla scheda e rilascio del segnalibro");
    click(863,95);k(SDLK_TAB);k(SDLK_1);click(858,95);k(SDLK_TAB);
    require(free==image("ritorno"),"Il riferimento segue il cambio di lato");
    k(SDLK_F);k(SDLK_ESCAPE);
    require(title==image("annulla"),"Annullamento senza modifiche");
    k(SDLK_C);k(SDLK_TAB);k(SDLK_5);image("destra");k(SDLK_RETURN);
    require(g.selection()==Berto&&g.settings().pieces[1]==Piece::Hwangja,"C Tab 5 Invio");
    const auto setup=image("assegna");
    k(SDLK_C);k(SDLK_TAB);k(SDLK_F);k(SDLK_1);k(SDLK_ESCAPE);
    require(setup==image("rientro"),"Rientro in preparazione senza modifiche");
    k(SDLK_RIGHT);require(g.settings().pieces[1]==Piece::Ballista,"Ciclo destro in preparazione");
    k(SDLK_LEFT);k(SDLK_C);click(490,508);click(842,29);wheel(-1);
    k(SDLK_F);image("ciclo");wheel(1);click(815,506);
    require(g.settings().pieces[0]==Piece::Hwangja,"Conferma la scheda visibile");
    k(SDLK_C);require(free==image("nuova-visita"),"Segnalibro azzerato");
    k(SDLK_ESCAPE);k(SDLK_DOWN);k(SDLK_DOWN);k(SDLK_RIGHT);k(SDLK_RIGHT);
    image("vetta");k(SDLK_UP);k(SDLK_UP);k(SDLK_UP);k(SDLK_UP);k(SDLK_RETURN);
    require(g.mode()==Phase::Aim&&g.settings().field==duel::Field::Summit,"Vetta");
    for(auto& u:g.match().units)require(u.hp==4&&!u.cover,"Quattro punti senza riparo");
    const auto initial=g.match().ground;
    for(int t=1;t<=3;t++){
        const std::string turn=std::to_string(t);
        const auto side=g.match().active;
        require(g.controls().shot==duel::Shot::Ball&&!duel::canMove(g.match()),"Slitta ferma");
        auto expected=g.match();auto event=duel::play(expected,g.controls());
        const auto& aim=g.trajectory();
        require(aim.kind==duel::Hit::Unit&&aim.target==1-side&&aim.damage==2&&
                aim.contact.x==event.contact.x&&aim.contact.y==event.contact.y,"Palla e impatto");
        std::cout<<"Hwangja T"<<t<<" centro "<<aim.contact.x<<","<<aim.contact.y
                 <<" integrita "<<expected.units[0].hp<<"-"<<expected.units[1].hp<<"\n";
        k(SDLK_1);image("mira-"+turn);
        k(t==3?SDLK_0:SDLK_2+side);image("posa-"+turn);
        k(SDLK_SPACE);g.step(.08);image("rinculo-"+turn);
        g.step(6.);k(SDLK_1);image("impatto-"+turn);
        require(g.mode()==Phase::Review,"Riepilogo del centro");
        k(SDLK_RETURN);
        if(t!=3)require(g.match().units[1-side].hp==expected.units[1-side].hp&&
                        g.match().ground==expected.ground,"Conferma del centro");
    }
    require(g.mode()==Phase::Over,"Vittoria della slitta");
    image("vittoria");k(SDLK_RETURN);image("rivincita");
    require(g.playerID(0)==1&&g.match().turn==1&&g.match().ground==initial,"Rivincita");
    for(int i=0;i<20;++i)k(SDLK_UP);
    k(SDLK_2);image("alto");k(SDLK_SPACE);g.step(.08);image("alto-rinculo");
}

void exerciseRepair(const Art& art,const fs::path& output){
    for(int test=0;test<4;++test){
        Game g(art);
        auto k=[&](SDL_Keycode key){g.key(key);};
        auto image=[&](std::string name){
            Frame f;g.draw(f);
            if(!output.empty())f.save(output/("cresta-"+name+".png"),art.palette);
            return f.data;
        };
        auto click=[&](int x,int y){
            SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
            e.button.x=x;e.button.y=y;g.event(e);
        };
        auto row=[&](int i){click(696,SetupY+SetupStep*i+10);};
        auto point=[&](int angle,int power){
            for(int i=0;i<100&&g.controls().angle!=angle;i++)k(g.controls().angle<angle?SDLK_UP:SDLK_DOWN);
            for(int i=0;i<100&&g.controls().power!=power;i++)k(g.controls().power<power?SDLK_RIGHT:SDLK_LEFT);
            require(g.controls().angle==angle&&g.controls().power==power,"Mira variabile");
        };
        auto fire=[&]{
            k(SDLK_SPACE);g.step(7.);require(g.mode()==Phase::Review,"Risposta da accettare");
        };
        auto commit=[&]{
            k(SDLK_RETURN);
            if(g.mode()==Phase::Action)g.step(7.);
        };
        auto play=[&](int angle,int power){point(angle,power);fire();commit();};
        const bool pair=test==3,high=test==1,summit=test>=2;
        k(SDLK_C);k(pair?SDLK_5:SDLK_4);k(SDLK_RETURN);
        k(SDLK_C);k(SDLK_TAB);k(SDLK_5);k(SDLK_RETURN);
        if(summit){row(Terrain);row(Terrain);}
        else{k(SDLK_S);for(char c:std::string("170343"))k(SDLK_0+c-'0');k(SDLK_RETURN);}
        if(high||pair){k(SDLK_R);row(Move);row(Assist);}
        row(Mode);row(Begin);
        require(g.practice(),"Prova in allenamento");
        if(pair){
            k(SDLK_M);require(g.controls().gap<0&&g.match().units[0].charge,"Nessuno scavo");
            image("nessuna");play(15,30);play(15,30);
            k(SDLK_M);require(g.controls().gap==0,"Prima breccia da sinistra");
            auto first=image("due-sinistra");click(294,492);
            require(g.controls().gap==1,"Scelta con mouse");image("due-destra");
            click(229,502);k(SDLK_LEFT);k(SDLK_RIGHT);
            require(g.controls().gap==0&&image("scelta-ciclica")==first,"Ordine circolare");
            k(SDLK_M);point(65,75);k(SDLK_M);
            require(image("tattica")==first,"Tattica senza indizi di tiro");
            k(SDLK_RIGHT);fire();k(SDLK_R);
            require(g.controls().gap<0&&g.controls().angle==65&&g.match().units[0].charge,
                    "R ripristina la mira precedente");
            k(SDLK_M);k(SDLK_RIGHT);fire();commit();k(SDLK_M);
            require(g.controls().gap==0&&duel::choices(g.match()).size()==1,"Due cariche distinte");
            fire();commit();
            require(!g.match().units[0].charge&&!g.match().units[1].charge,"Entrambe spese");
            continue;
        }
        if(summit){
            play(45,100);play(85,100);play(42,100);play(85,100);play(32,67);
        }else play(69,87);
        play(85,100);
        point(summit?15:high?63:5,summit?85:100);k(SDLK_TAB);fire();commit();
        std::string variant=summit?"vetta":high?"alta":"bassa";
        const auto start=g.match();
        require(start.pending[0].due==start.turn+1,"Pietra in volo");
        point(65,75);image(variant+"-varco");
        require(g.trajectory().target==0&&g.trajectory().damage==2,"Risposta diretta");
        fire();image(variant+"-risposta");k(SDLK_R);
        k(SDLK_M);
        const auto preview=image(variant+"-scelta");
        require(g.trajectory().kind==duel::Hit::Repaired&&g.controls().gap>=0,"Ripara cresta");
        k(SDLK_3);image(variant+"-freccia");k(SDLK_1);k(SDLK_H);image(variant+"-pulita");k(SDLK_H);
        k(SDLK_ESCAPE);k(SDLK_ESCAPE);k(SDLK_M);point(85,100);k(SDLK_M);
        require(image(variant+"-annulla")==preview,"Scelta indipendente dalla mira e dalla visuale");
        fire();image(variant+"-riparata");k(SDLK_R);
        require(g.controls().gap<0&&g.match().units[1].charge&&g.match().ground==start.ground&&
                g.match().pending[0].sample==start.pending[0].sample&&g.match().wind==start.wind,
                "R ripristina lo scavo e la pietra");
        k(SDLK_M);fire();k(SDLK_RETURN);
        require(g.mode()==Phase::Action,"Caduta dopo la risposta");
        g.step(g.trajectory().seconds*.91);image(variant+"-caduta");
        g.step(6.);image(variant+"-residuo");
        require(g.match().units[1].hp==(high?1:4)&&!g.match().units[1].charge,"Caduta e spesa");
        point(summit?19:5,summit?78:100);
        require(g.trajectory().kind==duel::Hit::Ground,"La terra rimasta ferma il tiro basso");
        fire();image(variant+"-scavo");k(SDLK_R);point(67,100);
        require(g.trajectory().target==1,"Il tiro alto supera la cresta");
        fire();image(variant+"-supera");
    }
    std::cout<<"OK Hwangja, due scavi, annullamento, riprova, Macigno su 170343 e Vetta.\n";
}

void exerciseStrata(const Art& art,const fs::path& output){
    using duel::Strata;
    Game g(art);
    auto k=[&](SDL_Keycode key){g.key(key);};
    auto image=[&](const std::string& name){
        if(output.empty())return;
        Frame f;g.draw(f);f.save(output/("strati-"+name+".png"),art.palette);
    };
    auto click=[&](int x,int y){
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=x;e.button.y=y;g.event(e);
    };
    auto row=[&](int i,int x=696){click(x,SetupY+SetupStep*i+10);};
    auto point=[&](int angle,int power){
        for(int i=0;i<100&&g.controls().angle!=angle;i++)k(g.controls().angle<angle?SDLK_UP:SDLK_DOWN);
        for(int i=0;i<100&&g.controls().power!=power;i++)k(g.controls().power<power?SDLK_RIGHT:SDLK_LEFT);
        require(g.controls().angle==angle&&g.controls().power==power,"Mira sulla vena");
    };
    k(SDLK_G);k(SDLK_C);k(SDLK_4);k(SDLK_RETURN);
    k(SDLK_C);k(SDLK_TAB);k(SDLK_5);k(SDLK_RETURN);
    require(g.settings().strata==Strata::Off,"Opzione inizialmente spenta");
    k(SDLK_S);for(char c:std::string("170343"))k(SDLK_0+c-'0');k(SDLK_RETURN);
    k(SDLK_R);k(SDLK_G);
    const auto initial=g.match();
    k(SDLK_S);k(SDLK_1);k(SDLK_ESCAPE);
    require(g.match().rock==initial.rock&&initial.options.terrainSeed==170343,"Annullamento del seme");
    click(845,450);require(g.settings().strata==Strata::Off,"Pulsante di disattivazione");
    click(845,450);require(g.settings().strata==Strata::Vein,"Pulsante di attivazione");
    row(Mode);image("prepara");row(Begin);k(SDLK_G);k(SDLK_1);
    require(g.practice()&&g.match().options.strata==Strata::Vein,"Opzione bloccata durante il duello");
    for(bool soil:{true,false}){
        point(72,soil?94:93);
        auto hit=g.trajectory();
        std::string material=soil?"terra":"roccia";
        require(hit.kind==duel::Hit::Ground&&(soil?hit.layer==-1:hit.layer>=0),"Materiale prima del tiro");
        image(material+"-mira");k(SDLK_SPACE);g.step(animation::release+hit.seconds+.22);
        image(material+"-impatto");g.step(7.);image(material+"-scavo");
        require(g.mode()==Phase::Review,"Risultato dello scavo");k(SDLK_R);
        require(g.match().ground==initial.ground&&g.match().rock==initial.rock,"R ripristina la vena");
    }
    point(69,87);k(SDLK_SPACE);g.step(7.);k(SDLK_RETURN);
    k(SDLK_M);k(SDLK_0);image("ripara");k(SDLK_H);image("panoramica");k(SDLK_H);
    k(SDLK_SPACE);g.step(7.);k(SDLK_R);k(SDLK_M);k(SDLK_SPACE);g.step(7.);k(SDLK_RETURN);
    require(g.match().ground==initial.ground&&g.match().rock==initial.rock&&
            !g.match().units[1].charge,"Riparazione della vena");

    Game series(art);
    series.key(SDLK_DOWN);series.key(SDLK_RETURN);series.key(SDLK_G);series.key(SDLK_V);
    series.key(SDLK_ESCAPE);series.key(SDLK_S);series.key(SDLK_2);series.key(SDLK_RETURN);
    require(series.settings().strata==Strata::Off,"Sfida a terreno ordinario");
    series.key(SDLK_ESCAPE);series.key(SDLK_DOWN);series.key(SDLK_DOWN);series.key(SDLK_RETURN);
    require(series.settings().strata==Strata::Vein,"Ripristina gli strati dopo la sfida");
    series.key(SDLK_ESCAPE);series.key(SDLK_UP);series.key(SDLK_UP);series.key(SDLK_UP);series.key(SDLK_RETURN);
    require(series.mode()==Phase::Setup,"Rientro in preparazione");
    auto select=[&](int i,int x){
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
        e.button.x=x;e.button.y=SetupY+SetupStep*i+10;series.event(e);
    };
    select(Mode,412);select(Begin,696);
    auto opening=series.match();
    require(series.series()&&opening.options.strata==Strata::Vein,"Andata con vena");
    for(int i=0;i<12&&series.mode()!=Phase::Over;++i){
        series.key(SDLK_SPACE);series.step(7.);series.key(SDLK_RETURN);
    }
    series.key(SDLK_RETURN);
    const auto& m=series.match();
    require(series.secondLeg()&&m.rock==opening.rock&&m.ground==opening.ground&&
            m.wind==opening.wind&&m.units[0].shell==opening.units[0].shell,"Scambio sulla stessa vena");
}

void exerciseCorrector(const Art& art,const fs::path& output,CpuTime time=CpuTime::One){
    using duel::Intent;
    for(int test=0;test<4;++test){
        Game g(art);
        auto key=[&](SDL_Keycode k){g.key(k);};
        auto image=[&](std::string name){
            Frame f;g.draw(f);
            if(!output.empty()&&!name.empty()){
                if(time==CpuTime::One)f.save(output/("correttore-"+name+".png"),art.palette);
                else if(time==CpuTime::Manual&&((!test&&name=="aumento")||name=="ripara"))
                    f.save(output/("tempo-"+name+".png"),art.palette);
            }
            return f.data;
        };
        auto row=[&](int i,int x=696){
            SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
            e.button.x=x;e.button.y=SetupY+SetupStep*i+10;g.event(e);
        };
        auto accept=[&]{
            g.step(7.);require(g.mode()==Phase::Review,"Riepilogo del Correttore");
            key(SDLK_RETURN);
            if(g.mode()==Phase::Action)g.step(7.);
        };
        auto human=[&](int angle,int power,bool stone=false){
            require(g.mode()==Phase::Aim&&!g.cpuTurn(),"Mira locale");
            for(int i=0;i<100&&g.controls().angle!=angle;i++)key(g.controls().angle<angle?SDLK_UP:SDLK_DOWN);
            for(int i=0;i<100&&g.controls().power!=power;i++)key(g.controls().power<power?SDLK_RIGHT:SDLK_LEFT);
            if(stone)key(SDLK_TAB);
            require(g.controls().angle==angle&&g.controls().power==power,"Mira di prova");
            key(SDLK_SPACE);accept();
        };
        auto autoAim=[&](int angle,int power,Intent expected,std::string shot){
            require(g.mode()==Phase::Aim&&g.cpuTurn()&&g.intention()==expected,"Intenzione del Correttore");
            if(angle>=0)require(g.controls().angle==angle&&g.controls().power==power,"Mira del Correttore");
            const auto before=g.confirmedShots();
            const auto pixels=image(shot);
            key(SDLK_H);
            require(image(shot=="aumento"?"senza-aiuti":"")!=pixels,"H nasconde la decisione");
            key(SDLK_H);key(SDLK_0);key(SDLK_UP);key(SDLK_TAB);key(SDLK_SPACE);
            require(g.mode()==Phase::Aim&&g.camera().z==.5,"Camera libera durante la mira");
            key(SDLK_1);
            require(image("")==pixels,"Mira conservata");
            require(g.cpuTime()==time,"Tempo CPU conservato fra i turni");
            if(time==CpuTime::Manual){
                g.step(12.);
                require(g.mode()==Phase::Aim,"Attesa di conferma della CPU");
                key(SDLK_RETURN);
            }else{
                const int ticks=time==CpuTime::One?50:150;
                for(int n=1;n<ticks;++n)g.step(.02);
                require(g.mode()==Phase::Aim,"Non anticipare la mira");
                g.step(.02);
            }
            require(g.mode()==Phase::Action,"Avvio della scelta della CPU");
            g.step(7.);key(SDLK_R);
            require(g.mode()==Phase::Review&&g.confirmedShots()==before,"Solo i tiri accettati entrano in memoria");
            key(SDLK_RETURN);if(g.mode()==Phase::Action)g.step(7.);
        };
        key(SDLK_C);key(SDLK_4);key(SDLK_RETURN);
        key(SDLK_C);key(SDLK_TAB);key(SDLK_5);key(SDLK_RETURN);
        key(SDLK_S);for(char c:std::string("170343"))key(SDLK_0+c-'0');key(SDLK_RETURN);
        key(SDLK_V);row(Deploy);
        const bool series=test==1,repair=test==2;
        if(!repair)row(Assist);
        if(series)row(Mode,412);
        if(series||repair||time==CpuTime::Manual)key(SDLK_R);
        row(Opponent);require(g.opponent()==Controller::Classic,"Prima opzione al computer");
        if(!test)image("classico");
        key(SDLK_RIGHT);require(g.opponent()==Controller::Corrector,"Secondo stile");
        key(SDLK_RIGHT);require(g.opponent()==Controller::Local,"Ciclo a tre");
        row(Opponent,412);
        require(g.opponent()==Controller::Corrector,"Scelta inversa col mouse");
        for(int i=0;i<int(time);++i)key(SDLK_F3);
        if(!test)image("prepara");
        if(test==3){
            key(SDLK_ESCAPE);key(SDLK_S);key(SDLK_1);key(SDLK_RETURN);
            require(g.opponent()==Controller::Classic&&!g.confirmedShots(),"Classico nelle sfide");
            key(SDLK_ESCAPE);key(SDLK_DOWN);key(SDLK_DOWN);key(SDLK_RETURN);
            require(g.opponent()==Controller::Corrector,"Ripristina stile personale");
            key(SDLK_ESCAPE);key(SDLK_UP);key(SDLK_UP);key(SDLK_UP);key(SDLK_RETURN);
            row(Mode);
            require(g.practice()&&g.opponent()==Controller::Local,"Allenamento solo locale");
            row(Begin);key(SDLK_SPACE);g.step(7.);key(SDLK_R);
            require(g.mode()==Phase::Aim&&g.match().turn==1&&!g.confirmedShots(),"R non crea ricordi");
            continue;
        }
        row(Begin);
        if(repair){
            human(69,94);
            autoAim(23,74,Intent::LowArc,"basso");
            human(7,100,true);
            require(g.controls().gap>=0,"Risposta alla pietra");
            autoAim(-1,0,Intent::Repair,"ripara");
            require(g.match().turn==5&&!g.match().units[1].charge&&g.confirmedShots()==1,"Ripara non insegna un tiro");
            continue;
        }
        human(67,95);autoAim(65,70,Intent::HighArc,series?"andata":"apertura");
        require(g.confirmedShots()==1,"Memoria della prima coppia");
        human(5,100);autoAim(65,70,Intent::Ready,series?"":"inversione");
        human(67,90);autoAim(65,75,Intent::More,series?"":"aumento");
        human(67,95);autoAim(65,70,Intent::Repeat,series?"":"ripeti");
        require(g.mode()==Phase::Over&&g.confirmedShots()==4,"Quattro tiri confermati");
        if(!series){
            key(SDLK_DOWN);key(SDLK_RETURN);
            require(!g.cpuTurn()&&!g.confirmedShots()&&g.match().turn==1,"Ripeti identica senza memoria");
            human(67,95);autoAim(65,70,Intent::HighArc,"");
            human(5,100);autoAim(65,70,Intent::Ready,"");
            human(67,90);autoAim(65,75,Intent::More,"");
            human(67,95);autoAim(65,70,Intent::Repeat,"");
        }
        key(SDLK_RETURN);
        require(g.cpuTurn()&&g.match().active==0&&g.secondLeg()==series&&
                g.opponent()==Controller::Corrector&&!g.confirmedShots(),"Nuova manche dal lato opposto");
        require(g.cpuTime()==time,"Tempo CPU dopo lo scambio dei lati");
        image(series?"ritorno":"rivincita");
    }
    std::cout<<"OK Correttore, memoria per vento, R, sfida, riparazione, rivincita e cambio lato.\n";
}

void exercise(const Art& art,const fs::path& output) {
    Game g(art);
    Frame f;
    if(!output.empty()) fs::create_directories(output);
    auto capture=[&](const std::string& path){
        g.draw(f);
        require(std::find(f.data.begin(),f.data.end(),0)==f.data.end(),"Sfondo incompleto");
        if(!output.empty()) f.save(output/(path+".png"),art.palette);
    };
    capture("menu");
    exerciseCorrector(art,output);
    exerciseStrata(art,output);
    exerciseHwangja(art,output);
    exerciseRepair(art,output);
    exerciseWinds(art,output);
    exerciseLandscapes(art,output);
    if(!output.empty()){
        exerciseCpuTime(art,output);
        exerciseCorrector(art,output,CpuTime::Manual);
    }
    exerciseHandoff(art);exerciseStarts(art);exerciseExamples(art,output);
    exerciseSeries(art,output);exercisePlayers(art,output);
    for(bool cape:{false,true})exerciseChallenges(art,output,cape);
    Game duelTest(art);
    duelTest.key(SDLK_DOWN);duelTest.key(SDLK_RETURN);duelTest.key(SDLK_S);
    for(char ch:std::string("792021"))duelTest.key(SDLK_0+ch-'0');
    duelTest.key(SDLK_RETURN);
    for(int i=Terrain;i<Opponent;++i)duelTest.key(SDLK_DOWN);
    duelTest.key(SDLK_RIGHT);duelTest.key(SDLK_DOWN);duelTest.key(SDLK_RETURN);
    for(int i=0;i<6;++i) {
        if(duelTest.cpuTurn())duelTest.step(1.2);
        else duelTest.key(SDLK_SPACE);
        duelTest.step(6.);duelTest.key(SDLK_RETURN);
    }
    const auto& match=duelTest.match();
    const auto& gun=match.units[0];
    require(match.turn==7&&gun.pitch>0&&gun.y>694&&duel::supported(gun,0,match.ground),
            "Ruota del Napoleon dopo il sesto tiro");
    auto detail=[&](const char* path){
        duelTest.draw(f);
        if(!output.empty())f.save(output/(std::string(path)+".png"),art.palette);
    };
    detail("seme-appoggio");
    duelTest.preset(2);duelTest.key(SDLK_H);detail("seme-ruota");
    duelTest.preset(0);detail("seme-ruota-panorama");
    duelTest.preset(1);duelTest.key(SDLK_H);
    require(duelTest.trajectory().kind==duel::Hit::Unit&&duelTest.trajectory().target==1,
            "Tiro sul cingolo dopo il cambio di visuale");
    Game practice(art);
    practice.key(SDLK_DOWN);practice.key(SDLK_RETURN);practice.key(SDLK_S);
    for(char ch:std::string("792021"))practice.key(SDLK_0+ch-'0');
    practice.key(SDLK_RETURN);
    for(int i=Terrain;i<Mode;++i)practice.key(SDLK_DOWN);
    practice.key(SDLK_RIGHT);practice.key(SDLK_DOWN);practice.key(SDLK_DOWN);practice.key(SDLK_RETURN);
    require(practice.practice(),"Allenamento del Napoleon");
    duel::Match repeat;
    for(int turn=1;turn<=6;++turn) {
        auto aimAt=[&](int angle,int power) {
            const int a=angle-practice.controls().angle,b=power-practice.controls().power;
            for(int i=0;i<std::abs(a);++i)practice.key(a>0?SDLK_UP:SDLK_DOWN);
            for(int i=0;i<std::abs(b);++i)practice.key(b>0?SDLK_RIGHT:SDLK_LEFT);
        };
        if(turn==2){practice.key(SDLK_TAB);aimAt(6,84);}
        if(turn==4){practice.key(SDLK_M);aimAt(29,64);}
        if(turn==6){practice.key(SDLK_TAB);aimAt(42,50);}
        const auto before=practice.match();
        repeat=before;
        const auto prediction=duel::play(repeat,practice.controls());
        require(prediction.kind==practice.trajectory().kind&&prediction.target==practice.trajectory().target,
                "Previsione e tiro in Allenamento");
        practice.key(SDLK_SPACE);practice.step(6.);
        if(turn==6) {
            practice.preset(0);practice.key(SDLK_R);
            require(practice.mode()==Phase::Aim&&practice.match().ground==before.ground&&
                    practice.match().units[0].pitch==before.units[0].pitch&&
                    practice.match().units[0].y==before.units[0].y,"Ripristino appoggio");
            practice.preset(2);practice.key(SDLK_SPACE);practice.step(6.);
        }
        practice.key(SDLK_RETURN);
    }
    // The computer now chooses a different response at turn four.
    // Compare the retried manual shot with its own accepted outcome.
    require(practice.match().ground==repeat.ground&&practice.match().units[0].pitch==repeat.units[0].pitch&&
            practice.match().units[0].y==repeat.units[0].y&&repeat.units[0].pitch>30,
            "Appoggio identico dopo R e cambio visuale");
    auto click=[&](float x,float y) {
        SDL_Event event{};
        event.type=SDL_EVENT_MOUSE_BUTTON_DOWN;event.button.button=SDL_BUTTON_LEFT;
        event.button.x=x;event.button.y=y;g.event(event);
    };
    g.key(SDLK_C);require(g.mode()==Phase::Catalog,"Apertura catalogo");
    capture("catalogo-napoleon");
    g.key(SDLK_LEFT);capture("catalogo-ballista");
    g.key(SDLK_LEFT);capture("catalogo-hwangja");
    g.key(SDLK_LEFT);capture("catalogo-trabucco");
    g.key(SDLK_TAB);capture("catalogo-trabucco-dx");g.key(SDLK_TAB);
    g.key(SDLK_LEFT);g.key(SDLK_TAB);capture("catalogo-paladin");
    click(120,500);
    require(g.mode()==Phase::Title&&g.selection()==0&&g.settings().pieces==duel::Settings{}.pieces,
            "Annullamento del catalogo");
    click(480,TitleY+80);click(350,28);click(811,503);
    require(g.mode()==Phase::Setup&&g.selection()==Ada&&g.match().units[0].piece==duel::Piece::Ballista,
            "Selezione per Ada dal menu");
    g.key(SDLK_DOWN);
    click(619,24);g.key(SDLK_2);g.key(SDLK_ESCAPE);
    require(g.mode()==Phase::Setup&&g.selection()==Berto&&g.settings().pieces[1]==duel::Piece::Paladin,
            "Rientro in preparazione");
    for(int i=Berto;i<Move;++i)g.key(SDLK_DOWN);
    g.key(SDLK_RIGHT);g.key(SDLK_C);g.key(SDLK_2);g.key(SDLK_TAB);
    capture("catalogo-fermo");
    g.key(SDLK_RETURN);
    require(g.mode()==Phase::Setup&&g.selection()==Berto&&!g.settings().movement&&
        g.settings().pieces[0]==duel::Piece::Ballista&&g.settings().pieces[1]==duel::Piece::Napoleon,
        "Schieramento del secondo pezzo senza manovra");
    capture("catalogo-schiera");
    g.key(SDLK_ESCAPE);
    g.key(SDLK_F1);capture("guida");g.key(SDLK_TAB);capture("guida-pezzi");g.key(SDLK_ESCAPE);
    g.key(SDLK_RETURN);
    require(!g.practice()&&g.mode()==Phase::Aim,"Avvio rapido");
    require(art.base[620]==694 && art.base[1280]==694,"Appoggio");
    auto& c=g.camera();
    auto near=[](double a,double b){return std::abs(a-b)<1.e-7;};
    require(near(c.left(),480)&&near(c.top(),270),"Vista iniziale");
    const double wx=c.worldX(314),wy=c.worldY(327);
    SDL_Event e{};
    e.type=SDL_EVENT_MOUSE_WHEEL;e.wheel.y=4;e.wheel.mouse_x=314;e.wheel.mouse_y=327;g.event(e);
    require(near(c.worldX(314),wx)&&near(c.worldY(327),wy),"Zoom al cursore");
    e={};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=SDL_BUTTON_LEFT;
    e.button.x=314;e.button.y=327;g.event(e);
    e={};e.type=SDL_EVENT_MOUSE_MOTION;e.motion.x=524;e.motion.y=487;g.event(e);
    require(near(c.worldX(524),wx)&&near(c.worldY(487),wy),"Trascinamento");
    e.motion.x=10000;e.motion.y=10000;g.event(e);
    require(near(c.left(),0)&&near(c.top(),0),"Limite alto");
    e.motion.x=-10000;e.motion.y=-10000;g.event(e);
    require(near(c.worldX(Width),duel::W)&&near(c.worldY(Height),duel::H),"Limite basso");
    e.type=SDL_EVENT_MOUSE_BUTTON_UP;g.event(e);
    for(int i=0;i<40;++i)g.key(SDLK_PLUS);
    require(near(c.z,Camera::Max),"Zoom massimo");
    for(int i=0;i<40;++i)g.key(SDLK_MINUS);
    require(near(c.z,Camera::Min)&&near(c.left(),0)&&near(c.top(),0),"Campo lungo");
    for(int i=0;i<4;++i){
        g.preset(i);capture(std::array{"panorama","duello","napoleon","paladin"}[i]);
    }
    g.key(SDLK_HOME);g.key(SDLK_H);capture("pulita");g.key(SDLK_H);
    require(g.trajectory().kind==duel::Hit::Ground,"La prima granata deve aprire il varco");
    g.key(SDLK_SPACE);g.step(g.trajectory().seconds*.5);capture("volo");
    g.step(g.trajectory().seconds*.5+.145);capture("impatto");
    g.step(3.);capture("varco");
    require(g.mode()==Phase::Review,"Riepilogo");
    g.key(SDLK_R);require(g.mode()==Phase::Review,"Tiro vincolante");
    g.key(SDLK_RETURN);
    require(g.match().active==1&&g.match().turn==2,"Passaggio");
    require(g.match().ground!=art.base,"Scavo");
    capture("risposta");
    for(int i=0;i<12&&g.mode()!=Phase::Over;++i) {
        g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
    }
    require(g.mode()==Phase::Over,"Fine duello");
    capture("fine");
    g.key(SDLK_RETURN);
    require(g.match().units[0].piece==duel::Piece::Paladin&&g.match().turn==1,"Rivincita");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_C);g.key(SDLK_RETURN);
    require(g.mode()==Phase::Setup&&g.settings().pieces==duel::Settings{}.pieces,
            "Ripristino dei lati dal catalogo dopo una rivincita");
    g.key(SDLK_LEFT);capture("prepara");g.key(SDLK_RIGHT);
    for(int i=0;i<Mode;++i)g.key(SDLK_DOWN);
    g.key(SDLK_RIGHT);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    require(g.practice()&&g.mode()==Phase::Aim,"Allenamento");
    g.key(SDLK_UP);g.key(SDLK_2);
    auto old=g.match();auto aim=g.controls();auto cam=g.camera();
    g.key(SDLK_SPACE);g.step(6.);capture("allenamento");g.key(SDLK_R);
    require(g.mode()==Phase::Aim&&g.match().turn==old.turn&&g.match().ground==old.ground&&
        g.match().units[0].shell==old.units[0].shell&&near(c.z,cam.z)&&g.controls().angle==aim.angle,
        "Annullamento allenamento");
    g.key(SDLK_M);g.key(SDLK_SPACE);g.step(6.);g.key(SDLK_R);
    require(g.controls().move&&!g.match().units[0].moved,"Manovra ripristinata");
    g.key(SDLK_M);
    require(!g.controls().move,"Annullamento manovra");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    for(int i=0;i<Opponent;++i)g.key(SDLK_DOWN);
    g.key(SDLK_RIGHT);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    require(!g.practice()&&!g.cpuTurn(),"CPU iniziale");
    g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
    require(g.cpuTurn(),"Turno del computer");
    const auto machineAim=g.controls();
    g.key(SDLK_UP);g.key(SDLK_TAB);g.key(SDLK_SPACE);g.key(SDLK_0);
    require(g.controls().angle==machineAim.angle&&g.controls().shot==machineAim.shot&&
            g.mode()==Phase::Aim&&near(c.z,.5),"Camera libera e input bloccato per CPU");
    g.key(SDLK_1);capture("computer");
    for(int i=0;i<12&&g.mode()!=Phase::Over;++i){
        if(g.cpuTurn())g.step(1.2);
        else g.key(SDLK_SPACE);
        g.step(6.);g.key(SDLK_RETURN);
    }
    require(g.mode()==Phase::Over,"Chiusura contro CPU");
    g.key(SDLK_RETURN);require(g.cpuTurn()&&g.match().active==0,"CPU nella rivincita");
    g.step(1.2);g.step(6.);g.key(SDLK_RETURN);
    require(!g.cpuTurn()&&g.match().active==1,"Controllo umano nella rivincita");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    g.key(SDLK_DOWN);g.key(SDLK_DOWN);
    g.key(SDLK_LEFT);require(!g.mapCode().empty(),"Accesso al terreno generato");
    g.key(SDLK_LEFT);capture("sella-menu");g.key(SDLK_LEFT);
    g.key(SDLK_DOWN);g.key(SDLK_RIGHT);
    g.key(SDLK_DOWN);g.key(SDLK_LEFT);
    g.key(SDLK_DOWN);g.key(SDLK_RIGHT);
    g.key(SDLK_C);g.key(SDLK_F1);g.key(SDLK_ESCAPE);
    require(g.mode()==Phase::Catalog,"La guida torna alla scheda");
    g.key(SDLK_ESCAPE);
    require(g.mode()==Phase::Setup&&g.selection()==Intensity,"Preparazione conservata");
    require(g.settings().field==duel::Field::Twin&&g.settings().strength==3&&
        g.settings().deployment==duel::Deployment::Close&&g.settings().wind==duel::Wind::Gusts,
        "Preparazione personalizzata");
    capture("crinali-menu");
    for(int i=Intensity;i<Begin;++i)g.key(SDLK_DOWN);
    g.key(SDLK_RETURN);capture("crinali");
    require(g.match().units[0].x>620&&g.match().units[1].x<1280&&g.match().ground!=art.base,
        "Schieramento e profilo");
    auto prepareAgain=[&]{
        g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);
        g.key(SDLK_DOWN);g.key(SDLK_RETURN);
        require(g.mode()==Phase::Setup,"Ritorno alla preparazione");
    };
    auto setupRow=[&](int row){
        require(g.mode()==Phase::Setup,"Selezione in preparazione");
        int delta=row-g.selection();
        for(int i=0;i<std::abs(delta);++i)g.key(delta<0?SDLK_UP:SDLK_DOWN);
        require(g.selection()==row,"Selezione opzione");
    };
    auto digits=[&](std::string code){
        require(g.mode()==Phase::Seed,"Editor del seme");
        for(char d:code)g.key(SDLK_0+d-'0');
    };
    prepareAgain();
    const auto fixed=g.match().ground;
    click(503,22);digits("317450");capture("seme-317450");
    g.key(SDLK_R);click(210,500);
    require(g.mode()==Phase::Setup&&g.selection()==Ada&&g.match().ground==fixed&&
            g.settings().field==duel::Field::Twin&&g.mapCode().empty(),"Annullamento del seme");
    g.key(SDLK_S);digits("999999");g.key(SDLK_BACKSPACE);g.key(SDLK_RETURN);
    require(g.mapCode()=="999990","Cancellazione sesta cifra");
    g.key(SDLK_S);digits("123456");g.key(SDLK_BACKSPACE);g.key(SDLK_BACKSPACE);
    g.key(SDLK_HOME);g.key(SDLK_BACKSPACE);g.key(SDLK_RIGHT);g.key(SDLK_DELETE);
    g.key(SDLK_RETURN);
    require(g.mapCode()=="003400","Cancellazione senza rotazione sulla prima cifra");
    g.key(SDLK_S);digits("123456");click(340,90);g.key(SDLK_BACKSPACE);
    g.key(SDLK_END);g.key(SDLK_DELETE);g.key(SDLK_KP_9);g.key(SDLK_RETURN);
    require(g.mapCode()=="023459","Cursore del mouse e riscrittura su Canc");
    g.key(SDLK_S);g.key(SDLK_END);g.key(SDLK_BACKSPACE);g.key(SDLK_ESCAPE);
    require(g.mapCode()=="023459","Annullamento della cancellazione");
    g.key(SDLK_S);digits("000000");g.key(SDLK_MINUS);g.key(SDLK_RETURN);
    require(g.mapCode()=="999999","Rotazione del seme dal minimo");
    g.key(SDLK_RETURN);g.key(SDLK_PLUS);g.key(SDLK_RETURN);
    require(g.mapCode()=="000000","Rotazione del seme dal massimo");
    g.key(SDLK_RETURN);click(338,65);g.key(SDLK_RIGHT);g.key(SDLK_UP);g.key(SDLK_RIGHT);
    g.key(SDLK_KP_1);g.key(SDLK_1);g.key(SDLK_KP_1);g.key(SDLK_1);
    capture("seme-111111");click(723,501);
    require(g.mapCode()=="111111","Inserimento con tastiera, mouse e tastierino");
    click(584,SetupY+Terrain*SetupStep+10);digits("000631");g.key(SDLK_RETURN);
    require(g.mapCode()=="000631"&&g.match().ground!=art.base,"Distinzione dalla cresta 631");
    g.key(SDLK_RIGHT);
    require(g.mapCode().empty()&&g.match().ground==art.base,"Cresta 631 fissa");
    g.key(SDLK_LEFT);require(g.mapCode()=="000631","Seme ricordato");
    g.key(SDLK_S);digits("792021");capture("seme-792021");
    g.key(SDLK_RETURN);capture("seme-prepara");
    g.key(SDLK_C);g.key(SDLK_RETURN);
    const auto spire=duel::generateTerrain(art.base,792021);
    require(g.mapCode()=="792021"&&g.match().ground==spire,"Profilo conservato dal catalogo");
    setupRow(Begin);g.key(SDLK_RETURN);
    require(!g.cpuTurn()&&g.match().ground==spire,"Partita su anteprima");
    capture("seme-duello");
    g.key(SDLK_H);g.key(SDLK_ESCAPE);capture("seme-pausa");g.key(SDLK_ESCAPE);g.key(SDLK_H);
    g.key(SDLK_SPACE);g.step(6);g.key(SDLK_RETURN);
    require(g.cpuTurn()&&g.mapCode()=="792021","Turno del computer sul seme");
    for(int i=0;i<12&&g.mode()!=Phase::Over;++i){
        if(g.cpuTurn())g.step(1.2);
        else g.key(SDLK_SPACE);
        g.step(6.);g.key(SDLK_RETURN);
    }
    require(g.mode()==Phase::Over&&g.mapCode()=="792021","Fine partita su seme");
    capture("seme-fine");g.key(SDLK_RETURN);
    require(g.cpuTurn()&&g.mapCode()=="792021"&&g.match().ground==spire,"Rivincita sul profilo integro");
    capture("seme-rivincita");
    prepareAgain();g.key(SDLK_S);digits("162950");capture("seme-162950");g.key(SDLK_RETURN);
    setupRow(Mode);g.key(SDLK_RIGHT);setupRow(Begin);g.key(SDLK_RETURN);
    const auto twin=duel::generateTerrain(art.base,162950);
    require(g.practice()&&g.mapCode()=="162950"&&g.match().ground==twin,"Allenamento su seme");
    g.key(SDLK_SPACE);g.step(6.);capture("seme-allenamento");g.key(SDLK_R);
    require(g.mode()==Phase::Aim&&g.match().ground==twin&&g.mapCode()=="162950"&&
        g.match().units[0].shell,"Profilo e scorta dopo R");
    g.key(SDLK_ESCAPE);g.key(SDLK_DOWN);g.key(SDLK_DOWN);g.key(SDLK_RETURN);g.key(SDLK_RETURN);
    require(g.match().ground==art.base&&g.mapCode().empty()&&!g.practice(),"Ripristino duello rapido");
    std::cout<<"OK camera, catalogo, terreni, tiro, ripristino, rivincita, allenamento. Colori mondo "
             <<art.palette.nWorld<<", mezzi "<<art.palette.nUnits<<", HUD 32.\n";
}
}

int main(int argc,char** argv) try {
    const std::string option=argc>1?argv[1]:"";
    if(option=="--help"){
        std::cout<<"Scorched Earth Advanced | --test | --test-cpu-time | --smoke | --captures CARTELLA\n";return 0;
    }
    auto base=SDL_GetBasePath();
    if(!base) throw std::runtime_error(SDL_GetError());
    const Art art(fs::path(base)/"assets");
    if(option=="--test-cpu-time"){
        exerciseCpuTime(art,{});
        for(auto time:{CpuTime::Three,CpuTime::Manual}){
            exerciseCorrector(art,{},time);
            for(bool cape:{false,true}) exerciseChallenges(art,{},cape,time);
        }
        return 0;
    }
    if(option=="--test" || option=="--captures"){
        if(option=="--captures" && argc!=3) throw std::runtime_error("Indicare una cartella per le catture");
        exercise(art,argc==3?fs::path(argv[2]):fs::path{});return 0;
    }
    const bool smoke=option=="--smoke";
    if(!option.empty()&&!smoke) throw std::runtime_error("Opzione sconosciuta");
    Screen screen;screen.open(smoke);
    Frame frame; Game game(art);
    auto last=SDL_GetTicksNS();
    while(game.running){
        const auto now=SDL_GetTicksNS();
        double dt=std::min(.05,(now-last)*1.e-9);last=now;
        SDL_Event ev;
        while(SDL_PollEvent(&ev)){
            if(ev.type==SDL_EVENT_KEY_DOWN&&ev.key.key==SDLK_F11&&!ev.key.repeat)
                SDL_SetWindowFullscreen(screen.window,!(SDL_GetWindowFlags(screen.window)&SDL_WINDOW_FULLSCREEN));
            SDL_ConvertEventToRenderCoordinates(screen.renderer,&ev);
            game.event(ev);
        }
        game.step(dt,SDL_GetKeyboardState(nullptr));
        game.draw(frame);
        screen.present(frame,art.palette);
        if(smoke) break;
        constexpr Uint64 period=1000000000/60;
        auto work=SDL_GetTicksNS()-now;
        if(work<period) SDL_DelayNS(period-work);
    }
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<'\n';return 1;
}

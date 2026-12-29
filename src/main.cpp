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
        check(SDL_CreateWindowAndRenderer("Scorched Earth Advanced  -  Dolomiti",Width,Height,flags,&window,&renderer));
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
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);row(Opponent);row(Begin);play(false);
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
    exerciseHandoff(art);exerciseStarts(art);exerciseExamples(art,output);
    exerciseSeries(art,output);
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
        std::cout<<"Scorched Earth Advanced | --test | --smoke | --captures CARTELLA\n";return 0;
    }
    auto base=SDL_GetBasePath();
    if(!base) throw std::runtime_error(SDL_GetError());
    const Art art(fs::path(base)/"assets");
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

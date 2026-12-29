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
    require(duelTest.trajectory().kind==duel::Hit::Ground,"Traiettoria dopo lo scavo");
    Game practice(art);
    practice.key(SDLK_DOWN);practice.key(SDLK_RETURN);practice.key(SDLK_S);
    for(char ch:std::string("792021"))practice.key(SDLK_0+ch-'0');
    practice.key(SDLK_RETURN);
    for(int i=Terrain;i<Mode;++i)practice.key(SDLK_DOWN);
    practice.key(SDLK_RIGHT);practice.key(SDLK_DOWN);practice.key(SDLK_DOWN);practice.key(SDLK_RETURN);
    require(practice.practice(),"Allenamento del Napoleon");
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
    require(practice.match().ground==match.ground&&practice.match().units[0].pitch==gun.pitch&&
            practice.match().units[0].y==gun.y,"Appoggio identico dopo R e cambio visuale");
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

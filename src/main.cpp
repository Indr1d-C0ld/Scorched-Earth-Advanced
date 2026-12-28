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
    g.key(SDLK_DOWN);g.key(SDLK_RETURN);
    require(g.mode()==Phase::Setup,"Preparazione");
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
    g.key(SDLK_LEFT);capture("sella-menu");g.key(SDLK_LEFT);
    g.key(SDLK_DOWN);g.key(SDLK_RIGHT);
    g.key(SDLK_DOWN);g.key(SDLK_LEFT);
    g.key(SDLK_DOWN);g.key(SDLK_RIGHT);
    require(g.settings().field==duel::Field::Twin&&g.settings().strength==3&&
        g.settings().deployment==duel::Deployment::Close&&g.settings().wind==duel::Wind::Gusts,
        "Preparazione personalizzata");
    capture("crinali-menu");
    for(int i=Intensity;i<Begin;++i)g.key(SDLK_DOWN);
    g.key(SDLK_RETURN);capture("crinali");
    require(g.match().units[0].x>620&&g.match().units[1].x<1280&&g.match().ground!=art.base,
        "Schieramento e profilo");
    std::cout<<"OK camera, tiro, ripristino, rivincita, allenamento. Colori mondo "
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

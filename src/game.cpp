// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "bot.hpp"
#include "sound.hpp"
#include <algorithm>
#include <stdexcept>

namespace sea {
using namespace duel;

Game::Game(const Art& resources):art(resources) {resetField();}
void Game::resetField() {
    memory.reset();
    options.terrainSeed=generated?seed:0;
    state=duel::start(options,generated?generateTerrain(art.base,seed):art.base);
    initial=state.ground;
}
void Game::start() {
    if(series()) {score={};swapped=false;}
    startLeg();
}
void Game::startLeg() {
    drag=false;winch={-1.,-1.};rate={1.,1.};
    resetField();
    cursor=0;dialog=Dialog::None;view=Camera{};hud=true;
    turn();
}
void Game::turn() {
    descending=false;elapsed=0;aimTime=0;phase=Phase::Aim;
    outline=false;noticeTime=0;
    winch[state.active]=-1.;
    aim=state.units[state.active].aim;
    aim.move=false;
    if(cpuTurn()){
        if(controller==Controller::Corrector){
            const auto choice=memory.choose(state,assisted);
            aim=choice.aim;
            intent=choice.intent;
        }else aim=duel::chooseBot(state);
    }
    preview();
}
void Game::preview() {
    resolved=state;
    Match before;
    prediction=play(resolved,aim,incoming()?&before:nullptr);
    if(willFall()){
        next=std::move(before);
        next.active=resolved.active;
    }else next=resolved;
    lineOfFire={};estimate={};
    if(prediction.kind==Hit::Launched){
        auto copy=state;
        Aim instant=aim;instant.shot=Shot::Boulder;
        lineOfFire=play(copy,instant);
        estimate=predictFall(next,state.active,false);
    }
}
void Game::accept(){
    if(descending&&controller==Controller::Corrector&&cpuTurn())memory.land(prediction);
    if(next.winner>=0) {
        if(series())score.record(swapped,next);
        phase=Phase::Over;cursor=0;view=Camera{};drag=false;
        sound::play(sound::Cue::Victory);
    } else {
        const auto report=descending?fallResult(prediction):std::string{};
        state=next;turn();sound::play(sound::Cue::Confirm);
        if(!report.empty()){notice="MACIGNO / "+report;noticeTime=2.;}
    }
}
void Game::fire() {
    if(repairing())preview();
    if(prediction.kind==Hit::Invalid) {
        notice="SCELTA NON DISPONIBILE";noticeTime=1.6;
        return;
    }
    if(challenge.active&&!cpuTurn())recordChallenge();
    phase=Phase::Action;elapsed=0;noticeTime=0;outline=false;
    // Finish the other player's winch during this response. Its drawing
    // never delays the incoming stone or disables the next command.
    const int other=1-state.active;
    if(winch[other]>=0.)rate[other]=std::max(1.,(animation::cycleEnd-winch[other])/duration());
    if(repairing())sound::play(sound::Cue::Confirm);
    else if(stoneShot()){winch[state.active]=0.;rate[state.active]=1.;}
    else if(!aim.move)sound::play(sound::Cue::Launch);
}
void Game::preset(int n) {
    if(n==0) view.set(W*.5,H*.5,.5);
    if(n==1) view=Camera{};
    if(n==2||n==3) {
        auto& u=(landed()?next:state).units[n-2];
        if(u.piece==Piece::Hwangja){
            // Leave room for both the elevated muzzle and the warning when
            // the player requests a close-up during the reply.
            if(incoming()||descending)view.set(u.x,u.y-84,1.8);
            else view.set(u.x,u.y-76,2.4);
            return;
        }
        view.set(u.x,u.y-(u.piece==Piece::Trebuchet?98:55),u.piece==Piece::Trebuchet?1.5:u.piece==Piece::Paladin?2:3);
    }
}
int Game::count() const {
    if(dialog==Dialog::Abandon) return 2;
    if(dialog==Dialog::Pause) return series()?3:4;
    if(phase==Phase::Over&&series()) return swapped?3:2;
    if(phase==Phase::Title) return 6;
    if(phase==Phase::Over&&challenge.active)return 3;
    if(phase==Phase::Over) return 4;
    if(phase==Phase::Setup) return NumRows;
    return 0;
}
void Game::setupOption(int row,int direction) {
    auto cycle=[direction](auto& value,int size){
        using Type=std::remove_reference_t<decltype(value)>;
        value=Type((int(value)+size+direction)%size);
    };
    switch(row){
    case Ada:case Berto:cycle(options.pieces[row],5);break;
    case Terrain:{
        const int fields=int(Field::Saddle)+1;
        int selected=generated?fields:int(options.field);
        cycle(selected,fields+1);
        generated=selected==fields;
        options.field=generated?Field::Ridge:Field(selected);
        break;
    }
    case Deploy:cycle(options.deployment,4);break;
    case Weather:
        if(options.twoWinds) options.reverseWinds=!options.reverseWinds;
        else cycle(options.wind,4);
        break;
    case Intensity:
        if(options.twoWinds) options.layerStrength=1+(options.layerStrength+2+direction)%3;
        else if(options.wind!=duel::Wind::Calm) options.strength=1+(options.strength+2+direction)%3;
        break;
    case Move:options.movement=!options.movement;break;
    case Assist:assisted=!assisted;break;
    case Mode:cycle(format,3);if(practice())controller=Controller::Local;break;
    case Opponent:cycle(controller,3);if(hasComputer()&&practice())format=Format::Duel;break;
    }
    resetField();
}
void Game::prepare(int row) {
    if(swapped&&!series())std::swap(options.pieces[0],options.pieces[1]);
    swapped=false;phase=Phase::Setup;cursor=row;view=Camera{};setupOption(-1,0);
}
void Game::leaveSeries() {
    swapped=false;score={};dialog=Dialog::None;phase=Phase::Title;
    cursor=0;view=Camera{};drag=false;resetField();
}
void Game::choose(int row) {
    sound::play(sound::Cue::Confirm);
    if(challenge.active&&(phase==Phase::Over||dialog==Dialog::Pause)){
        if(dialog==Dialog::Pause&&row==0){dialog=Dialog::None;return;}
        const int action=row-int(dialog==Dialog::Pause);
        if(action==0)startChallenge();
        else leaveChallenge(action==1);
        return;
    }
    if(dialog==Dialog::Abandon) {
        if(row==1) leaveSeries();
        else {dialog=Dialog::None;pauseChoice=0;cursor=0;}
    } else if(dialog==Dialog::Pause) {
        if(row==0) dialog=Dialog::None;
        if(row==1) {fromGuide=dialog;dialog=Dialog::Guide;}
        if(row==2&&series()) {dialog=Dialog::Abandon;pauseChoice=0;return;}
        if(row==2) {dialog=Dialog::None;phase=Phase::Title;cursor=0;view=Camera{};}
        if(row==3) running=false;
    } else if(phase==Phase::Title) {
        switch(row) {
        case 0:players={0,1};options=Settings{};controller=Controller::Local;generated=false;format=Format::Duel;assisted=true;swapped=false;start();break;
        case 1:prepare();break;
        case 2:openCatalog();break;
        case 3:fromGuide=dialog;dialog=Dialog::Guide;break;
        case ChallengesRow:showChallenges(challenge.id);break;
        case 5:running=false;break;
        }
    } else if(phase==Phase::Setup) {
        if(row==Begin) start();
        else if(row==Terrain&&generated) openSeed();
        else if(row==Back) {phase=Phase::Title;cursor=1;}
        else setupOption(row,1);
    } else if(phase==Phase::Over&&series()) {
        if(!swapped) {
            if(row==0) {swapped=true;startLeg();}
            else {dialog=Dialog::Abandon;pauseChoice=0;}
        } else {
            if(row==0) start();
            if(row==1) prepare();
            if(row==2) leaveSeries();
        }
    } else if(phase==Phase::Over) {
        if(row==0) {
            std::swap(options.pieces[0],options.pieces[1]);swapped=!swapped;start();
        }
        if(row==1) start();
        if(row==2) prepare();
        if(row==3) {phase=Phase::Title;view=Camera{};cursor=0;}
    }
}

void Game::aimKey(SDL_Keycode k,int unit) {
    const auto& u=state.units[state.active];
    noticeTime=0;
    if(repairing()||(k==SDLK_M&&u.piece==Piece::Hwangja))return repairKey(k);
    if(k==SDLK_M){
        if(!canMove(state)) {
            notice="MANOVRA NON DISPONIBILE";noticeTime=1.5;
            return;
        }
        if(aim.move) aim=beforeMove;
        else {
            beforeMove=aim;aim.move=true;
            if(u.piece==Piece::Paladin) aim.shot=Shot::Low;
            notice=u.piece==Piece::Napoleon?"MANOVRA AL POSTO DEL TIRO":"IN MANOVRA SOLO TIRO NORMALE";
            noticeTime=1.7;
        }
    } else if(movedOnly()) return;
    else if(k==SDLK_UP||k==SDLK_DOWN) aim.angle=std::clamp(aim.angle+(k==SDLK_UP?unit:-unit),0,85);
    else if(k==SDLK_RIGHT||k==SDLK_LEFT) aim.power=std::clamp(aim.power+(k==SDLK_RIGHT?unit:-unit),1,100);
    else if(k==SDLK_TAB) {
        for(int i=1;i<=7;++i) {
            const Shot choice=Shot((int(aim.shot)+i)%7);
            if(!available(state,choice,aim.move)) continue;
            if(choice==aim.shot) {
                notice=u.piece==Piece::Trebuchet?
                       (!u.charge?"MACIGNO ESAURITO":"MANCA IL TURNO DI ARRIVO"):aim.move?"IN MANOVRA SOLO TIRO NORMALE":
                       u.piece==Piece::Paladin?"DOPO IL PESANTE SERVE UN TIRO NORMALE":
                       u.piece==Piece::Napoleon?"GRANATA ESAURITA":"UNICO TIRO DISPONIBILE";
                noticeTime=2.;
            }
            aim.shot=choice;break;
        }
    } else return;
    preview();
}

void Game::key(SDL_Keycode k,bool repeat,bool fast) {
    const bool enter=k==SDLK_RETURN||k==SDLK_KP_ENTER||k==SDLK_SPACE;
    if(repeat&&k!=SDLK_UP&&k!=SDLK_DOWN&&k!=SDLK_LEFT&&k!=SDLK_RIGHT&&
       k!=SDLK_PLUS&&k!=SDLK_EQUALS&&k!=SDLK_MINUS&&k!=SDLK_KP_PLUS&&k!=SDLK_KP_MINUS) return;
    if(k==SDLK_F2){
        muted=!muted;sound::mute(muted);
        if(!muted)sound::play(sound::Cue::Confirm);
        return;
    }
    if(k==SDLK_F3 && ((dialog==Dialog::None&&hasComputer()&&(phase==Phase::Setup||inMatch()))||
                      (dialog==Dialog::Guide&&!guideDetails))){
        cpuDelay=cpuDelay==CpuTime::One?CpuTime::Three:cpuDelay==CpuTime::Three?CpuTime::Manual:CpuTime::One;
        aimTime=0; // Restart only the reading time. Never recompute the decision.
        sound::play(sound::Cue::Confirm);
        return;
    }
    if(dialog==Dialog::Guide) {
        if(k==SDLK_TAB||k==SDLK_LEFT||k==SDLK_RIGHT)guideDetails=!guideDetails;
        if(k==SDLK_F1||k==SDLK_ESCAPE||enter){dialog=fromGuide;guideDetails=false;}
        return;
    }
    if(k==SDLK_F1){fromGuide=dialog;dialog=Dialog::Guide;drag=false;return;}
    if(phase==Phase::Challenges){challengeKey(k,enter);return;}
    if(phase==Phase::Title&&k==SDLK_S){showChallenges(challenge.id);return;}
    if(phase==Phase::Players) {playersKey(k,enter);return;}
    if(phase==Phase::Setup&&(k==SDLK_D||k==SDLK_R)){
        const bool nextCoast=k==SDLK_R;
        if(coast!=nextCoast)sound::play(sound::Cue::Confirm);
        coast=nextCoast;
        return;
    }
    if(phase==Phase::Setup&&k==SDLK_G){
        options.strata=options.strata==Strata::Off?Strata::Vein:Strata::Off;
        sound::play(sound::Cue::Confirm);
        resetField();
        return;
    }
    if(phase==Phase::Setup&&k==SDLK_V){
        options.twoWinds=!options.twoWinds;
        sound::play(sound::Cue::Confirm);
        resetField();
        return;
    }
    if(phase==Phase::Setup&&k==SDLK_P){openPlayers(cursor==Berto);return;}
    if(phase==Phase::Catalog) {catalogKey(k,enter);return;}
    if(phase==Phase::Seed) {seedKey(k,enter);return;}
    if(phase==Phase::Setup&&k==SDLK_S){openSeed();return;}
    if((phase==Phase::Setup||phase==Phase::Title)&&k==SDLK_C) {openCatalog();return;}
    if(k==SDLK_ESCAPE) {
        if(dialog==Dialog::Pause||dialog==Dialog::Abandon) {
            dialog=Dialog::None;pauseChoice=0;
            if(phase==Phase::Over)cursor=0;
        }
        else if(phase==Phase::Over&&challenge.active)leaveChallenge(true);
        else if(phase==Phase::Over&&series()) {
            if(swapped)leaveSeries();
            else {dialog=Dialog::Abandon;pauseChoice=0;}
        }
        else if(phase==Phase::Title) running=false;
        else if(inMatch()) {dialog=Dialog::Pause;pauseChoice=0;drag=false;}
        else {phase=Phase::Title;cursor=0;view=Camera{};}
        return;
    }
    if(int rows=count()) {
        int& choice=dialog!=Dialog::None?pauseChoice:cursor;
        if(k==SDLK_UP||k==SDLK_DOWN) choice=(choice+rows+(k==SDLK_UP?-1:1))%rows;
        if(phase==Phase::Setup&&dialog==Dialog::None&&(k==SDLK_LEFT||k==SDLK_RIGHT))
            setupOption(choice,k==SDLK_LEFT?-1:1);
        if(enter) choose(choice);
        return;
    }
    switch(k) {
    case SDLK_H:hud=!hud;return;
    case SDLK_HOME:case SDLK_1:preset(1);return;
    case SDLK_2:preset(2);return;
    case SDLK_3:preset(3);return;
    case SDLK_0:preset(0);return;
    case SDLK_KP_PLUS:case SDLK_PLUS:case SDLK_EQUALS:view.scale(std::exp2(1./6));return;
    case SDLK_KP_MINUS:case SDLK_MINUS:view.scale(std::exp2(-1./6));return;
    }
    if(phase==Phase::Review){
        if(k==SDLK_TAB) outline=!outline;
        if(k==SDLK_R&&practice()){
            if(repairing())aim=beforeMove;
            winch[state.active]=-1.;elapsed=0;phase=Phase::Aim;outline=false;noticeTime=0;preview();return;
        }
        if(enter){
            // Only a confirmed command can be remembered. R and previews
            // never pass this point. A pending shot is completed on landing.
            if(controller==Controller::Corrector&&cpuTurn())memory.confirm(state,aim,prediction);
            if(willFall()){
                state=next;
                next=resolved;
                state.turn=next.turn;
                // The two arrows are always the current turn. LANCIO recalls
                // the older pair on the incoming stone, even with two in play.
                if(options.twoWinds){
                    state.wind=next.wind;
                    state.upperWind=next.upperWind;
                }else state.wind=state.upperWind=state.pending[state.active].wind;
                prediction=next.falling;
                aim=state.units[state.active].aim;
                aim.shot=Shot::Delayed;aim.move=false;
                descending=true;elapsed=0.;phase=Phase::Action;outline=false;
                sound::play(sound::Cue::Confirm);
            }else accept();
        }
    } else if(phase==Phase::Aim&&cpuTurn()) {
        if(cpuDelay==CpuTime::Manual&&(k==SDLK_RETURN||k==SDLK_KP_ENTER)) fire();
    } else if(phase==Phase::Aim) {
        if(enter) fire();
        else aimKey(k,fast?5:1);
    }
}

void Game::tap(float x,float y) {
    if(x<0||x>=Width||y<0||y>=Height) return;
    if(dialog==Dialog::Guide) {
        if(!guideDetails&&x>=166&&x<794&&y>=CpuGuideY-3&&y<CpuGuideY+17) key(SDLK_F3);
        else key(x<480?SDLK_TAB:SDLK_RETURN);
        return;
    }
    if(phase==Phase::Challenges){challengeTap(x,y);return;}
    if(phase==Phase::Players) {playersTap(x,y);return;}
    if(phase==Phase::Catalog) {catalogTap(x,y);return;}
    if(phase==Phase::Seed) {seedTap(x,y);return;}
    if(count()) {
        const bool setup=phase==Phase::Setup;
        if(setup&&hasComputer()&&CpuSetup.contains(x,y)){key(SDLK_F3);return;}
        if(setup&&x>=BadgeX+BadgeStep&&x<BadgeX+BadgeStep+BadgeW&&y>=WindButtonY&&y<WindButtonY+WindButtonH){
            key(SDLK_G);return;
        }
        if(setup&&x>=BadgeX&&x<BadgeX+BadgeW&&y>=WindButtonY&&y<WindButtonY+WindButtonH){
            key(SDLK_V);return;
        }
        if(setup&&y>=LandscapeY&&y<LandscapeY+LandscapeH){
            for(int i=0;i<2;++i){
                const int left=BadgeX+i*BadgeStep;
                if(x>=left&&x<left+BadgeW){key(i?SDLK_R:SDLK_D);return;}
            }
        }
        if(setup&&y>=BadgeY&&y<BadgeY+BadgeH)
            for(int i=0;i<2;++i)if(x>=BadgeX+i*BadgeStep&&x<BadgeX+i*BadgeStep+BadgeW){
                openPlayers(i);return;
            }
        if(setup&&x>=449&&x<557&&y>=11&&y<37){openSeed();return;}
        if(setup&&x>=563&&x<724&&y>=11&&y<37){openCatalog();return;}
        int top=challenge.active?ChallengeButtonsY:dialog==Dialog::Abandon?ConfirmButtonsY:dialog==Dialog::Pause?PauseButtonsY:
                setup?SetupY:phase==Phase::Over?(series()?SeriesButtonsY:213):TitleY;
        int step=setup?SetupStep:36;
        if(y>=top && x>=(setup?236:310)&&x<(setup?724:650)) {
            int row=int(y-top)/step;
            if(row<count()){
                if(setup&&row<Begin){
                    cursor=row;
                    if(row==Terrain&&generated&&x>438&&x<690){openSeed();return;}
                    setupOption(row,x<480?-1:1);
                } else choose(row);
            }
        }
        return;
    }
    if(hud&&y>=465) {
        if(phase==Phase::Review) key(x<380?SDLK_TAB:practice()&&x<650?SDLK_R:SDLK_RETURN);
        else if(phase==Phase::Aim) {
            if(cpuTurn()){
                if(CpuClock.contains(x,y))key(SDLK_F3);
                else if(cpuDelay==CpuTime::Manual&&CpuGo.contains(x,y))key(SDLK_RETURN);
                return;
            }
            if(x<176) key(x<88?SDLK_DOWN:SDLK_UP);
            else if(x<347) key(x<262?SDLK_LEFT:SDLK_RIGHT);
            else if(x<561) key(SDLK_TAB);
            else if(x<758) key(SDLK_M);
            else key(SDLK_SPACE);
        }
        return;
    }
    if(hud&&x>=408&&x<=552&&y<64) {key(SDLK_F1);return;}
    drag=true;mouseX=x;mouseY=y;
}

void Game::event(const SDL_Event& ev) {
    const bool click=ev.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&ev.button.button==SDL_BUTTON_LEFT;
    const bool press=ev.type==SDL_EVENT_KEY_DOWN&&!ev.key.repeat;
    const auto previousDelay=cpuDelay;
    const bool challengeActive=challenge.active;
    const bool selecting=phase==Phase::Players||phase==Phase::Challenges;
    const bool reviewing=phase==Phase::Review&&dialog==Dialog::None;
    const bool aiming=phase==Phase::Aim&&dialog==Dialog::None;
    const int oldTurn=state.turn;
    Handoff input;
    if(click||press) {
        input={ev.common.timestamp?ev.common.timestamp:SDL_GetTicksNS(),
               click?0:ev.key.key,click?ev.button.x:0,click?ev.button.y:0,true};
        // Debounce confirmation across screen changes, including the character picker.
        // Another key, a different button location or an aim change works
        // immediately, even in the same event batch.
        if(handoff.active&&input.when>=handoff.when&&input.key==handoff.key) {
            const auto dt=input.when-handoff.when;
            const bool near=std::abs(input.x-handoff.x)<=8&&std::abs(input.y-handoff.y)<=8;
            if(near&&(dt<250000000ULL||(click&&ev.button.clicks>1&&dt<500000000ULL))) {
                handoff.when=input.when;
                return;
            }
        }
        handoff.active=false;
    }
    switch(ev.type) {
    case SDL_EVENT_QUIT:running=false;break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if(ev.button.button==SDL_BUTTON_LEFT) {
            if(series()&&ev.button.clicks>1&&(phase==Phase::Over||dialog==Dialog::Abandon))break;
            tap(ev.button.x,ev.button.y);
        }
        else if(inMatch()&&dialog==Dialog::None) {drag=true;mouseX=ev.button.x;mouseY=ev.button.y;}
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_MOUSE_BUTTON_UP:drag=false;break;
    case SDL_EVENT_MOUSE_MOTION:
        if(drag&&inMatch()&&dialog==Dialog::None) view.pan(mouseX-ev.motion.x,mouseY-ev.motion.y);
        mouseX=ev.motion.x;mouseY=ev.motion.y;
        break;
    case SDL_EVENT_MOUSE_WHEEL:
        if((phase==Phase::Catalog||phase==Phase::Players||phase==Phase::Challenges)&&dialog==Dialog::None&&ev.wheel.y!=0)
            key((ev.wheel.y>0)^(ev.wheel.direction==SDL_MOUSEWHEEL_FLIPPED)?SDLK_LEFT:SDLK_RIGHT);
        if(inMatch()&&dialog==Dialog::None&&ev.wheel.mouse_x>=0&&ev.wheel.mouse_x<Width&&
           ev.wheel.mouse_y>=0&&ev.wheel.mouse_y<Height)
            view.scale(std::exp2(ev.wheel.y*(ev.wheel.direction==SDL_MOUSEWHEEL_FLIPPED?-1.:1.)/6.),
                       ev.wheel.mouse_x,ev.wheel.mouse_y);
        break;
    case SDL_EVENT_KEY_DOWN:key(ev.key.key,ev.key.repeat,ev.key.mod&SDL_KMOD_SHIFT);break;
    }
    // Cover a new leg, rematch or resumed game as well as a normal
    // change of turn. Retrying in practice stays on the same turn.
    const bool enteredAim=!aiming&&phase==Phase::Aim&&dialog==Dialog::None&&
                          (!reviewing||state.turn!=oldTurn);
    const bool selectionChanged=challengeActive!=challenge.active||selecting!=(phase==Phase::Players||phase==Phase::Challenges);
    const bool manualGo=aiming&&cpuTurn()&&phase==Phase::Action;
    if(input.active&&(enteredAim||manualGo||(click&&previousDelay!=cpuDelay)||
                      (reviewing&&phase==Phase::Over)||selectionChanged)) handoff=input;
}
void Game::step(double dt,const bool* keys) {
    if(dialog!=Dialog::None) return;
    if(keys&&inMatch()){
        const double pace=(keys[SDL_SCANCODE_LSHIFT]?950:390)*dt;
        const int dx=keys[SDL_SCANCODE_D]-keys[SDL_SCANCODE_A];
        const int dy=keys[SDL_SCANCODE_S]-keys[SDL_SCANCODE_W];
        if(dx||dy) view.pan(dx*pace,dy*pace);
    }
    if(inMatch())for(int i=0;i<2;++i)if(winch[i]>=0.) {
        winch[i]+=dt*rate[i];
        if(winch[i]>=animation::cycleEnd)winch[i]=-1.;
    }
    noticeTime=std::max(0.,noticeTime-dt);
    double previous=elapsed;
    elapsed+=dt;
    if(phase==Phase::Aim&&cpuTurn()&&cpuDelay!=CpuTime::Manual){
        aimTime+=dt;
        if(aimTime+1.e-9>=(cpuDelay==CpuTime::Three?3.:1.))fire();
    }
    if(phase==Phase::Action){
        if(!descending&&stoneShot()&&previous<launchTime()&&elapsed>=launchTime())sound::play(sound::Cue::Launch);
        if(aim.move&&previous<moveTime()&&elapsed>=moveTime())
            sound::play(movedOnly()?sound::Cue::Confirm:sound::Cue::Launch);
        if(!repairing()&&!movedOnly()&&prediction.kind!=Hit::LeftField&&prediction.kind!=Hit::Launched&&previous<impact()&&elapsed>=impact())
            sound::play(sound::Cue::Strike);
    }
    if(phase==Phase::Action&&elapsed>=duration()){
        if(descending){accept();return;}
        phase=Phase::Review;
        outline=true;
    }
}
}

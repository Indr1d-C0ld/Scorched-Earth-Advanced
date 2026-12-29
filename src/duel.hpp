// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <array>
#include <vector>

// Coordinate mondo in pixel nativi, origine in alto a sinistra.
// I numeri sono unicamente unità ludiche. Nessuna dipendenza da SDL o dal renderer.
namespace duel {
constexpr int W=1920,H=1080;
constexpr int projectileRadius=4;
using Profile=std::array<int,W>; // riga del primo pixel solido per colonna, H se vuota
enum class Piece { Ballista, Napoleon, Paladin };
enum class Shot { Stone, Ball, Shell, Low, High };
enum class Wind { Calm, Left, Right, Gusts };
enum class Field { Ridge, Pass, Summit, Twin, Saddle };
enum class Deployment { Standard, Close, LeftForward, RightForward };
struct Settings {
    std::array<Piece,2> pieces{ Piece::Napoleon, Piece::Paladin };
    Wind wind=Wind::Calm;
    Field field=Field::Ridge;
    bool movement=true;
    int strength=2;
    Deployment deployment=Deployment::Standard;
};
struct Aim {
    int angle=30;  // 0..85, rispetto a orizzonte locale
    int power=70;  // 1..100, scala di gioco
    Shot shot=Shot::Shell;
    bool move=false; // richiesta all'inizio del turno, si conferma insieme al tiro
};
struct Point { double x=0,y=0; };
struct Unit {
    Piece piece=Piece::Napoleon;
    int x=0,y=0;   // origine locale alla base del mezzo
    int pitch=0;   // gradi, positivi se il muso scende verso l’avversario
    int hp=4;
    bool cover=false, moved=false, shell=true, highReady=true;
    Aim aim{}; // memoria individuale, sempre valida al ritorno del turno
};
struct Match {
    Settings options;
    Profile ground{};
    std::array<Unit,2> units;
    int active=0, turn=1, wind=0; // lato 0 sinistra (+x), 1 destra (-x). Vento verso dx se >0
    int winner=-1;               // -1 partita in corso, 0/1 vincitore, 2 pari
};
enum class Hit { Invalid, Moved, Ground, LeftField, Unit };
struct Event {
    Hit kind=Hit::Invalid;
    std::vector<Point> path;     // dal punto di uscita compreso fino al punto di impatto compreso
    Point contact{};           // pixel opaco al primo contatto con un mezzo
    Point marker() const { return kind==Hit::Unit?contact:path.back(); }
    double seconds=0;           // durata del volo visualizzato; campioni equispaziati in tempo
    int target=-1, damage=0;    // lato del bersaglio se colpito, punti realmente persi
    int radius=0;               // raggio visivo dell'effetto all'impatto, in pixel di mondo
};
struct Barrel { int pivotX,pivotY,length; }; // pivot relativo all'appoggio, +x verso l'avversario
// Perni e distanze desunti dagli sprite originali.
constexpr Barrel barrel(Piece p) {
    switch(p){
    case Piece::Ballista: return {7,-47,61};
    case Piece::Napoleon: return {10,-50,62};
    case Piece::Paladin: return {-1,-60,111};
    }
    return {};
}

// Operazioni pure di preparazione, anteprima e risoluzione.
struct ShotStats { int radius,damage; };
ShotStats stats(Shot shot);
Match start(const Settings& options,const Profile& base);
bool available(const Match&,Shot shot,bool move);
bool canMove(const Match&);
int moveTarget(const Match&);  // x nuova piazzola
void settle(Unit&,int side,const Profile& ground);
bool supported(const Unit&,int side,const Profile& ground);
Point pivot(const Unit& unit,int side);
Point muzzle(const Unit& unit,int side,int angle);
Event play(Match& match,Aim command); // modifica atomica, Invalid => lascia tutto invariato
}

// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <array>
#include <vector>

// Coordinate mondo in pixel nativi, origine in alto a sinistra.
// I numeri sono unicamente unità ludiche. Nessuna dipendenza da SDL o dal renderer.
namespace duel {
constexpr int W=1920,H=1080, projectileRadius=4;
using Profile=std::array<int,W>; // riga del primo pixel solido per colonna, H se vuota
enum class Piece { Ballista, Napoleon, Paladin, Trebuchet, Hwangja };
enum class Shot { Stone, Ball, Shell, Low, High, Boulder, Delayed };
enum class Wind { Calm, Left, Right, Gusts };
enum class Field { Ridge, Pass, Summit, Twin, Saddle };
enum class Deployment { Standard, Close, LeftForward, RightForward };
enum class Strata { Off, Vein };
struct Settings {
    std::array<Piece,2> pieces{ Piece::Napoleon, Piece::Paladin };
    Wind wind=Wind::Calm;
    Field field=Field::Ridge;
    bool movement=true;
    int strength=2;
    Deployment deployment=Deployment::Standard;
    // Keep uniform and layered choices independent across V and challenge runs.
    bool twoWinds=false, reverseWinds=false;
    int layerStrength=1;
    Strata strata=Strata::Off;
    unsigned terrainSeed=0;
};
constexpr int WindLine=500;
struct Current {
    int upper,lower;
    constexpr double at(double y) const {
        return y<WindLine?upper:lower;
    }
};
struct Aim {
    int angle=30;  // 0..85, rispetto a orizzonte locale
    int power=70;  // 1..100, scala di gioco
    Shot shot=Shot::Shell;
    bool move=false; // richiesta all'inizio del turno, si conferma insieme al tiro
    int gap=-1; // index of a repair instead of a shot
};
struct Point { double x=0,y=0; };
struct Unit {
    Piece piece=Piece::Napoleon;
    int x=0,y=0;   // origine locale alla base del mezzo
    int pitch=0;   // gradi, positivi se il muso scende verso l’avversario
    int hp=4;
    bool charge=true, cover=false, moved=false, shell=true, highReady=true;
    Aim aim{}; // memoria individuale, sempre valida al ritorno del turno
};
enum class Hit { Invalid, Moved, Ground, LeftField, Unit, Launched, Repaired };
struct Event {
    Hit kind=Hit::Invalid;
    std::vector<Point> path;     // dal punto di uscita compreso fino al punto di impatto compreso
    Point contact{};
    Point marker() const { return (kind==Hit::Ground||kind==Hit::Unit)?contact:path.back(); }
    double seconds=0;           // durata del volo visualizzato; campioni equispaziati in tempo
    int target=-1, damage=0;    // lato del bersaglio se colpito, punti realmente persi
    int layer=-2; // material at the first ground contact, before excavation
    int radius=0;               // raggio visivo dell'effetto all'impatto, in pixel di mondo
};
struct Pending {
    int due=0,wind=0,marked=-1,platform=0;
    int upperWind=0;
    Point top{}, contact{};
    double vx=0.,vy=0.;
    std::size_t sample=0;
};
constexpr int CrestLeft=790, CrestRight=1110, RockDepth=24;
struct Cut {
    int left=0;
    std::vector<int> depth,original;
    bool mixed=false,closed=false;
};
enum class Repair { Forbidden, None, Spent, Last, Closed, Changed, Stone, Occupied, Blocked, Ready };
struct Match {
    std::array<int,CrestRight-CrestLeft+1> crest{},rock{};
    std::vector<Cut> cuts;
    std::array<Pending,2> pending{};
    Event falling{};
    Settings options;
    Profile ground{};
    std::array<Unit,2> units;
    int active=0, turn=1, wind=0; // lato 0 sinistra (+x), 1 destra (-x). Vento verso dx se >0
    // wind remains the lower current, equal to upperWind in ordinary play.
    int upperWind=0;
    int winner=-1;               // -1 partita in corso, 0/1 vincitore, 2 pari
};
// World-space material. The map survives excavation, repair and camera changes.
// -2 = air, -1 = soil, 0..23 = position inside the original rock vein.
inline int material(const Match& m,int x,int y){
    if(m.options.strata==Strata::Off||x<CrestLeft||x>CrestRight)return -1;
    const int depth=y-m.rock[x-CrestLeft];
    return unsigned(depth)<RockDepth?depth:-1;
}
inline int layer(const Match& m,int x,int y){
    return unsigned(x)>=W||unsigned(y)>=H||y<m.ground[x]?-2:material(m,x,y);
}
struct Barrel { int pivotX,pivotY,length; }; // pivot relativo all'appoggio, +x verso l'avversario
// Perni e distanze desunti dagli sprite originali.
constexpr Barrel barrel(Piece p) {
    switch(p){
    case Piece::Hwangja: return {-22,-39,94};
    case Piece::Trebuchet: return {0,-74,0};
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
Repair repairStatus(const Match&,int id);
std::vector<int> choices(const Match&,Repair* why=nullptr);
int moveTarget(const Match&);  // x nuova piazzola
void settle(Unit&,int side,const Profile& ground);
bool supported(const Unit&,int side,const Profile& ground);
Point pivot(const Unit& unit,int side);
Point muzzle(const Unit& unit,int side,int angle);
Event predictFall(const Match&,int owner,bool move,int replyAngle=-1);
// An initial estimate has no reply yet. Once the defender can choose, resolve
// that command on a copy, including cover consumed by a returning shot.
struct Reply {
    Event response,impact;
    bool covered=false,spent=false,cancelled=false;
};
Reply predictReply(const Match& state,int owner,Aim aim);
Event play(Match& match,Aim command,Match* beforeFall=nullptr); // modifica atomica, Invalid => lascia tutto invariato
}

// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace duel {
namespace {

// All motion, including the preview, takes place in the same game pixels.
// These values describe a small arcade landscape, not physical equipment.
struct Flight {
    double speed, drag; // speed per power notch, damping
    int radius, damage;
};
constexpr Flight flight(Shot shot) {
    switch (shot) {
    case Shot::Stone: return {7.7, .14, 29, 2};
    case Shot::Ball:  return {8.6, .05, 24, 2};
    case Shot::Shell: return {8.4, .11, 112, 1};
    case Shot::Low:   return {8.2, .08, 26, 1};
    case Shot::High:  return {9.0, .04, 35, 2};
    }
    return {};
}

constexpr Aim opening(Piece piece) {
    switch (piece) {
    case Piece::Ballista: return {18, 83, Shot::Stone};
    case Piece::Napoleon: return {15, 75, Shot::Shell};
    case Piece::Paladin:  return {9, 92, Shot::Low};
    }
    return {};
}

constexpr int windAt(const Settings& options, int turn) {
    constexpr std::array gusts{0, 0, 7, -4, 6, 2, -8, 3, 0, 5, -6, -2};
    int amount = 0;
    switch (options.wind) {
    case Wind::Calm:  return 0;
    case Wind::Left:  amount = -5; break;
    case Wind::Right: amount = 5; break;
    case Wind::Gusts: amount = gusts[(turn-1) % gusts.size()]; break;
    }
    const int magnitude = (std::abs(amount)*std::clamp(options.strength,1,3)+1)/2;
    return amount < 0 ? -magnitude : magnitude;
}

constexpr int direction(int side) { return side ? -1 : 1; }
constexpr double rad(int degrees) { return degrees * std::numbers::pi / 180.; }

// Hermite segments with flat tangents keep the crests distinct and join the
// original slopes outside the firing platforms. Short-scale rock detail comes
// from the original terrain and is independent of the selected deployment.
void reshape(Profile& ground, const Profile& base, Field field) {
    if (field == Field::Ridge) return;
    if (field == Field::Pass || field == Field::Summit) {
        int lift = field == Field::Pass ? -54 : 86;
        for (int x = W/2 - 150; x <= W/2 + 150; ++x) {
            double d = (x - W/2) / 150.;
            double k = 1.-d*d;
            ground[x] = std::clamp(base[x] - int(std::round(lift*k*k)), 0, H);
        }
        return;
    }

    struct Landmark { int x, rise; };
    using Contour = std::array<Landmark,5>;
    constexpr Contour twins{{{796,0}, {892,129}, {960,21}, {1027,111}, {1124,0}}};
    constexpr Contour saddle{{{796,0}, {886,152}, {991,7}, {1053,39}, {1124,0}}};
    const auto& contour = field == Field::Twin ? twins : saddle;
    const int left = contour.front().x, right = contour.back().x;
    for (std::size_t i=1; i<contour.size(); ++i) {
        auto a = contour[i-1], b = contour[i];
        for (int x=a.x; x<b.x; ++x) {
            const double t = double(x-a.x)/(b.x-a.x);
            const double bed = std::lerp(base[left],base[right],double(x-left)/(right-left));
            const double rise = std::lerp(a.rise,b.rise,t*t*(3.-2.*t));
            const int grain = std::clamp(base[x]-(base[x-6]+base[x+6])/2,-4,4);
            const int edge = std::min(x-left,right-x);
            ground[x] = std::clamp(int(std::round(bed-rise))+std::clamp(grain,-edge,edge),0,H);
        }
    }
}

void settle(Unit& u, const Profile& ground) {
    // Bridge small holes. A unit drops only after losing all support.
    int span = u.piece == Piece::Paladin ? 55 : 18;
    u.y = *std::min_element(ground.begin() + u.x - span, ground.begin() + u.x + span + 1);
}

bool intersects(const Unit& u, int side, Point p) {
    const double forward = direction(side) * (p.x - u.x);
    const double height = u.y - p.y;
    if (height <= 0.) return false;
    switch (u.piece) {
    case Piece::Ballista:
        return (height <= 37 && std::abs(forward) < 33)
            || (height <= 55 && height >= 29 && std::abs(forward) < 47);
    case Piece::Napoleon:
        return (height <= 18 && forward >= -63 && forward <= 11)
            || ((forward-9)*(forward-9) + (height-28)*(height-28) <= 29*29);
    case Piece::Paladin:
        return (height <= 42 && forward >= -101 && forward <= 63)
            || (height <= 70 && forward >= -90 && forward <= 13);
    }
    return false;
}

void excavate(Match& m, Point p, int radius) {
    int center = int(p.x);
    for (int x = std::max(0,center-radius); x <= std::min(W-1,center+radius); ++x) {
        double arc = std::sqrt(radius*radius - (x-center)*(x-center));
        int bottom = std::min(H-1, int(p.y + .68*arc));
        m.ground[x] = std::max(m.ground[x], bottom);
    }
    for (auto& u : m.units) settle(u, m.ground);
}

bool collide(Match& m, Event& e, Point p, Flight f) {
    if (p.x < 0 || p.x >= W || p.y < 0 || p.y >= H) {
        e.kind = Hit::LeftField;
        return true;
    }
    if (p.y >= m.ground[int(p.x)]) {
        e.kind = Hit::Ground;
        e.radius = f.radius;
        excavate(m, p, f.radius);
        return true;
    }
    for (int side : {0, 1}) {
        auto& target = m.units[side];
        if (!intersects(target, side, p)) continue;
        e.kind = Hit::Unit;
        e.target = side;
        e.damage = std::min(target.hp, f.damage - int(target.cover));
        target.hp -= e.damage;
        target.cover = false;
        e.radius = 36;
        return true;
    }
    return false;
}

Event shoot(Match& m, Aim aim) {
    constexpr double dt = 1./120;
    constexpr double fall = 540.;
    const Flight f = flight(aim.shot);
    const auto& u = m.units[m.active];
    Point p = muzzle(u, m.active, aim.angle);
    const double speed = aim.power * f.speed;
    double vx = direction(m.active) * speed * std::cos(rad(aim.angle));
    double vy = -speed * std::sin(rad(aim.angle));

    Event e;
    e.path.reserve(256);
    e.path.push_back(p);
    if (collide(m, e, p, f)) return e;
    // Keep samples uniformly spaced for the animator. Probe the intervening
    // segment at sub-pixel intervals so narrow ridges cannot be skipped.
    for (;;) {
        const double ax = 18. * m.wind - f.drag*vx;
        const double ay = fall - f.drag*vy;
        const double dx = dt*(vx + ax*.5*dt);
        const double dy = dt*(vy + ay*.5*dt);
        const int probes = 1 + int(2*std::max(std::abs(dx), std::abs(dy)));
        for (int i = 1; i <= probes; ++i) {
            double t = double(i) / probes;
            Point q{p.x + t*dx, p.y + t*dy};
            if (collide(m, e, q, f)) {
                e.path.push_back(q);
                e.seconds += dt*t;
                return e;
            }
        }
        p.x += dx;
        p.y += dy;
        vx += ax*dt;
        vy += ay*dt;
        e.path.push_back(p);
        e.seconds += dt;
    }
}

void endTurn(Match& m) {
    int left = m.units[0].hp, right = m.units[1].hp;
    if (left == 0 || right == 0 || m.turn >= 12) {
        m.winner = left == right ? 2 : left > right ? 0 : 1;
    } else {
        m.active ^= 1;
        m.wind = windAt(m.options, ++m.turn);
    }
}

} // namespace

Match start(const Settings& options, const Profile& base) {
    Match m;
    m.options = options;
    m.ground = base;
    m.wind = windAt(options, 1);
    reshape(m.ground,base,options.field);
    for (int side : {0, 1}) {
        Unit& u = m.units[side];
        u.piece = options.pieces[side];
        const auto forward = side ? Deployment::RightForward : Deployment::LeftForward;
        const bool closer = options.deployment == Deployment::Close || options.deployment == forward;
        u.x = (side ? 1280 : 620) + direction(side)*(closer ? 34 : 0);
        u.aim = opening(u.piece);
        u.cover = u.piece == Piece::Ballista;
        u.shell = u.piece == Piece::Napoleon;
        settle(u, m.ground);
    }
    return m;
}

bool canMove(const Match& m) {
    const Unit& u = m.units[m.active];
    return m.winner < 0 && m.options.movement && !u.moved && u.piece != Piece::Ballista;
}

int moveTarget(const Match& m) {
    return m.units[m.active].x + direction(m.active)*60;
}

bool available(const Match& m, Shot shot, bool move) {
    if (m.winner >= 0 || (move && !canMove(m))) return false;
    const auto& u = m.units[m.active];
    switch (u.piece) {
    case Piece::Ballista: return shot == Shot::Stone;
    case Piece::Napoleon: return !move && (shot == Shot::Ball || (shot == Shot::Shell && u.shell));
    case Piece::Paladin:  return shot == Shot::Low || (shot == Shot::High && !move && u.highReady);
    }
    return false;
}

Point muzzle(const Unit& u, int side, int angle) {
    const Barrel b = barrel(u.piece);
    return {u.x + direction(side)*(b.pivotX + b.length*std::cos(rad(angle))),
            u.y + b.pivotY - b.length*std::sin(rad(angle))};
}

Event play(Match& m, Aim aim) {
    if (m.winner >= 0 || (aim.move && !canMove(m))) return {};
    Unit& u = m.units[m.active];
    const bool moveOnly = aim.move && u.piece == Piece::Napoleon;
    if (!moveOnly && (aim.angle < 0 || aim.angle > 85 || aim.power < 1 ||
        aim.power > 100 || !available(m, aim.shot, aim.move))) return {};

    if (aim.move) {
        u.x = moveTarget(m);
        u.cover = u.moved = true;
        settle(u, m.ground);
    }
    Event e;
    if (moveOnly) {
        e.kind = Hit::Moved;
    } else {
        e = shoot(m, aim);
        u.aim = aim;
        u.aim.move = false;
        if (aim.shot == Shot::Shell) {
            u.shell = false;
            u.aim.shot = Shot::Ball;
        }
        if (u.piece == Piece::Paladin) {
            u.highReady = aim.shot != Shot::High;
            if (!u.highReady) u.aim.shot = Shot::Low;
        }
    }
    endTurn(m);
    return e;
}
} // namespace duel

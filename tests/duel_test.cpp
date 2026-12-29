// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace duel;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

bool same(Aim a, Aim b) {
    return a.angle == b.angle && a.power == b.power && a.shot == b.shot && a.move == b.move;
}

bool same(const Match& a, const Match& b) {
    for (int i : {0, 1}) {
        const Unit& u = a.units[i];
        const Unit& v = b.units[i];
        if (u.piece != v.piece || u.x != v.x || u.y != v.y || u.pitch != v.pitch || u.hp != v.hp ||
            u.cover != v.cover || u.moved != v.moved || u.shell != v.shell ||
            u.highReady != v.highReady || !same(u.aim, v.aim)) return false;
    }
    return a.active == b.active && a.turn == b.turn && a.winner == b.winner && a.wind == b.wind
        && a.options.pieces == b.options.pieces && a.options.movement == b.options.movement
        && a.options.field == b.options.field && a.options.wind == b.options.wind
        && a.options.strength == b.options.strength && a.options.deployment == b.options.deployment
        && a.ground == b.ground;
}

void invalid(Match& m, Aim a) {
    const auto old = m;
    check(play(m,a).kind == Hit::Invalid, "unexpectedly valid move");
    check(same(m,old), "illegal command changed the match");
}

void ridge(const Profile& field) {
    Match m = start({},field);
    const Match initial = m;
    invalid(m,{0,0,Shot::Shell});
    invalid(m,{86,10,Shot::Ball});
    invalid(m,{10,101,Shot::Shell});
    invalid(m,{-1,60,Shot::Ball});
    invalid(m,{10,50,Shot::High});
    auto e = play(m,m.units[0].aim);
    check(e.kind == Hit::Ground && e.path.back().x > 900 && e.path.back().x < 1000,
          "opening shell missed ridge");
    check(!m.units[0].shell && m.units[0].aim.shot == Shot::Ball, "shell not spent");
    check(m.ground[960] > field[960] && m.units[1].hp == 4, "failed to open gap");

    auto closed = m;
    closed.ground = field;
    auto reply = m.units[1].aim;
    reply.move = true;
    check(play(closed,reply).kind == Hit::Ground, "low shot crossed original ridge");
    auto solid = initial;
    auto ball = solid.units[0].aim;
    ball.shot = Shot::Ball;
    play(solid,ball);
    check(play(solid,reply).kind == Hit::Ground, "solid ball opened gap as wide as shell");

    auto gust = initial;
    gust.options.wind = Wind::Gusts;
    play(gust, gust.units[0].aim);
    play(gust,reply);
    const Profile crater = m.ground;
    invalid(m,{24,60,Shot::High,true});
    const int destination = moveTarget(m);
    e = play(m,reply);
    check(e.target == 0 && e.damage == 1 && m.units[1].x == destination &&
          m.units[1].moved && m.units[1].cover && m.ground == crater, "Paladin response");
    invalid(m,initial.units[0].aim);
    // At 18 the gust now catches the actual turret. Raise the test
    // shot until the wind carries it safely beyond the silhouette.
    const Aim follow{22,88,Shot::Ball};
    auto blown = play(gust,follow);
    check(blown.kind == Hit::Ground && blown.path.back().x > gust.units[1].x &&
          gust.units[1].cover && gust.units[1].hp == 4, "gust should preserve cover");
    e = play(m,follow);
    check(e.target == 1 && e.damage == 1 && !m.units[1].cover && m.units[1].hp == 3,
          "cover should remove exactly one damage point");
    invalid(m,reply);
    const Aim high{24,60,Shot::High};
    check(play(m,high).damage == 2 && !m.units[1].highReady, "high shot cooldown");
    check(same(m.units[0].aim,follow), "lost personal settings");
    check(play(m,follow).damage == 2, "spent cover reduced later damage");
    invalid(m,high);
    reply.move = false;
    check(play(m,reply).damage == 1 && m.winner == 1 && m.turn == 6, "six-turn ending");
    check(m.units[0].hp == 0 && m.units[1].hp == 1 && m.ground == crater, "unexpected match state");
    invalid(m,reply);
    check(same(initial,start({},field)), "restart did not restore original match");
}

void supports() {
    for(auto piece:{Piece::Ballista,Piece::Napoleon,Piece::Paladin}) {
        int reference=0;
        for(int side:{0,1}) {
            Profile pit;
            pit.fill(694);
            Unit u;
            u.x=side?1280:620;
            u.piece=piece;
            const int sign=side?-1:1;
            for(int i=-3;i<110;++i)pit[u.x-side+i*sign]=724;
            settle(u,side,pit);
            check(supported(u,side,pit)&&u.pitch>0&&u.y>694,"asymmetric support");
            if(side)check(u.pitch==reference,"unmirrored support");
            reference=u.pitch;
            const auto tip=muzzle(u,side,0);
            const auto mount=pivot(u,side);
            check(mount.y==tip.y&&std::abs(sign*(tip.x-mount.x)-barrel(piece).length)<1e-6,
                  "aim must stay relative to horizon");
            std::fill(pit.begin()+u.x-120,pit.begin()+u.x+120,750);
            settle(u,side,pit);
            check(u.pitch==0&&u.y==750&&supported(u,side,pit),"large crater");
            --u.y;
            check(!supported(u,side,pit),"floating unit");
            u.y+=2;
            check(!supported(u,side,pit),"buried unit");
        }
    }
}

void movementAndBorders(const Profile& field) {
    auto m = start({},field);
    auto move = m.units[0].aim;
    move.move = true;
    const auto x = moveTarget(m);
    auto e = play(m,move);
    check(e.kind == Hit::Moved && e.path.empty() && m.units[0].x == x &&
          m.units[0].shell && m.units[0].cover, "Napoleon move spent ammunition");
    play(m, m.units[1].aim);
    invalid(m,move);

    Settings options;
    options.pieces = {Piece::Paladin, Piece::Ballista};
    options.movement = false;
    m = start(options,field);
    invalid(m,{8,82,Shot::Low,true});
    check(m.units[1].cover && !canMove(m), "stationary match setup");
    e = play(m,{85,100,Shot::High});
    check(e.kind == Hit::LeftField && e.path.back().y < 0 && m.ground == field, "top boundary");
    check(!canMove(m), "ballista cannot move");
    invalid(m,{30,60,Shot::Stone,true});
    check(play(m,{80,70,Shot::Stone}).kind != Hit::Invalid, "ballista cannot throw");

    options.pieces = {Piece::Ballista,Piece::Ballista};
    m = start(options,field);
    for (int i=0; i<12; ++i) {
        auto miss = play(m,{0,25,Shot::Stone});
        check(miss.kind == Hit::Ground, "short stone should dig");
    }
    check(m.turn == 12 && m.winner == 2, "twelve-turn draw");
    invalid(m,m.units[0].aim);

    Profile flat{};
    flat.fill(694);
    options.pieces = {Piece::Paladin,Piece::Paladin};
    m = start(options,flat);
    for (int side : {0,1}) {
        e = play(m,{42,100,Shot::High});
        check(e.kind == Hit::LeftField && (side ? e.path.back().x < 0 : e.path.back().x >= W),
              "lateral boundary");
    }
    Profile spike = flat;
    spike[962] = 100;
    m = start(options,spike);
    e = play(m,m.units[0].aim);
    check(e.kind == Hit::Ground && int(e.path.back().x) == 962 && m.ground[962] > spike[962],
          "missed single-column obstacle");
}

constexpr std::array terrains{Field::Ridge,Field::Pass,Field::Summit,Field::Twin,Field::Saddle};
constexpr std::array deployments{Deployment::Standard, Deployment::Close,
                                 Deployment::LeftForward, Deployment::RightForward};

// Test playability on the game board only, without modifying the live match.
bool hasRoute(const Match& m) {
    const auto piece = m.units[m.active].piece;
    const Shot shot = piece == Piece::Napoleon ? Shot::Ball :
                      piece == Piece::Ballista ? Shot::Stone : Shot::Low;
    for (int angle : {33,38,28,43,23,48,18,53,13,58,63,68,73}) {
        for (int power=100; power>=34; power-=3) {
            auto trial = m;
            auto e = play(trial,{angle,power,shot});
            if (e.target == 1-m.active) return true;
        }
    }
    return false;
}

void routes(const Profile& field) {
    int total=0;
    for (auto terrain : terrains)
    for (auto deployment : deployments)
    for (auto a : {Piece::Ballista,Piece::Napoleon,Piece::Paladin})
    for (auto b : {Piece::Ballista,Piece::Napoleon,Piece::Paladin}) {
        auto m = start({{a,b},Wind::Calm,terrain,true,2,deployment},field);
        for (int side : {0,1}) {
            m.active = side;
            auto& u = m.units[side];
            bool forward = deployment == Deployment::Close ||
                           deployment == (side ? Deployment::RightForward : Deployment::LeftForward);
            int x = (side ? 1280 : 620) + (forward ? (side ? -34 : 34) : 0);
            check(u.x == x && u.y == 694, "wrong initial deployment");
            auto moved = m;
            if (canMove(moved)) {
                Aim step = u.aim;
                step.move = true;
                if (u.piece == Piece::Paladin) step.shot = Shot::Low;
                auto result = play(moved,step);
                check(result.kind != Hit::Invalid && moved.units[side].x == moveTarget(m) &&
                      moved.units[side].moved && moved.units[side].y == 694, "move off platform");
            }
            // Both the three fixed wind strengths and the two extreme gusts.
            for (int wind : {-12,-8,-5,-3,0,3,5,8,12}) {
                m.wind = wind;
                if (!hasRoute(m)) {
                    std::cerr << "No route for field " << int(terrain) << ", deployment "
                              << int(deployment) << ", pair " << int(a) << '/' << int(b)
                              << ", side " << side << ", wind " << wind << '\n';
                    throw std::runtime_error("unreachable opponent");
                }
                ++total;
            }
        }
    }
    std::cout << total << " field, deployment, pair, side and wind checks passed\n";
}

void matrix(const Profile& field) {
    int count = 0;
    for (auto a : {Piece::Ballista,Piece::Napoleon,Piece::Paladin})
    for (auto b : {Piece::Ballista,Piece::Napoleon,Piece::Paladin})
    for (auto terrain : terrains)
    for (auto deployment : deployments)
    for (auto wind : {Wind::Calm,Wind::Left,Wind::Right,Wind::Gusts})
    for (int strength : {1,2,3})
    for (bool moves : {true,false}) {
        const Settings settings{{a,b},wind,terrain,moves,strength,deployment};
        auto m = start(settings,field);
        auto replay = start(settings,field);
        if (terrain == Field::Pass) check(m.ground[960] > field[960], "pass not lowered");
        if (terrain == Field::Summit) check(m.ground[960] < field[960], "summit not raised");
        if (terrain == Field::Twin)
            check(m.ground[892]+75 < m.ground[960] && m.ground[1027]+75 < m.ground[960],
                  "twin peaks indistinct");
        if (terrain == Field::Saddle)
            check(m.ground[886]+120 < m.ground[991] && m.ground[1053]+20 < m.ground[991],
                  "side saddle indistinct");
        const int steady = strength == 1 ? 3 : strength == 2 ? 5 : 8;
        int n = 0;
        while (m.winner < 0) {
            check(++n <= 12, "turn limit exceeded");
            check(m.active == (n-1)%2 && m.turn == n, "incorrect turn switch");
            if (wind == Wind::Left) check(m.wind == -steady,"left wind strength");
            if (wind == Wind::Right) check(m.wind == steady,"right wind strength");
            if (wind == Wind::Calm) check(m.wind == 0,"calm must ignore strength");
            if (wind == Wind::Gusts && n == 3)
                check(m.wind == (strength == 1 ? 4 : strength == 2 ? 7 : 11),"gust strength");
            Aim command = m.units[m.active].aim;
            check(!command.move && available(m,command.shot,false), "stale aim");
            const auto prior = m.ground;
            auto p = play(m,command);
            auto q = play(replay,command);
            check(p.kind != Hit::Invalid && !p.path.empty() && p.seconds >= 0 && p.seconds < 5,
                  "missing or unbounded path");
            check(same(m,replay) && p.kind == q.kind && p.seconds == q.seconds &&
                  p.path.size() == q.path.size(), "state diverged on replay");
            for (std::size_t k=0; k<p.path.size(); ++k)
                check(p.path[k].x == q.path[k].x && p.path[k].y == q.path[k].y, "path diverged");
            for (int x=0; x<W; ++x)
                check(m.ground[x] >= prior[x] && m.ground[x] <= H, "terrain grew or escaped");
            // The centre may sit in a hollow of the silhouette, e.g. behind
            // a wheel. Check all occupied columns and require actual contact.
            for (int side : {0,1}) {
                const auto& u=m.units[side];
                check(u.hp >= 0 && u.hp <= 4 && supported(u,side,m.ground), "unsupported unit");
            }
        }
        check(m.winner >= 0 && m.winner <= 2, "invalid winner");
        ++count;
    }
    std::cout << count << " match configurations and identical replays passed\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc != 2) throw std::runtime_error("Expected a text file with 1920 height values");
    std::ifstream input(argv[1]);
    duel::Profile p{};
    for (auto& v:p)
        check(bool(input >> v) && v >= 0 && v <= duel::H, "bad height profile");
    supports();
    ridge(p);
    movementAndBorders(p);
    routes(p);
    matrix(p);
    return 0;
} catch (const std::exception& e) {
    std::cerr << "Duel test failed: " << e.what() << '\n';
    return 1;
}

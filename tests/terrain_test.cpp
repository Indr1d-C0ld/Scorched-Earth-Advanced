// SPDX-License-Identifier: GPL-3.0-only
#include "terrain.hpp"
#include "bot.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {
using namespace duel;
constexpr std::array samples{111111u,792021u,162950u,317450u};
constexpr std::array deployments{Deployment::Standard, Deployment::Close,
                                 Deployment::LeftForward, Deployment::RightForward};
constexpr std::array pieces{Piece::Ballista,Piece::Napoleon,Piece::Paladin};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

// This bound is independently tested against all generated profiles. If a
// trajectory reaches its target above this skyline it also clears any lower
// skyline with the same platforms, origin, motion and target position.
Profile upperBound(const Profile& valley) {
    Profile top = valley;
    for (int x=790; x<=1110; ++x)
        top[x] = 694 - std::clamp(2*(std::min(x-790,1110-x)-9),8,168);
    return top;
}

bool passes(const Match& m) {
    auto u = m.units[m.active];
    const Shot shot = u.piece == Piece::Napoleon ? Shot::Ball :
                      u.piece == Piece::Ballista ? Shot::Stone : Shot::Low;
    for (int angle : {33,38,28,43,23,48,18,53,13,58,63,68,73}) {
        for (int power=100; power>=34; power-=3) {
            auto trial = m;
            auto e = play(trial,{angle,power,shot});
            if (e.target == 1-m.active) return true;
        }
    }
    return false;
}

void limits(const Profile& top) {
    int count = 0;
    for (auto a : pieces)
    for (auto b : pieces)
    for (auto deployment : deployments)
    for (bool leftMoved : {true,false})
    for (bool rightMoved : {true,false}) {
        if ((leftMoved && a==Piece::Ballista) || (rightMoved && b==Piece::Ballista)) continue;
        auto m = start({{a,b},Wind::Calm,Field::Ridge,true,2,deployment},top);
        for (int side : {0,1}) {
            m.active = side;
            auto& u = m.units[side];
            if (side ? rightMoved : leftMoved) {
                check(canMove(m),"invalid manoeuvre scenario");
                u.x = moveTarget(m);
                u.moved = true;
            }
            const int span = u.piece==Piece::Paladin ? 55 : 18;
            for (int x=u.x-span; x<=u.x+span; ++x)
                check(top[x] == u.y && u.y == 694,"unsupported platform");
            for (int angle=0; angle<=85; ++angle) {
                auto p = muzzle(u,side,angle);
                check(p.y < top[int(p.x)],"blocked muzzle at spawn");
            }
        }
        for (int side : {0,1}) {
            m.active=side;
            for (int wind=-12; wind<=12; ++wind) {
                m.wind=wind;
                check(passes(m),"unreachable target at upper bound");
                ++count;
            }
        }
    }
    std::cout << count << " reachability checks on the bounding skyline passed\n";
}

// Compact fingerprints avoid keeping millions of full profiles resident.
std::uint64_t fingerprint(const Profile& p) {
    std::uint64_t result = 0;
    for (int x=790; x<=1110; ++x)
        result = result * 65537u + std::uint64_t(p[x]);
    return result;
}

void seeds(const Profile& valley, const Profile& top, bool full) {
    check(terrainCode(0) == "000000" && terrainCode(9) == "000009" &&
          terrainCode(999999) == "999999" && terrainCode(1000000) == "000000","bad seed display");
    std::array<Profile,5> fixed{};
    for (int i=0; i<5; ++i) {
        Settings s;
        s.field=Field(i);
        fixed[i]=start(s,valley).ground;
    }
    check(fixed[0]==valley,"631 changed");
    const unsigned n = full ? terrainSeedCount : 2048;
    std::vector<std::uint64_t> ids;
    ids.reserve(n);
    int low=H, high=0, step=0;
    for (unsigned i=0; i<n; ++i) {
        const unsigned seed = full ? i : unsigned(std::uint64_t(i)*999999/(n-1));
        auto p = generateTerrain(valley,seed);
        if (!full || i%1000==0) {
            check(p==generateTerrain(valley,seed+terrainSeedCount),"unexpected seed wrap");
            check(p==generateTerrain(valley,seed),"seed not repeatable");
        }
        check(std::equal(p.begin(),p.begin()+790,valley.begin()) &&
              std::equal(p.begin()+1111,p.end(),valley.begin()+1111),"platform or valley edge changed");
        int peak=0;
        for (int x=790; x<=1110; ++x) {
            check(p[x] >= top[x] && p[x] <= 694,"profile above bound or below valley floor");
            peak=std::max(peak,694-p[x]);
            step=std::max(step,std::abs(p[x]-p[x-1]));
        }
        low=std::min(low,peak);
        high=std::max(high,peak);
        for (auto& f:fixed)
            check(!std::equal(p.begin()+790,p.begin()+1111,f.begin()+790),"generated a fixed field");
        ids.push_back(fingerprint(p));
    }
    std::sort(ids.begin(),ids.end());
    check(std::adjacent_find(ids.begin(),ids.end()) == ids.end(),"duplicate profile fingerprint");
    check(low<45 && high>145,"insufficient range of altitudes");
    check(step<=9,"excessively steep slope");
    std::cout << n << " distinct profiles, peaks " << low << ".." << high
              << " above platforms, maximum step " << step << " pixels\n";
    for (int i=0;i<5;++i) {
        Settings s;
        s.field=Field(i);
        check(fixed[i]==start(s,valley).ground,"fixed field changed after generation");
    }
}

bool same(Aim a, Aim b) {
    return a.angle==b.angle && a.power==b.power && a.move==b.move && a.shot==b.shot;
}

void repeatPlay(const Profile& valley) {
    int games=0, turns=0;
    for (auto seed : samples)
    for (auto a : pieces)
    for (auto b : pieces)
    for (auto deployment : deployments) {
        Settings options{{a,b},Wind::Gusts,Field::Ridge,true,3,deployment};
        auto field=generateTerrain(valley,seed);
        const auto initial=start(options,field);
        auto m=initial;
        auto replay=start(options,generateTerrain(valley,seed));
        int n=0;
        while (m.winner<0) {
            check(++n<=12,"unbounded match");
            auto cmd = chooseBot(m);
            check(same(cmd,chooseBot(replay)),"bot not repeatable");
            const auto outcome = play(m,cmd);
            const auto outcome2 = play(replay,cmd);
            check(outcome.kind!=Hit::Invalid && outcome.kind==outcome2.kind &&
                  outcome.damage==outcome2.damage && outcome.path.size()==outcome2.path.size(),
                  "irreproducible shot");
            for (std::size_t k=0;k<outcome.path.size();++k) {
                check(outcome.path[k].x==outcome2.path[k].x && outcome.path[k].y==outcome2.path[k].y,
                      "path changed under replay");
            }
            check(m.ground==replay.ground && m.winner==replay.winner && m.active==replay.active,
                  "world desynchronised");
            ++turns;
        }
        check(initial.ground==generateTerrain(valley,seed),"training snapshot changed");
        std::swap(options.pieces[0],options.pieces[1]);
        auto rematch=start(options,generateTerrain(valley,seed));
        check(rematch.ground==initial.ground && rematch.units[0].piece==b &&
              rematch.units[1].piece==a,"rematch changed field or sides");
        ++games;
    }
    std::cout << games << " full bot matches replayed, " << turns << " moves, side swap preserved\n";
}
} // namespace

int main(int argc, char** argv) try {
    const bool full = argc==3 && std::string_view(argv[2])=="--full";
    if (argc!=2 && !full) throw std::runtime_error("Expected a height profile, then optional --full");
    duel::Profile p{};
    std::ifstream input(argv[1]);
    for (int& v:p)
        check(bool(input>>v) && v>=0 && v<=duel::H,"invalid height profile");
    const auto top=upperBound(p);
    seeds(p,top,full);
    limits(top);
    repeatPlay(p);
    return 0;
} catch (const std::exception& e) {
    std::cerr << "Terrain test failed: " << e.what() << '\n';
    return 1;
}

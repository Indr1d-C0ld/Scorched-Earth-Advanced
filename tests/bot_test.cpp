// SPDX-License-Identifier: GPL-3.0-only
#include "bot.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace duel;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Stats {
    int games{}, shots{}, hits{}, moved{}, turns{};
    std::array<int,3> results{};
    std::array<int,5> fired{};
    double peak{}, total{};
};

Stats run(const Profile& field, Piece a, Piece b, bool full) {
    Stats stats;
    using Clock = std::chrono::steady_clock;
    for (auto terrain : {Field::Ridge,Field::Pass,Field::Summit,Field::Twin,Field::Saddle})
    for (auto wind : {Wind::Calm,Wind::Left,Wind::Right,Wind::Gusts})
    for (bool moves : {true,false})
    for (int strength : {1,2,3})
    for (auto formation : {Deployment::Standard, Deployment::Close,
                           Deployment::LeftForward, Deployment::RightForward}) {
        // The default CI run rotates the twelve deployment/strength combinations.
        // --full checks every combination at the cost of a longer run.
        const int seed = int(terrain)*8 + int(wind)*2 + int(moves) + int(a)*3 + int(b);
        if (!full && seed%12 != int(formation)*3 + strength-1) continue;
        auto m = start({{a,b},wind,terrain,moves,strength,formation},field);
        int n = 0;
        while (m.winner < 0) {
            check(++n <= 12, "turn limit exceeded");
            auto t0 = Clock::now();
            Aim cmd = chooseBot(m);
            double ms = std::chrono::duration<double,std::milli>(Clock::now()-t0).count();
            stats.peak = std::max(stats.peak,ms);
            stats.total += ms;
            ++stats.turns;
            Aim duplicate = chooseBot(m);
            check(cmd.angle == duplicate.angle && cmd.power == duplicate.power &&
                  cmd.shot == duplicate.shot && cmd.move == duplicate.move, "non-repeatable decision");
            check(!cmd.move || canMove(m), "illegal manoeuvre");
            check(cmd.angle >= 0 && cmd.angle <= 85 && cmd.power >= 1 && cmd.power <= 100,
                  "aim outside game limits");
            const int side = m.active;
            auto e = play(m,cmd);
            check(e.kind != Hit::Invalid, "bot made an illegal decision");
            stats.moved += cmd.move;
            if (e.kind != Hit::Moved) {
                ++stats.shots;
                ++stats.fired[int(cmd.shot)];
            }
            if (e.target == 1-side) ++stats.hits;
        }
        check(m.winner >= 0 && m.winner <= 2, "invalid result");
        ++stats.results[m.winner];
        ++stats.games;
    }
    return stats;
}
} // namespace

int main(int argc, char** argv) try {
    bool full = argc == 3 && std::string_view(argv[2]) == "--full";
    if (argc != 2 && !full) throw std::runtime_error("Expected a height profile, then optional --full");
    std::ifstream input(argv[1]);
    duel::Profile p{};
    for (auto& v:p)
        check(bool(input >> v) && v >= 0 && v <= duel::H, "bad height profile");
    Stats all;
    std::cout << "A/B  matches  W-A  W-B  draw  shots  hits  moves  peak-ms\n";
    for (auto a : {Piece::Ballista,Piece::Napoleon,Piece::Paladin})
    for (auto b : {Piece::Ballista,Piece::Napoleon,Piece::Paladin}) {
        const auto st = run(p,a,b,full);
        check(st.games == (full ? 480 : 40) && st.shots > st.hits && st.hits > 0, "missing outcome variety");
        std::cout << int(a) << '/' << int(b) << "  " << st.games;
        for (int i=0; i<3; ++i) {
            std::cout << "  " << st.results[i];
            all.results[i] += st.results[i];
        }
        std::cout << "  " << st.shots << "  " << st.hits << "  " << st.moved << "  " << st.peak << '\n';
        all.games += st.games; all.shots += st.shots; all.hits += st.hits;
        all.moved += st.moved; all.turns += st.turns;
        all.peak = std::max(all.peak,st.peak); all.total += st.total;
        for (int i=0; i<5; ++i) all.fired[i] += st.fired[i];
    }
    std::cout << "Match results " << all.results[0] << "/" << all.results[1] << "/" << all.results[2]
              << ". " << all.turns << " decisions, " << all.moved << " manoeuvres, "
              << all.hits << "/" << all.shots << " hits, mean " << all.total/all.turns
              << " ms, peak " << all.peak << " ms. Shot counts";
    for (int v:all.fired) {
        check(v > 0,"shot type never chosen");
        std::cout << ' ' << v;
    }
    std::cout << '\n';
    return 0;
} catch (const std::exception& e) {
    std::cerr << "Bot test failed: " << e.what() << '\n';
    return 1;
}

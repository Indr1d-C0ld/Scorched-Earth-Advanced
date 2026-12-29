// SPDX-License-Identifier: GPL-3.0-only
#include "terrain.hpp"

#include <algorithm>
#include <array>
#include <cstdint>

namespace duel {
namespace {
// Fixed integer arithmetic, independent of the C++ standard library's
// random distributions, locale, system clock and game state.
struct Stream {
    std::uint32_t state;
    int between(int low, int high) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return low + int(state % std::uint32_t(high-low+1));
    }
};

constexpr int left = 790, right = 1110, bench = 694;
struct Range { int low,high; };
using Shape = std::array<Range,5>;

// Each shape gives broad limits rather than a fixed profile. The five
// interior control points move independently in height and longitude.
constexpr Shape contours[] = {
    {{{7,22}, {19,36}, {13,27}, {18,40}, {7,21}}},      // open pass
    {{{12,34}, {42,69}, {117,166}, {37,71}, {9,32}}},   // central spire
    {{{22,54}, {98,150}, {7,39}, {81,146}, {19,50}}},   // twin ridges
    {{{22,43}, {122,165}, {30,73}, {7,23}, {12,44}}},   // offset shelter
    {{{13,49}, {74,115}, {86,123}, {73,117}, {26,55}}}, // mesa
    {{{38,57}, {8,26}, {73,106}, {6,25}, {33,63}}}      // three knolls
};

int blend(int a, int b, int offset, int width) {
    // Smoothstep, rounded once at the end of the segment.
    const std::int64_t n = width, x = offset;
    const auto area = n*n*n, weight = x*x*(3*n-2*x);
    return int(((area-weight)*a + weight*b + area/2)/area);
}
} // namespace

std::string terrainCode(std::uint32_t seed) {
    auto digits = std::to_string(seed % terrainSeedCount);
    return std::string(6-digits.size(),'0') + digits;
}

Profile generateTerrain(const Profile& valley, std::uint32_t seed) {
    Stream stream{0x9e3779b9u ^ (seed % terrainSeedCount)};
    const auto& shape = contours[stream.between(0,int(std::size(contours))-1)];
    const bool mirror = stream.between(0,1) != 0;
    std::array<int,7> column{left, 842, 888, 950, 1012, 1058, right};
    std::array<int,7> rise{};
    rise.front() = std::clamp(bench-valley[left],0,8);
    rise.back() = std::clamp(bench-valley[right],0,8);
    for (int i=1;i<=5;++i) {
        const auto band = shape[mirror ? 5-i : i-1];
        column[i] += stream.between(-12,12);
        rise[i] = stream.between(band.low,band.high);
    }

    Profile ground = valley;
    int last = 6, next = 6;
    for (int x=left, i=1; x<=right; ++x) {
        if (x > column[i]) ++i;
        const int arch = blend(rise[i-1],rise[i],x-column[i-1],column[i]-column[i-1]);
        const int position = (x-left)%11;
        if (!position) {
            last = next;
            next = stream.between(0,12);
        }
        const int detail = blend(last,next,position,11)-6 + stream.between(-2,2);
        // Keep level platforms, the extra displacement of both units and
        // their longest barrels clear. The central cap is route-tested.
        const int edge = std::min(x-left,right-x);
        const int limit = std::clamp(2*(edge-9),8,168);
        ground[x] = bench - std::clamp(arch + std::clamp(detail,-edge,edge),0,limit);
    }
    // Clip isolated teeth when two steep slopes and the pixel grain add up.
    // Erode only upwards steps in each direction so the route cap still holds.
    constexpr int maxStep = 9;
    for (int x=left+1; x<=right; ++x)
        ground[x] = std::max(ground[x],ground[x-1]-maxStep);
    for (int x=right-1; x>=left; --x)
        ground[x] = std::max(ground[x],ground[x+1]-maxStep);
    return ground;
}
} // namespace duel

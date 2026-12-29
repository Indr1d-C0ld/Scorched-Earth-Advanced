// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include "duel.hpp"
#include <cstdint>
#include <string>

namespace duel {
inline constexpr std::uint32_t terrainSeedCount = 1'000'000;
inline constexpr unsigned terrainRevision = 1;

// Always use the original valley, never a previously excavated profile.
// Select Field::Ridge when passing this result to start(). The other four
// PC-002 fields still use the original unmodified valley as their input.
Profile generateTerrain(const Profile& valley, std::uint32_t seed);
std::string terrainCode(std::uint32_t seed);
}

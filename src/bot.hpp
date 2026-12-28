// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "duel.hpp"

namespace duel {
// One legal local move in an ongoing match. No external state or timers.
Aim chooseBot(const Match& match);
}

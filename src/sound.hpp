// SPDX-License-Identifier: GPL-3.0-only
#pragma once

namespace sea::sound {

enum class Cue { Confirm, Launch, Strike, Victory };

// Call these on the game thread. Audio is optional, even after a failed init.
bool init();
void play(Cue cue);
void mute(bool on);
void shutdown();

} // namespace sea::sound

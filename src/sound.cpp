// SPDX-License-Identifier: GPL-3.0-only
#include "sound.hpp"

#include <SDL3/SDL.h>

#include <array>
#include <limits>
#include <string>

namespace sea::sound {
namespace {

struct Clip {
    SDL_AudioStream* stream{};
    Uint8* samples{};
    Uint32 length{};
};

constexpr std::array names{"confirm.wav", "launch.wav", "strike.wav", "victory.wav"};
std::array<Clip, names.size()> clips{};
SDL_AudioDeviceID device{};
bool audioStarted{};
bool muted{};

void release(Clip& clip) {
    if (clip.stream) SDL_DestroyAudioStream(clip.stream);
    SDL_free(clip.samples);
    clip = {};
}

bool load(Clip& clip, const std::string& path) {
    SDL_AudioSpec format{};
    if (!SDL_LoadWAV(path.c_str(), &format, &clip.samples, &clip.length)) return false;
    if (clip.length > 0 && clip.length <= std::numeric_limits<int>::max()) {
        clip.stream = SDL_CreateAudioStream(&format, &format);
        if (clip.stream && SDL_BindAudioStream(device, clip.stream)) return true;
    }
    release(clip);
    return false;
}

} // namespace

bool init() {
    if (device) return true;
    const char* base = SDL_GetBasePath();
    if (!base || !SDL_InitSubSystem(SDL_INIT_AUDIO)) return false;
    audioStarted = true;
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (device) {
        const auto dir = std::string(base) + "assets/";
        bool any = false;
        for (std::size_t i = 0; i < clips.size(); ++i)
            if (load(clips[i], dir + names[i])) any = true;
        if (any && SDL_ResumeAudioDevice(device)) return true;
    }
    shutdown();
    return false;
}

void play(Cue cue) {
    const auto index = static_cast<std::size_t>(cue);
    if (muted || index >= clips.size()) return;
    const auto& clip = clips[index];
    if (!clip.stream) return;
    // Let different cues overlap. Repeated selections should not build a queue.
    SDL_ClearAudioStream(clip.stream);
    if (SDL_PutAudioStreamData(clip.stream, clip.samples, static_cast<int>(clip.length)))
        SDL_FlushAudioStream(clip.stream);
}

void mute(bool on) {
    muted = on;
    if (on)
        for (const auto& clip : clips)
            if (clip.stream) SDL_ClearAudioStream(clip.stream);
}

void shutdown() {
    for (auto& clip : clips) release(clip);
    if (device) SDL_CloseAudioDevice(device);
    if (audioStarted) SDL_QuitSubSystem(SDL_INIT_AUDIO);
    device = 0;
    audioStarted = false;
    muted = false;
}

} // namespace sea::sound

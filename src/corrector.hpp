// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "duel.hpp"
#include <optional>

namespace duel {
enum class Intent {
    Ready, Retry, Repeat, More, Less, ChangeArc, HighArc, LowArc,
    Opening, Advance, Shelter, Repair, Delay, Finish, BeforeFall
};
struct Decision {
    Aim aim;
    Intent intent=Intent::Ready;
};

// One notebook per computer. Only accepted shots enter the notebook.
// It owns no reference to the camera, a player portrait or an input draft.
class Corrector {
    struct Entry {
        Aim aim;
        int upper,lower;
        std::array<Unit,2> pieces;
        Profile surface;
        Hit kind=Hit::Invalid;
        int x=0,target=-1;
        std::vector<Point> path;
        void observe(const Event& event);
        bool repeats(const Match&) const;
    };
    std::vector<Entry> previous;
    std::optional<Entry> suspended;
    const Entry* recent(const Match&,Shot) const;
public:
    void reset(){previous.clear();suspended.reset();}
    void confirm(const Match&,Aim,const Event&);
    void land(const Event&);
    Decision choose(const Match&,bool arcade) const;
    std::size_t count() const{return previous.size();}
};
}

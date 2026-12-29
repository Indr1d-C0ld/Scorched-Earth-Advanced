// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "frame.hpp"

namespace sea {
struct Art {
    Palette palette;
    Image sky,soil;
    std::array<Image,3> units,mini,chassis,tubes,front;
    std::array<Image,3> miniChassis,miniTubes,miniFront;
    duel::Profile base{};
    explicit Art(const fs::path& path);
    void land(Frame&,const Camera&,const duel::Profile&,const duel::Profile&) const;
    void preview(Frame&,const duel::Match&) const;
    void piece(Frame&,const Camera&,const duel::Unit&,int side) const;
    void layers(Frame&,const Camera&,const duel::Unit&,int side,int angle,double recoil) const;
    void armed(Frame&,const Camera&,const duel::Unit&,int side,int angle,double recoil=0) const;
};
}

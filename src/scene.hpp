// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "frame.hpp"

namespace sea {
struct Art {
    Palette palette;
    Image sky,soil,coastSky;
    Image atlas,smallAtlas,stone,stoneSmall,trebuchet;
    void machine(Frame&,const Camera&,const duel::Unit&,int side,int pose) const;
    void rock(Frame&,const Camera&,duel::Point) const;
    std::array<Image,5> units,mini,chassis,tubes,front;
    std::array<Image,5> miniChassis,miniTubes,miniFront;
    duel::Profile base{};
    explicit Art(const fs::path& path);
    void land(Frame&,const Camera&,const duel::Profile&,const duel::Profile&,bool coast=false) const;
    void preview(Frame&,const duel::Match&,int x0=240,int y0=41,bool coast=false) const;
    void piece(Frame&,const Camera&,const duel::Unit&,int side) const;
    void layers(Frame&,const Camera&,const duel::Unit&,int side,int angle,double recoil,int ms=0) const;
    void armed(Frame&,const Camera&,const duel::Unit&,int side,int angle,double recoil=0,int ms=0) const;
};
}

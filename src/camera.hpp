// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "duel.hpp"
#include <algorithm>
#include <cmath>

namespace sea {
constexpr int Width = 960, Height = 540;
struct Camera {
    static constexpr double Min=0.5, Max=4.;
    double x=duel::W*.5, y=duel::H*.5, z=1.;

    double left() const { return x-Width*.5/z; }
    double top() const { return y-Height*.5/z; }
    double worldX(double u) const { return left()+u/z; }
    double worldY(double v) const { return top()+v/z; }
    int screenX(double a) const { return int(std::round((a-left())*z)); }
    int screenY(double a) const { return int(std::round((a-top())*z)); }

    void set(double cx,double cy,double zoom) {
        z=std::clamp(zoom,Min,Max);
        const double halfW=Width*.5/z, halfH=Height*.5/z;
        x=std::clamp(cx,halfW,duel::W-halfW);
        y=std::clamp(cy,halfH,duel::H-halfH);
    }
    void pan(double u,double v) { set(x+u/z,y+v/z,z); }
    // Preserve the world point beneath the mouse, unless the viewport reaches an edge.
    void scale(double factor,double u=Width*.5,double v=Height*.5) {
        const double next=std::clamp(z*factor,Min,Max);
        set(worldX(u)+(Width*.5-u)/next,worldY(v)+(Height*.5-v)/next,next);
    }
};
}

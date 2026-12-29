// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cmath>
#include <numbers>
namespace duel {
// The rear of the bronze passes behind the fixed lower rail. Inverse
// rotation uses pixel centres, exactly as for drawing the tilted base.
struct Rail {
    double cs,sn;
    Rail(int side,int pitch,double zoom=1.) {
        const double a=(side?-pitch:pitch)*std::numbers::pi/180.;
        cs=std::cos(a)/zoom;sn=std::sin(a)/zoom;
    }
    bool hides(int dx,int dy) const {
        return cs*(dy+.5)-sn*(dx+.5)>=-14.;
    }
};
}

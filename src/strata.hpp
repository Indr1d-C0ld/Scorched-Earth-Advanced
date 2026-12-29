// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "duel.hpp"
#include <algorithm>
namespace duel {
inline int coverDepth(Strata type,int x,unsigned seed){
    if(type==Strata::Off||x<CrestLeft||x>CrestRight)return -1;
    constexpr int offset[]={0,4,8,12,16,-16,-12,-8,-4};
    constexpr int nodes[]={790,830,850,870,890,910,950,990,1010,1030,1050,1070,1110};
    constexpr int cap[]={8,16,16,8,0,0,8,0,0,8,16,16,8};
    constexpr int last=int(std::size(nodes))-1;
    const int shift=offset[seed%9];
    int a=nodes[0];
    for(int i=1;i<=last;++i){
        const int b=nodes[i]+(i==last?0:shift);
        if(x<=b)return ((b-x)*cap[i-1]+(x-a)*cap[i]+(b-a)/2)/(b-a);
        a=b;
    }
    return -1;
}
// Spend a column's ordinary depth from its current surface. One spare
// point can remove the last rock pixel so no shield becomes permanent.
inline int excavatedRow(const Match& m,int x,int bottom){
    const int top=m.ground[x];
    if(top>=bottom)return top;
    if(m.options.strata==Strata::Off||x<CrestLeft||x>CrestRight)return bottom;
    const int start=m.rock[x-CrestLeft];
    const int first=std::max(top,start);
    const int thick=start+RockDepth-first;
    if(thick<=0||bottom<=first)return bottom;
    const int budget=bottom-first;
    return budget>=2*thick?bottom-thick:first+(budget+1)/2;
}
}

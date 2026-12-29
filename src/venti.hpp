// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "game.hpp"
#include <optional>
namespace sea::proof {
struct Venti {
    int alto,basso;
    bool operator==(const Venti&) const=default;
};
enum class Variante { Spento, Quadrante, Margini };
struct Segnali {
    Variante stile;
    Venti turno;
    bool hud=true;
    std::optional<Venti> memoria={};
    int quota=500;
};
void disegna(Frame&,const Art&,const Game&,Segnali);
void freccia(Frame&,int x,int y,int valore,bool alta,bool bordo);
}

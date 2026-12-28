#include "boschi.hpp"
#include "cielo.hpp"
#include "rocce.hpp"
#include "terra.hpp"
int main(){
  using namespace vga;
  Canvas fondale(W,H,81),terreno;
  cielo::atmosfera(fondale);
  rocce::montagne(fondale);
  boschi::valle(fondale);
  terra::estrai(terreno);
  terreno.save("terreno.png",true);
  fondale.save("fondale.png");
  Canvas scena(960,540);
  Canvas mappa(960,540);
  for(int y=0;y<540;y++)for(int x=0;x<960;x++){
    int X=x+480,Y=y+270;
    scena.at(x,y)=terreno.at(X,Y)?terreno.at(X,Y):fondale.at(X,Y);
    X=x*2;Y=y*2;
    mappa.at(x,y)=terreno.at(X,Y)?terreno.at(X,Y):fondale.at(X,Y);
  }
  scena.save("vista.png");mappa.save("mappa.png");
}

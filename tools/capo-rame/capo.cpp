// SPDX-License-Identifier: GPL-3.0-only
#include "costa.hpp"
int main(){
 using namespace rame;
 Canvas fondale(W,H);
 scena(fondale);
 auto pal=tavolozza();
 for(byte c:fondale.v)if(c==0||c>191)throw std::runtime_error("Indice fuori tavolozza");
 fondale.save("capo-rame.png",false,pal.data());
 for(auto [nome,cx]:std::vector<std::pair<std::string,int>>{{"ovest",0},{"est",960}}){
   Canvas tela(960,540);
   for(int y=0;y<540;y++)for(int x=0;x<960;x++)tela.at(x,y)=fondale.at(x+cx,y+228);
   tela.save(nome+".png",false,pal.data());
 }
}

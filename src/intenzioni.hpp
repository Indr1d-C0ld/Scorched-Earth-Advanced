// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "frame.hpp"
#include "corrector.hpp"
#include <algorithm>
#include <cassert>
#include <string>
#include <string_view>
namespace sea::intento {
inline constexpr const char* modi[]={"LOCALE","CPU CLASSICO","CPU CORRETTORE"};
inline constexpr const char* aiuti[]={"DUE PERSONE SULLO STESSO SCHERMO","USA LA MIRA ABITUALE","CORREGGE LA MIRA DAI PROPRI TIRI"};
inline constexpr const char* azioni[]={
    "PROVO LA MIRA DEL PEZZO","RIPROVO LA MIA MIRA","RIPROVO IL TIRO A SEGNO",
    "AUMENTO LA FORZA","RIDUCO LA FORZA","CAMBIO ARCO SULLA CRESTA",
    "PROVO UN ARCO ALTO","PROVO UN ARCO BASSO","PROVO IL VARCO",
    "AVANZO E TIRO","CERCO RIPARO","PROVO A FERMARE IL MACIGNO",
    "TENTO IL MACIGNO","PROVO A CHIUDERE","TIRO PRIMA DELLA CADUTA"
};
// Each 21 x 21 drawing occupies 42 x 42 native pixels inside the existing footer.
inline constexpr const char* segni[][21]={
  {
    ".....................",
    "....ss....ddddd......",
    "..ss.....dwwllld.....",
    ".s...s..dwwlllmmd....",
    "...ss...dwlllmmmd....",
    "..s.....dllmmmssd....",
    "........dmmmmsssd....",
    ".........dsssssd.....",
    "..........ddddd......",
    ".....................",
    ".....ii..........ii..",
    "......i...ii....ii...",
    "..........ii.........",
    ".ddddddddddddddddddd.",
    ".dyyyyyyydyyyyyyyyyd.",
    ".dgggggggdbggggggggd.",
    ".dbbbbbbbdbbbbbbbbbd.",
    "ddddddddddddddddddddd",
    "dyyyydyyyyyyyydyyyyd.",
    "dggggdbgggggggdbgggd.",
    "dddddddddddddddddddd."
  },
  {
    ".....................",
    ".......iiiii.........",
    ".....iiiiiitt........",
    "....iit....ttt.......",
    "...iit.......tt...i..",
    "..iit.........tt.ii..",
    "..it...........iiiI..",
    "..it.........iiiiiI..",
    ".iit.......iiiiiiiI..",
    ".it.....yy...........",
    ".it....ywwy..........",
    ".it....ywwy..........",
    ".iit....yy...........",
    "..it.............it..",
    "..itt...........iit..",
    "...itt.........iit...",
    "....iit.......iit....",
    ".....iiit...iiit.....",
    "......iiiiiiitt......",
    "........ttttt........",
    "....................."
  },
  {
    ".....................",
    ".......iiiiii........",
    ".....iiiiiittii......",
    "....iit......tii.....",
    "...iit........tii....",
    "..iit..........tii.i.",
    "..it............tiiI.",
    ".iit...........iiiiI.",
    ".it..........iiiiiiI.",
    ".i...................",
    "..........y..........",
    ".........yyg.........",
    "........ywygb........",
    ".......ywygbbd.......",
    "......yyygbbbsd......",
    ".....ymllmbbbssd.....",
    "....lmlmmmsllmssd....",
    "...lllmmmsllmmsssd...",
    "..lllmmssllmmsssssd..",
    ".ddddddddddddddddddd.",
    "....................."
  }
  ,{
    ".....................",
    "....ddddddddddddd....",
    "...dyyyyyyyyyyyyyd...",
    "...dbgggggggggggbd...",
    "....dldddddddddld....",
    "....dliiiiiiitild....",
    ".....dliiiiittld.....",
    "......dliiitild......",
    ".......dlitild.......",
    "........dltld........",
    ".........dtd.........",
    "........dltld........",
    ".......dl.t.ld.......",
    "......dl..t..ld......",
    ".....dl..iii..ld.....",
    "....dl..iiiiit.ld....",
    "....dliiiiiitttld....",
    "...dyyyyyyyyyyyyyd...",
    "...dbgggggggggggbd...",
    "....ddddddddddddd....",
    "....................."
  }
  ,{
    ".....................",
    ".........iii.........",
    ".........iti.........",
    ".........iti.........",
    ".........iti.........",
    ".........iti.........",
    "....iiiiiitiiiiii....",
    "....ittttttttttti....",
    "....tttttitittttt....",
    ".........iti.........",
    ".........iti.........",
    ".........iti.........",
    ".........ttt.........",
    ".....................",
    ".................yyy.",
    ".............yyy.ygg.",
    ".........yyy.ygg.ggb.",
    ".....yyy.ygg.ggb.bbb.",
    ".yyy.ygg.ggb.bbb.bbb.",
    ".bbb.bbb.bbb.bbb.bbb.",
    "....................."
  }
  ,{
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    "....iiiiiiiiiiiii....",
    "....ittttttttttti....",
    "....ttttttttttttt....",
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".yyy.................",
    ".ygg.yyy.............",
    ".ggb.ygg.yyy.........",
    ".bbb.ggb.ygg.yyy.....",
    ".bbb.bbb.ggb.ygg.yyy.",
    ".bbb.bbb.bbb.bbb.bbb.",
    "....................."
  }
  ,{
    ".....................",
    ".........ii..........",
    ".........it..........",
    "......yyyityyy.......",
    ".....yg..it..gy......",
    "....yg...tt...gy.....",
    "...yg..........gy....",
    "...g............g....",
    "...g.....yy.....g....",
    ".iiiiit.ywwy.tiiiiii.",
    ".tttttt.ywwy.ttttttt.",
    "...g.....yy.....g....",
    "...g............g....",
    "...bg..........gb....",
    "....bg...ii...gb.....",
    ".....bg..it..gb......",
    "......gggitggg.......",
    ".........it..........",
    ".........tt..........",
    ".....................",
    "....................."
  }
  ,{
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".....................",
    ".............ii......",
    ".............iti.....",
    ".............itti....",
    ".iiiiiiiiiiiiiiiti...",
    ".iiiiiiiiiiiiiiiiti..",
    ".tttttttttttttttti...",
    ".............itti....",
    ".............iti.....",
    ".............ti......",
    ".....................",
    "...yy............yy..",
    "..yyyg..........yyyg.",
    ".yyygbb........yyygbb",
    "yggbbbbbggggggggbbbbb",
    "bbbbbbbbbbbbbbbbbbbbb",
    "....................."
  }
};
inline void disegna(Frame& f,int x,int y,duel::Intent m,bool sinistra) {
    // Ready, retry, repeat, more, less, change, high, low, opening,
    // advance, shelter, repair, delay, finish, before the fall.
    constexpr int icona[]={6,1,1,4,5,2,2,7,7,7,7,0,3,6,3};
    static_assert(std::size(icona)==std::size(azioni));
    static_assert(std::size(icona)==int(duel::Intent::BeforeFall)+1);
    const int numero=icona[int(m)];
    auto& righe=segni[numero];
    for(int j=0;j<21;++j){
        assert(std::string_view(righe[j]).size()==21);
        for(int i=0;i<21;++i){
            auto c=righe[j][i];if(c=='.')continue;
            Index col=c=='d'?Black:c=='s'?Steel:c=='m'?Lake:c=='l'?Silver:c=='w'?White:
                      c=='y'?Cream:c=='g'?Gold:c=='b'?Copper:c=='i'?Ice:c=='t'?Teal:Surf;
            int k=(numero==2||numero==7)&&!sinistra?20-i:i;
            f.rect(x+2*k,y+2*j,2,2,col);
        }
    }
}
inline void riga(Frame& f,duel::Intent m,bool sinistra,const std::string& nome,const char* mossa,bool plainRepair=false) {
    std::string titolo=nome+"  /  CPU  /  "+mossa;
    std::string testo=plainRepair?"RIPARO LA CRESTA":azioni[int(m)];
    assert(titolo.size()<=60&&testo.size()<=60);
    int x=(960-int(std::max(titolo.size(),testo.size()))*12-60)/2;
    disegna(f,x,477,plainRepair?duel::Intent::Ready:m,sinistra);
    f.text(x+60,478,titolo,Cream);
    f.text(x+60,501,testo,Ivory);
}
}

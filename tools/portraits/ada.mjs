// SPDX-License-Identifier: GPL-3.0-only
// Ada Ferri. Treccia ramata e occhiali di vetro turchese sulla fronte.
import {quadro} from './griglia.mjs';
function lente(g,x,y,dx){
 const {anello:o,p,m,l}=g;
 o(x,y,10,0,'0');o(x,y,9,0,'gfapt');o(x,y,8,0,'igpog');
 o(x,y,7,0,'t');o(x,y,6,0,'dxee2');
 m(x-5,y-4,'  eexxwxx',' exw77xxee','xw77wxeeedd','w77weeedddd','77wxeeeddd','wxeeeddddd','eeeeddddde','eeeddddeex','  ddeeeex','   exxww');
 l(x+3,y-3,x+4,y-2,'w');p(x+4,y,'x');
 m(x-3,y+7,'xwwwxe',' gggg ');
 if(!dx){m(x-11,y-1,'000','7fg','pgo','ttt','000');}
}
export function scheda(s){
 const g=quadro(64,64),{r,m,l,p,poly:q,anello:o}=g;
 // Massa dei capelli, legatura, treccia in controluce
 q('0',8,14,13,6,20,2,27,0,36,0,43,4,50,12,48,38,27,52,15,51,10,46,8,39,9,30,7,23);
 q('b',10,14,15,7,24,2,34,1,42,5,45,19,33,45,18,50,13,46,10,40);
 q('t',11,16,14,10,20,6,25,3,33,2,41,5,36,14,24,19,17,34,13,26);
 q('p',16,10,22,4,30,2,38,4,32,8,24,6,18,13);
 l(21,6,27,3,'a');l(26,4,30,4,'f');l(33,3,38,5,'r');
 l(15,9,10,18,'p');l(11,14,11,20,'g');
 q('t',11,32,16,36,20,46,25,49,19,49,13,43);
 for(let [x,y] of [[15,47],[10,52],[6,57]]){
   m(x-4,y,'   00000','  0btppb0',' 0tpgatb0','0bppotbb0','0ptttbp0','0ttbppt0','0bbpbt0',y===57?'':' 00000');
 }
 // Collo e profilo
 q('0',25,41,39,43,41,55,47,63,16,63,22,55);
 q('o',26,44,37,44,39,55,43,62,24,59);
 q('a',32,46,38,50,39,55,42,59,34,57);
 q('f',33,49,36,51,38,55,37,57,34,55);
 q('0',21,19,44,12,49,17,51,22,49,27,51,30,52,32,57,35,57,37,52,39,53,43,51,45,51,48,48,51,39,52,30,48,21,41);
 q('p',24,19,45,16,49,21,48,27,50,31,55,35,54,37,50,38,51,43,49,47,47,50,40,50,29,46,21,39);
 q('a',28,18,47,18,49,22,48,29,51,32,55,36,49,38,50,44,48,48,41,49,33,44);
 q('f',32,19,48,20,47,24,39,26,36,30,45,29,47,34,51,36,46,38,50,40,49,46,45,48,38,46,34,42,33,39,28,35);
 q('i',36,22,44,20,47,21,44,23,38,24);
 l(37,34,41,33,'i');l(41,36,44,35,'i');
 m(45,34,' gpfifg','gafgfffga','ggagfffgf',' aottpop','  btto','   agf');
 l(41,46,47,46,'i');l(33,41,36,45,'g');
 // Orecchio, ciocche a S e basetta
 m(17,29,'    bttto','  btopgaap',' totpaagfga','booagooapf','tpattttoga','oatoappopa','papoppotp','opagfpao',' tpgaapo','  opgpp','   tto');
 q('b',12,22,24,17,35,16,32,23,27,29,28,34,24,29,21,27,16,28,15,36,12,33);
 q('t',13,24,23,18,31,18,26,24,25,28,22,25,16,27,14,31);
 q('p',15,24,23,19,27,20,23,23,19,23,16,26);
 l(16,26,22,23,'a');l(26,24,29,19,'g');
 m(13,36,'  bpt','  tpo','  oap',' bpt',' tpb','opb','tb');
 l(23,39,26,43,'t');l(21,42,23,46,'o');
 // Cinturino e ponte ribattuto
 q('0',9,15,21,9,30,9,46,8,53,12,50,17,21,15,9,20);
 q('o',10,16,18,11,26,11,20,15,10,19);l(10,16,17,12,'g');
 lente(g,24,13,false);lente(g,46,14,true);
 m(32,11,' 000000','0iffgpp0','0gagapp0','0ptoot0',' 00000');
 m(32,18,'tgfpg','ottpp',' tbb');
 if(s===0){
   m(34,26,'  oottbb00000','  tbb00000bbo','    ppoaaagt');
   m(35,29,'   bb00000000','  0m7770007b','  p67770600b','   af760000','    apptbt');
   m(40,42,'   orrrrhhhr','  tbbvrrrvv','    rrhhhr');
 }else if(s===1){
   m(34,25,'    bbbbb0000','  b00000bbtto','  oottpap');
   m(35,28,'  b000000000',' b07777777700',' b77777007760',' b77777007760','  b67777776b','    oobbboo');
   m(41,41,'   vrrrrrv','  v0000000',' rb7777770',' vb000000b','  trrhhhr');
   m(28,27,'  w',' wx','wx','xe','d');m(54,22,'    f','   f','  g',' g');r(55,28,' ffgg');
 }else{
   m(35,25,'   bbb00000bb','  b00bbtoooot',' otoopp');
   m(35,29,'    bbbb00bb','  b007770000',' ppb67760xb','  aapoobbt');
   m(37,40,'b         ttv',' tvrrrrrrrhhrr','  b0777777770','   v06777760','    vrhhhhb','     trrrt');
   m(53,5,'   i','  ifi',' ifFfi','  ifi','   i');m(57,12,' i','iFi',' i');
 }
 // Collo di pelle, foulard e ribattini dell'aviatrice
 q('0',6,63,14,55,19,49,27,53,37,60,41,56,48,59,54,63);
 q('o',11,63,16,56,21,51,26,55,23,61,24,63);
 q('d',21,51,25,53,37,61,41,57,45,59,51,63,30,63);
 q('e',23,53,28,55,30,59,35,61,30,61);
 l(22,52,27,56,'w');l(24,56,29,60,'x');l(30,58,37,62,'w');
 m(38,59,'  wwxx',' wxeeex','wxeedeeeg','xeedoggggd','dddfpppgexe');
 o(18,59,3,0,'t');o(18,59,2,0,'igap');
 return g;
}

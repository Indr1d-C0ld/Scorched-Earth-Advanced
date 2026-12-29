// SPDX-License-Identifier: GPL-3.0-only
// Griglie da 24 px. La prima colonna include già l'inserto di un pixel di hud.cpp.
import {quadro} from './griglia.mjs';
import {campioni} from './campioni.mjs';
const nora=[
'         0000000',
'       00exwwxed00',
'     00exxedeeexed0',
'    0exedeexxegifed0',
'   0exdeeexedgxegdd0',
'  0xxed3100000tg0d00',
'  0ed03100btpapgfg0',
' 0xed0010tpppoaaag0',
' 0de00b0otoppttttto0',
' 0e0030g0pppggfaapo0',
'0d0210pp0opaafppapa0',
' 00300ot0otopaaaopagf0',
'  0100go00oopppottpo0',
'  0200a00toootpapap0',
'  00b0ig0otooottopa0',
'  0f00go0btoootttto0',
' 0ifa00oobtooppapao0',
' 0mfh0btoobbttoop0',
' 0mihf00ppot00000',
'  0mrf0exftto00',
'  0mff0dexxxed0',
'  00m00a0dwwxee0',
'  03430ag0exdeedd0',
' 0342020ag000xexed0'];
const tito=[
'     00000   0000',
'   00zzhhh00065640',
'  0zhrrhzhrv0006500',
' 0zhvrhhhhrrv0045300',
' 0hrvzhrrrvvvv000430',
'  0rvhrv0fgrrv0006500',
'   000gffapvv004321100',
'     0fgapoov03ifgaot0',
'     0foopag00fgGgaop0',
'      0igggp0fg000aaot0',
'    00iffgfp0ga0653got0',
'   0figgffgp0ap0532apt0',
'  0igzggfc2a0po000oot0',
'  0zhrtfffgc00potttt00',
'   000fgggao0b000000',
'    0fgppaobtbto00  0',
'    0ffffgottto024006',
'     0gfaotott0460005',
'     0pgptbt0033430606',
'      0tbb003442306660',
'    00000044422006500',
'   0350hr04422065040',
'  03220hr022206523440',
' 022110rr0200652322220'];
export function mini(id,s){
 const g=quadro(24,24),{m,r}=g;
 if(id<2)m(0,0,...campioni[id]);
 if(id===0&&s===1){
   m(13,9,'b0000t','077777','0770770','o7777b');
   m(14,15,'vb000','07770','b0rvb','appao');
   m(20,8,'  i',' i','i',' ff');
 }else if(id===0&&s===2){
   m(13,9,'tbbboo','faafff','p007770','apobbb');
   m(13,15,'brrrrr','b07770',' brvb');
   m(20,1,' i','iFi',' i');
 }else if(id===1&&s===1){
   m(5,10,'000000','777777','707776','b7777b');
   m(6,18,'b0767670b',' b00000b','  thhrt');
   m(1,11,'i',' i','ff');
 }else if(id===1&&s===2){
   m(5,11,'fgaaffa','b00000b','appfff');
   m(4,16,'777776777776','666660076666','b0777777770',' b0000000b','  bvhhvvb');
   m(1,2,' i','iFi',' i');
 }
 if(id===2){
   // I dettagli di profilo vengono ripresi sul disegno comune.
   m(0,0,...nora);
   m(11,10,"p   ppaa","agggppagf","ppaoooot","ooppapa","opopapo","oo  ppa","oppaago"," ooopo");
   if(s===0){
     m(12,8,'b0000b','p77700','ooge0a');
     m(15,14,'vvro','rhro');
   }else if(s===1){
     m(12,7,'b00000','p777770','0770770','o7777o');
     m(14,13,'vvvvr','b0077','00000','vhhho');
     m(21,6,' i','i',' ff');
   }else{
     m(12,7,'b0000b','pptoob','077700','poppa');
     m(13,13,'vooorv','b7777b','br77b','oovt');
     m(20,1,' i','iFi',' i');
   }
 }else if(id===3){
   m(0,0,...tito);
   if(s===0){
     m(6,7,'00000b','b0777o','gexop');
     r(5,15,'b0000t');
   }else if(s===1){
     m(6,6,'0000o','fgopb','b0000','ggpbb');
     m(4,14,' b0000','0767670',' b0000');
     m(1,7,'i',' i','ff');
   }else{
     m(6,6,'b000o','ggopp','00777','gbooo');
     m(4,14,'00ttttb','0777770',' b0000','  vhhb');
     m(20,1,' i','iFi',' i');
   }
 }
 return g;
}

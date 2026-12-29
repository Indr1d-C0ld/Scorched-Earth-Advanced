// SPDX-License-Identifier: GPL-3.0-only
// Trabucco. Pose dipinte in due scale, senza interpolazione.
import {quadro} from './griglia.mjs';

function orienta(x,y,fase){const c=Math.cos(fase),s=Math.sin(fase);return [Math.round(x*c-y*s),Math.round(x*s+y*c)];}

export function warwick(fase=0){
 const g=quadro(192,128),{p,r,m,l,poly,b,anello:o}=g;
 g.livello('base');
 // Telaio arretrato e traversa inferiore
 for(let y=53;y<120;y++){
   const d=Math.round((y-53)*.54);
   r(83-d,y,'0lkjii10');r(85+d,y,'0mkji10');
 }
 b(9,113,160,119,'0');b(10,114,159,116,'k');b(10,114,158,114,'m');
 for(let x of [13,43,75,105,143])poly('1',x,114,x+10,114,x+16,121,x+6,121);
 // Argano a ruota, canapo e ruota calcatoria
 for(let i=0;i<3;i++) l(22,99+i,85,56+i,'0g1'[i]);
 const x=23,y=99;
 for(let [aa,cc] of [[17,0],[15,9],[9,15],[0,17],[-9,15],[-15,9]]){
   const [a,c]=orienta(aa,cc,fase);
   for(let j=-1;j<2;j++)l(x-a+(c?j:0),y-c+(c?0:j),x+a+(c?j:0),y+c+(c?0:j),'0l1'[j+1]);
 }
 o(x,y,20,16,'0');o(x,y,19,17,'nmlkj');o(x,y,17,17,'jkklm');
 for(let [aa,cc] of [[18,0],[16,9],[9,16],[0,18],[-9,16],[-16,9]]){
   const [a,c]=orienta(aa,cc,fase);
   for(let s of [-1,1])m(x+s*a-1,y+s*c-1,'751','320','110');
 }
 for(let i=0;i<6;i++)l(13+i,118,22+i,99,'0mlki0'[i]);
 o(x,y,5,0,'0');o(x,y,4,0,'65321');o(x,y,2,0,'sqpji');
 // Slitta con teste delle chiavi e cerchiature
 b(7,118,170,127,'0');b(8,119,169,126,'j');b(8,119,169,119,'n');b(8,120,169,122,'l');
 l(83,120,111,120,'m');l(75,122,89,122,'k');l(92,123,118,123,'i');l(123,125,155,125,'k');
 for(let x of [10,33,83,104,161])m(x,118,'000000','076540','044320','01h310','034210','043320','031110','022110','011110');
 g.livello('fronte');
 // Montanti in controluce con apertura triangolare.
 for(let y=53;y<121;y++){
   const d=Math.round((y-53)*.61);
   const band=(y>=71&&y<=76)||(y>=99&&y<=103);
   r(90-d,y,band?'076543213210':'0nmlklkjii10');r(91+d,y,band?'065434312110':'0nmlklkji110');
 }
 l(82,77,73,92,'m');l(120,89,124,96,'i');l(112,82,117,90,'m');l(68,96,65,101,'k');
 for(let [x,y] of [[83,73],[108,73],[66,101],[125,101]])m(x,y-1,'071','3q0','110');
 // Sella del perno
 b(82,48,110,60,'0');b(83,49,109,58,'k');b(83,49,109,50,'m');b(83,56,109,58,'i');
 for(let x of [84,105])m(x,48,'0000','0750','0530','0210','0640','0320','0210','0420','0310','0210','0110','0000');
 o(96,54,10,0,'0');o(96,54,9,0,'76532');o(96,54,8,0,'32112');o(96,54,6,0,'0');o(96,54,5,0,'tsqpi');o(96,54,3,0,'0');o(96,54,2,0,'75432');
 for(let x of [47,130]){
   poly('0',x-4,125,x+1,112,x+12,112,x+17,125);
   poly('3',x-2,124,x+2,113,x+11,113,x+15,124);
   l(x+2,113,x+11,113,'7');l(x,118,x+12,118,'6');l(x,119,x+12,119,'1');
   for(let a of [x+2,x+8])m(a,115,'710','320','110');
   b(x-4,124,x+16,125,'1');b(x-3,124,x+15,124,'5');
 }
 return g;
}

export function petiteWarwick(fase=0){
 const g=quadro(96,64),{p,r,m,l,poly,b,anello:o}=g;
 g.livello('base');
 for(let y=26;y<59;y++){
   const d=Math.round((y-26)*.55);r(41-d,y,'0kj10');r(43+d,y,'0lki0');
 }
 l(12,48,42,27,'0');l(12,49,42,28,'g');
 for(let [aa,cc] of [[9,0],[6,6],[0,9],[-6,6]]){
   const [a,c]=orienta(aa,cc,fase);
   l(12-a,49-c,12+a,49+c,'0');l(12-a,50-c,12+a,50+c,'l');
 }
 o(12,49,10,8,'0');o(12,49,9,9,'nmlkj');o(12,49,3,0,'0');o(12,49,2,0,'srpj1');
 b(4,58,84,63,'0');b(5,59,83,59,'m');b(5,60,83,60,'l');b(5,61,83,62,'j');
 for(let x of [6,17,42,52,79])m(x,59,'751','320','531','210');
 g.livello('fronte');
 for(let y=26;y<61;y++){
   const d=Math.round((y-26)*.61);
   let s=[36,37,49,50].includes(y)?'065310':'0nmkj0';r(45-d,y,s);r(46+d,y,s);
 }
 b(41,24,55,30,'0');b(42,25,54,29,'j');b(42,25,54,25,'m');
 o(48,27,5,0,'0');o(48,27,4,0,'75432');o(48,27,3,0,'1');o(48,27,2,0,'tsqpi');p(48,27,'1');
 for(let x of [22,65])m(x,56,'  000000 ',' 07554520',' 04h21310','0633534210','031111210','0422323210','0000000000');
 return g;
}

export function cassa(piccola){
 const g=quadro(96,128),{p,r,m,l,poly,b,anello:o}=g;
 if(piccola){
 l(25,41,13,47,'0');l(25,42,14,47,'5');l(25,42,32,47,'2');
 m(12,45,'  0652005420075210','0000000000000000000000','0765554320554455555310',' 04lklkj30lklkjklj210',' 03kjkii30kjkjijjj310','  05mlkl710klkklj310','  03jkkj310jkjkkj210','   0743210421345320','   0000000000000000');
 }else{
 // Cassa del contrappeso con ciottoli, rinforzi e sospensione
 for(let i=0;i<6;i++){
   l(49+i,79,30+i,94,'064321'[i]);l(49+i,79,59+i,94,'053210'[i]);
 }
 for(let [a,c] of [[31,94],[38,92],[45,93],[51,91],[59,93]]){
   o(a,c,4,0,'0');o(a,c,3,0,'75432');
 }
 for(let y=92;y<=113;y++){
   let d=Math.floor((y-92)/4);
   r(24+d,y,'0mjki');b(29+d,y,65-d,y,'imlkj'[y%5]);r(65-d,y,'10');
 }
 for(let x of [30,39,49,58]){b(x,93,x+1,111,'i');l(x+2,93,x+2,110,'m');}
 for(let i=0;i<5;i++){
   l(25+i,92,30+i,112,'07531'[i]);l(62+i,92,57+i,112,'05421'[i]);
 }
 for(let y of [92,108]){
   let d=y===92?0:4;
   for(let i=0;i<5;i++)l(24+d,y+i,66-d,y+i,'06420'[i]);
   for(let x of [27+d,44,63-d])m(x,y+1,'740','310');
 }
 for(let i=0;i<5;i++)l(47+i,79,44+i,111,'07520'[i]);
 m(43,99,' 00000 ','06tsq20','04rpj10','0211110',' 00000 ');
 }
 return g;
}

export function masso(piccola){
 const g=quadro(192,96),{p,r,m,l,poly,b,anello:o}=g;
 if(piccola){
 o(77,34,5,0,'0');o(77,34,4,0,'76532');r(75,31,'87');
 }else{
 o(154,67,10,0,'0');o(154,67,9,0,'76532');
 m(147,60,'   7887','  87  6',' 7   65 6',' 6 65    4','   5    5','  5   4  3',' 54    3  4');
 }
 return g;
}

export function tasca(piccola,vuota){
 const g=quadro(192,96),{p,r,m,l,poly,b,anello:o}=g;
 if(vuota){
   if(piccola){
     m(70,34,'0g0        0g0','0bm00000000lb0',' 0lknmmlllkj0','  0000000000');
   }else{
     poly('0',140,67,149,71,160,71,167,68,164,74,157,76,149,76,142,73);
     l(143,70,150,73,'n');l(150,73,158,73,'m');l(158,73,164,71,'l');
     m(146,74,'lkmlklkklklk','   jkkjij');
     m(140,67,'0hg0','0db0','0g10');m(163,68,'0hd0','0gb0','0d10');
   }
 }else if(piccola){
 m(70,34,'0g0        0g0','0bm00000000lb0',' 0lknmmlllkj0','  0jjkkjiji0','   00000000');
 }else{
 poly('0',140,67,149,71,160,71,167,68,164,76,157,81,149,80,142,75);
 poly('i',142,69,150,73,159,73,165,70,163,75,156,79,149,78,144,74);
 l(143,70,150,73,'n');l(150,73,158,73,'m');l(158,73,164,71,'l');
 m(146,74,'lkmlklkklklk',' jknllkllkj','   jkkjij');
 m(140,67,'0hg0','0db0','0g10');m(163,68,'0hd0','0gb0','0d10');
 }
 return g;
}

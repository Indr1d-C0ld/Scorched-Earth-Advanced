// SPDX-License-Identifier: GPL-3.0-only
// Hwangja Chongtong. Studio a indici di due griglie native originali.
export function bronzo(g,piccolo) {
  g.livello('canna');
  const {p,m}=g;
  const asse=x=>piccolo?23-((x+1)>>2):46-((x+2)>>2);
  const tratto=(a,b,s)=>{for(let x=a;x<=b;x++)for(let j=0;j<s.length;j++)
    p(x,asse(x)-(s.length>>1)+j,s[j]);};
  const lum=(x,y,row)=>{for(const t of row){if(t!==' ')p(x,asse(x)+y,t);x++;}};
  if(piccolo) {
    tratto(7,7,'00000');tratto(8,8,'0gdc210');tratto(9,9,'0hfec3210');
    tratto(10,11,'0hgfedcb210');tratto(12,21,'0ghegfeccb10');
    tratto(22,31,'0ghgeedcb10');tratto(32,41,'0ghefddba10');
    tratto(42,54,'0gheddba0');tratto(55,66,'0ghfddb10');
    for(const x of [24,39,51,61]){
      tratto(x-1,x-1,'0ecfddcb10');tratto(x,x,'0ht8hgfdcb10');
      tratto(x+1,x+1,'0gqmfedcia0');tratto(x+2,x+2,'0ecbcda10');
    }
    lum(14,-2,'8h  5g');lum(14,2,'u3c u');lum(30,-2,'htg');lum(43,1,'uu');lum(54,-2,'h8');
    tratto(67,67,'0g8ngldc10');tratto(68,68,'0hg52u3a10');tratto(69,69,'05100110');
    tratto(70,70,'0300000');
    m(13,8,'    000000','  00htgfd0',' 0he1000a0','0ga0    a0','0e10    b0','0dc0    10',' 1dc0 0gh0','  g0');
    return;
  }
  // Ombra viola, oro brunito in luce radente, sottili isole di patina azzurra.
  tratto(14,14,'0000000');tratto(15,15,'00edcba1000');tratto(16,16,'0hgfedcbba21100');
  tratto(17,17,'0h8gffeedccba321100');tratto(18,19,'0ghhgdfeeddccba332100');
  tratto(20,21,'0ehhgfefeedccbbba232110');tratto(22,28,'0eghhgeffffeedccbaa322110');
  tratto(29,40,'0dghhgfffefeeedccbba23110');tratto(41,54,'0fhggffffeeeddccbba23110');
  tratto(55,76,'0ghhgefffeddcccbbba3110');tratto(77,88,'0ghhgeffeddccbbba3110');
  tratto(89,107,'0fgheffeedccbbaa3210');tratto(108,122,'0ghgffeeccbbba3210');
  tratto(123,135,'0ghgffeeccbbba3210');
  for(const [x,y,t] of [
    [21,-9,'t88thgg'],[26,-8,'ghhhh  ggh'],[29,-7,'gg e'],[39,-8,'gtt8h'],
    [22,-2,'ed  dcc'],[23,-1,'de  ucd c'],[24,0,'ccbuu d ccd'],[21,1,'bcuuuuc dd'],
    [24,2,'u3bbuca  c'],[26,3,'uc 11a u'],[31,4,'cuu'],[38,4,'22ubag'],
    [38,2,'da3b bdc'],[43,1,'cbb'],[33,-3,'ffe d'],[18,4,'314'],
    [44,-5,'hgg'],[53,-8,'hgghht8hgh'],[64,-7,'gggf  hgh'],[70,-8,'tth'],
    [52,-1,'ddc cd  dd'],[55,3,'ba  3uuca'],[59,4,'uuv3c  c'],[68,2,'daau'],
    [86,-7,'ghh8t h'],[93,-6,'dgge'],[88,-2,'dfe e   d'],[89,1,'ccdabcu'],
    [91,2,'  buuu'],[94,3,'u3b1'],[109,-6,'hfhhg'],[116,-5,'8hh'],[112,-1,'ec e'],
    [108,0,'ccdduc'],[110,1,'bbcu'],[115,3,'33a'],[126,-5,'ghhtt'],
    [131,1,'buu'],[132,2,'3u']]) lum(x,y,t);
  // Un'ansa unica, disegnata in negativo contro il cielo.
  m(26,12,
     '             00000   ',
     '          000hgffd0  ',
     '      0000hthgdcc10  ',
     '    00hghttgeda1100  ',
     '  00h8hgefba1000b10  ',
     ' 0ghgedc1000   0c10  ',
     '0gfcb110       0d10  ',
     '0he110         0d10  ',
     '0gda0          0d10  ',
     '0fd10          0e10  ',
     '0dc10          0e10  ',
     '0ec10         0gc10  ',
     '0fdb0         0fc10  ',
     '0gdc0        0gdda0  ',
     '0heg10      0fhgbba0 ',
     ' 0ffc0      1bc1  1  ',
     ' 0deca0              ',
     ' 0eggd0              ',
     '0fhhgda0             ',
     '   dcc1              ');
  // I quattro rilievi hanno spessori diversi e una linea di ombra portata.
  for(const [x,n] of [[48,0],[78,1],[101,2],[122,3]]){
    const taglia=(s)=>s.slice(0,8)+s.slice(8+n*2);
    tratto(x-3,x-3,taglia('0cddfdddcdddccccbbbbaa210'));
    tratto(x-2,x-2,taglia('0fghhfeefffeeddddcccba32110'));
    tratto(x-1,x-1,taglia('0ehht8thghhhggffeeeddcbb43210'));
    tratto(x,x,taglia('0fh88tsnnghggffeeddeedcb53210'));
    tratto(x+1,x+1,taglia('0mhtnggggfffeeeeddcdcbb43210'));
    tratto(x+2,x+2,taglia('0dggfeedddccdcbbbaaa2332110'));
    tratto(x+3,x+3,taglia('0bcdcdbcbbbaaabbaa2211110'));
    tratto(x+4,x+4,taglia('0cdfdeedccbbcbbaa221110'));
  }
  // Bordo della bocca distinto dall'ultimo rilievo.
  tratto(134,134,'0dggfefeecccbba310');
  tratto(135,135,'0gh8hggffedddcbb4310');
  tratto(136,136,'0httngeecbcdcba33210');
  tratto(137,137,'0ggffecbau3332333210');
  tratto(138,138,'0gfdb2110011111110');
  tratto(139,139,'0e310000000000110');
  tratto(140,140,'0c1000000000210');
  tratto(141,141,'010000000030');
}

import {quadro} from './griglia.mjs';

// Ruota a dodici raggi. Il ferro esterno e il bordo del legno ricevono luci distinte.
function ruota(g,x,y) {
  const {p,m,l,r,anello:o}=g;
  const raggi=[[0,21],[10,18],[18,10],[21,0],[18,-10],[10,-18]];
  for(let [dx,dy] of raggi){
    const u=Math.abs(dx)<Math.abs(dy)?1:0,v=u?0:1;
    for(let i=-2;i<=2;i++)l(x-dx+i*u,y-dy+i*v,x+dx+i*u,y+dy+i*v,'0');
    for(let i=-1;i<=1;i++)l(x-dx+i*u,y-dy+i*v,x+dx+i*u,y+dy+i*v,'mlj'[i+1]);
    for(let s of [-1,1]) {
      let a=x+s*dx,b=y+s*dy;
      l(a-2*u,b-2*v,a+2*u,b+2*v,'i');
      l(a-u,b-v,a+u,b+v,'k');
    }
  }
  o(x,y,27,21,'0');o(x,y,26,25,'76321');o(x,y,25,25,'31110');
  o(x,y,24,22,'mlkkj');o(x,y,24,24,'nmlkk');o(x,y,22,22,'kijkm');
  // Chiodi incassati e riflessi sul ferro della ruota.
  for(let [a,b] of [[6,22],[16,16],[22,6]])for(let u of [-1,1])for(let v of [-1,1]){
    p(x+a*u,y+b*v,'i');p(x+a*u-1,y+b*v-1,'n');
  }
  for(let [a,b] of [[-19,-18],[-18,-19],[-20,-17],[-12,-23],[13,-22],[23,-12]])p(x+a,y+b,'8');
  o(x,y,9,0,'0');o(x,y,8,0,'nmlki');o(x,y,6,0,'i');o(x,y,5,0,'65321');o(x,y,4,0,'1');
  m(x-3,y-3,'  770 ',' 87s540',' hhgd20',' gfdc20',' 4db110','  210 ');
}
function napoleon(){
  const g=quadro(144,80),{p,r,m,l,poly,b}=g;
  g.livello("base");
  // Coda, anello di traino e fascia di rinforzo.
  poly('0',2,75,16,75,16,70,23,69,38,61,44,55,49,54,49,46,57,44,60,37,93,26,99,36,95,58,65,57,44,70,28,77,26,79,7,79,7,78,2,78);
  poly('b',14,76,23,74,45,63,61,47,83,40,82,55,65,55,41,70,24,77);
  poly('d',19,74,40,62,46,56,51,55,51,47,59,46,63,38,85,32,89,43,69,54,60,55,38,68,24,74);
  poly('e',23,72,41,62,46,56,50,56,53,48,59,46,64,39,70,37,61,51,47,59);
  l(17,72,38,62,'g');l(38,62,45,55,'g');l(45,55,50,54,'h');l(51,47,57,45,'h');
  l(62,45,40,62,'c');l(32,70,53,59,'b');l(29,70,40,65,'f');l(49,58,61,52,'f');
  m(1,74,'  000000000000000',' 0655555556556530',' 0400011111111210',' 0322233353332110','  000000000000000');
  m(12,69,'   000000000  ','  06777776540 ',' 06abbbbbba20 ',' 06ddefeedc20 ',' 06d1hg1cdc20 ',' 06e15b0dcc20 ',' 06ecbaeecb20 ',' 05dbbbbbba20 ','  03333332210 ','    000000000 ');
  m(48,45,'  000000',' 0786640',' 0511220',' 051240 ',' 052b20 ',' 052c30 ',' 042b20 ',' 042120 ',' 031110 ','  0000  ');
  for(let [x,y] of [[30,70],[45,62],[57,53],[60,47]])m(x,y,'8g2','d40','100');
  g.livello("canna");
  // La canna inclinata è tracciata per fasce discrete.
  const tube=(a,z,colors,off=0)=>{for(let x=a;x<=z;x++) {
    const cy=57-Math.floor((x+1)/3);
    for(let i=0;i<colors.length;i++) p(x,cy-Math.floor(colors.length/2)+i+off,colors[i]);
  }};
  tube(51,59,'0nsljo0');
  tube(53,56,'0stnrpkj0');
  tube(57,62,'0s8rqplkjio00');
  tube(59,73,'0qt8rsrrqqppojj00');
  tube(67,93,'0rts8srqqppojki00');
  tube(88,111,'0st8srqppojki00');
  tube(107,134,'0st8srqpojk00');
  tube(61,62,'0qnsrqpokji100000');
  tube(63,66,'0st8trsqqpoojji00');
  tube(67,69,'0h8tsqpqpooiji100');
  tube(70,71,'0pnsrpplkjojjji00');
  tube(83,84,'0r8t8rrqqpoojii00');
  tube(85,86,'0lmplqqppjjjii000');
  tube(90,91,'0st8rsrpqpooi00');
  tube(92,93,'0plrmppokjjji00');
  tube(110,110,'0ptnsrrqqoj00');tube(111,111,'0kklpkjjiij00');
  tube(128,130,'0s8trrqqppjji00');
  tube(131,132,'0psmrppojji0000');
  tube(133,138,'0rt8trsqqpookji00');
  tube(139,141,'0nttqqpplojii00');
  m(137,4,'  00 ',' 0n00',' 0g10','  0500','  0400','  0200','  0100','  0100','  0i00','  0i0 ','  000 ');
  g.livello("fronte");
  // Orecchione sul fianco.
  m(76,29,'    0000000   ','  0678866660  ',' 065443211220 ',' 07aerqla0120 ',' 06r8tsrlj020 ',' 05lhrrqko020 ',' 05kqqqpi0030 ',' 032kkii00010 ','  0000000000  ');
  ruota(g,89,52);
  return g;
}
function petitNapoleon(){
  const g=quadro(72,40),{p,r,m,l,poly,b,anello:o}=g;
  g.livello("base");
  poly('0',1,37,6,37,7,34,11,34,21,28,24,27,24,23,28,22,30,18,44,12,47,25,31,28,13,38,13,39,1,39);
  poly('c',9,37,21,29,25,28,25,24,35,19,32,26,28,26,13,36);
  l(11,35,24,27,'g');l(13,35,28,26,'e');l(14,36,30,27,'b');
  m(1,34,'      00000','     07ggd0','     0d10b0',' 00000edbc0',' 7555322220',' 0000000000');
  m(23,23,' 0751',' 061e',' 051d',' 051b','  0c ');
  for(let [x,y] of [[16,34],[22,30],[28,25]])m(x,y,'g1','a0');
  g.livello("canna");
  const f=(a,z,s)=>{for(let x=a;x<=z;x++){const y=28-Math.floor((x+1)/3);for(let i=0;i<s.length;i++)p(x,y+i-Math.floor(s.length/2),s[i]);}};
  f(25,28,'0rhj0');f(28,30,'0rtqki0');f(30,45,'0s8rqoji0');
  f(32,33,'0t8snpo00');f(34,34,'0lmrqii00');f(41,42,'0n8shjk00');
  f(45,68,'0s8qpj0');f(46,46,'0lmqoi0');f(55,56,'0t8rki0');f(66,69,'0t8rqoji0');f(70,70,'0t42100');f(71,71,'00000');
  g.livello("fronte");
  const x=45,y=26;
  for(let [u,v] of [[0,10],[5,9],[9,5],[10,0],[9,-5],[5,-9]]) {
    let a=Math.abs(u)>Math.abs(v)?0:1,d=1-a;
    for(let j=-1;j<2;j++) l(x-u+a*j,y-v+d*j,x+u+a*j,y+v+d*j,'0m0'[j+1]);
  }
  o(x,y,13,10,'0');o(x,y,12,11,'mlkkj');o(x,y,12,12,'nmlkl');
  for(let [u,v] of [[8,8],[11,3],[3,11]])for(let a of [-1,1])for(let d of [-1,1])p(x+a*u,y+d*v,'i');
  o(x,y,4,0,'0');o(x,y,3,0,'mlkii');o(x,y,2,0,'1');m(x-1,y-1,'8g2','dc1','310');
  return g;
}
export {napoleon,petitNapoleon};

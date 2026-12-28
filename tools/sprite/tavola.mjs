import {quadro} from './griglia.mjs';
export function confronto(a,b,c,d){
 const g=quadro(1560,754);
 g.b(0,0,g.w-1,g.h-1,'1');
 for(let y of [16,474]){
  const y1=y===16?454:693;
  g.b(14,y,g.w-15,y1,'u');g.b(14,y1+1,g.w-15,y1+5,'a');
  g.l(14,y1,1545,y1,'h');
  for(let x=14;x<1540;x+=16)g.l(x,y1+1,x,y1+4,'6');
 }
 g.incolla(a,38,454-4*a.h,4);g.incolla(b,182,693-4*b.h,4);
 g.incolla(c,652,454-4*c.h,4);g.incolla(d,868,693-4*d.h,4);
 for(let i=0;i<32;i++)g.b(14+i*48,714,58+i*48,741,i+1);
 g.salva('confronto');
}

// Lettere a matrice da cinque per sette, esclusivamente per la tavola tecnica.
const caratteri={
  A:[14,17,17,31,17,17,17],B:[30,17,17,30,17,17,30],C:[15,16,16,16,16,16,15],
  D:[30,17,17,17,17,17,30],E:[31,16,16,30,16,16,31],F:[31,16,16,30,16,16,16],
  G:[15,16,16,23,17,17,15],H:[17,17,17,31,17,17,17],I:[14,4,4,4,4,4,14],
  L:[16,16,16,16,16,16,31],M:[17,27,21,21,17,17,17],N:[17,25,25,21,19,19,17],
  O:[14,17,17,17,17,17,14],P:[30,17,17,30,16,16,16],R:[30,17,17,30,20,18,17],
  S:[15,16,16,14,1,1,30],T:[31,4,4,4,4,4,4],U:[17,17,17,17,17,17,14],
  V:[17,17,17,17,17,10,4],X:[0,17,10,4,10,17,0],' ':[0,0,0,0,0,0,0],
  '0':[14,17,19,21,25,17,14],'1':[4,12,4,4,4,4,14],'2':[14,17,1,6,8,16,31],
  '3':[30,1,1,14,1,1,30],'4':[2,6,10,18,31,2,2],'5':[31,16,16,30,1,1,30],
  '6':[14,16,16,30,17,17,14],'7':[31,1,2,4,8,8,8],'8':[14,17,17,14,17,17,14],
  '9':[14,17,17,15,1,1,14]
};
function dicitura(g,testo,x,y,z,tinta){
  for(const lettera of testo){
    for(let i=0;i<7;i++)for(let j=0;j<5;j++)if(caratteri[lettera][i]&(16>>j)){
      g.b(x+j*z,y+i*z,x+(j+1)*z-1,y+(i+1)*z-1,tinta);
    }
    x+=z*6;
  }
}
export function tavola(righe){
  const g=quadro(1152,1160);
  const {b,l,incolla}=g;
  b(0,0,1151,1159,'0');
  dicitura(g,'SCORCHED',22,18,3,'s');
  dicitura(g,'EARTH ADVANCED',184,18,3,'8');
  dicitura(g,'VGA 8 BIT    32 COLORI    3X',793,22,2,'v');
  let y=58;
  for(const [titolo,grande,piccola] of righe){
    b(16,y,1135,y+31,'1');l(16,y,1135,y,'5');
    dicitura(g,titolo,29,y+9,2,'8');
    for(let [x0,x1,pezzo] of [[16,708,grande],[716,1135,piccola]]) {
      const t=y+32,f=t+3*grande.h+20;
      b(x0,t,x1,f,'u');l(x0,f,x1,f,'g');
      for(let x=x0;x<x1-4;x+=12) l(x,f+1,x,(x-x0)%60?f+3:f+7,'4');
      incolla(pezzo,Math.floor((x0+x1-3*pezzo.w)/2),f-pezzo.h*3,3);
      let dic=pezzo.w+' X '+pezzo.h;
      dicitura(g,dic,x1-dic.length*12-16,y+9,2,'s');
    }
    y+=32+3*grande.h+20+20;
  }
  b(14,1088,1135,1119,'3');for(let i=0;i<32;i++)b(16+i*35,1090,48+i*35,1117,i+1);
  dicitura(g,'DUELLO',22,1130,2,'v');dicitura(g,'PANORAMICA',722,1130,2,'v');
  g.salva('tavola');
}

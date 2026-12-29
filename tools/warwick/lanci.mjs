// SPDX-License-Identifier: GPL-3.0-only
import {quadro} from './griglia.mjs';
import {pose,stacco,inizio,inTasca} from './movimento.mjs';
import {warwick,petiteWarwick,cassa,tasca,masso} from './parti.mjs';

import {fase,argano,guida,posizione,impronta} from './ricarica.mjs';

const rad=a=>a*Math.PI/180;
const polar=([x,y],a,d)=>[x+Math.round(d*Math.cos(rad(a))),y+Math.round(d*Math.sin(rad(a)))];
const somma=([x,y],[u,v])=>[x+u,y+v];

// Campionamento inverso ad indici interi, senza tinte intermedie.
function ruota(g,src,[x0,y0],[x1,y1],ang,raggio,taglio=Infinity){
 const c=Math.cos(rad(ang)),s=Math.sin(rad(ang));
 for(let y=-raggio;y<=raggio;y++)for(let x=-raggio;x<=raggio;x++){
  const u=x0+Math.round(c*x+s*y),v=y0+Math.round(c*y-s*x);
  if(u>=0&&u<src.w&&v>=0&&v<src.h){
   const t=src.pix[v*src.w+u];
   if(t&&y+y1<taglio)g.p(x+x1,y+y1,t);
  }
 }
}

// Ridisegno della trave ad ogni angolo, con faccia in luce rivolta a sinistra.
function braccio(g,perno,asse,ang,piccola){
 const d=piccola?2:1, [x0,y0]=perno;
 const c=Math.cos(rad(ang)),s=Math.sin(rad(ang));
 const punta=polar(perno,ang,80/d);
 for(let y=-92/d;y<=92/d;y++)for(let x=-92/d;x<=92/d;x++){
   const u=Math.round((x*c+y*s)*d);
   if(u< -26||u>82)continue;
   const v=Math.round((y*c-x*s)*(c-.48*s>0?1:-1));
   const ferro=[-25,-15,11,34,59,70,78].some(a=>u>=a&&u<a+(piccola?5:3));
   const legno=piccola?
     (u<15?'0nmlki0':u<59?'0nmk0':'0m0'):
     (u<15?'0nmmlkkjji110':u<40?'0nmlkkjii10':u<70?'0nmlkji10':'0nmlki0');
   const fascia=piccola?
     (u<15?'0753210':u<59?'07520':'060'):
     (u<15?'0764532221310':u<40?'07643421210':u<70?'075421210':'0753210');
   const i=v+(legno.length>>1);
   if(i>=0&&i<legno.length){
     let tinta=ferro?fascia[i]:legno[i];
     if(!piccola&&!ferro&&((v===-2&&u>16&&u<30)||(v===1&&u>46&&u<56)))tinta=v>0?'j':'m';
     g.p(x+x0,y+y0,tinta);
   }
 }
 const end=polar(punta,ang-6,9/d);
 for(let i=piccola?-1:-2;i<=1;i++){
   g.l(...polar(punta,ang+90,i),...polar(end,ang+90,i),piccola?'071'[i+1]:'0751'[i+2]);
 }
 const o=g.anello;
 if(piccola){o(...asse,3,0,'0');o(...asse,2,0,'75qj1');}
 else {o(...asse,5,0,'0');o(...asse,4,0,'76532');o(...asse,2,0,'rqpji');}
}

function fune(g,da,a,piccola,tinta){
 const ang=Math.atan2(a[1]-da[1],a[0]-da[0])*180/Math.PI;
 for(let i=piccola?0:-1;i<=1;i++){
  const delta=polar([0,0],ang+90,i);
  g.l(...somma(da,delta),...somma(a,delta),i===0?tinta:i<0?'0':'1');
 }
}

export function sequenza(piccola=false){
 const d=piccola?2:1;
 const w=352/d,h=240/d,perno=[176/d,166/d],origine=[80/d,112/d];
 const telaio=piccola?petiteWarwick():warwick();
 const fisso=(nome,tela=telaio)=>{
  const g=quadro(w,h);
  g.incolla({pix:tela.livelli.get(nome),w:telaio.w,h:telaio.h},...origine);
  return g;
 };
 const base=fisso('base'),fronte=fisso('fronte');
 const peso=cassa(piccola),pietra=masso(piccola),cuoio=[tasca(piccola,false),tasca(piccola,true)];
 const ancoraM=piccola?[77,34]:[154,67],ancoraC=piccola?[25,40]:[50,81];
 const fotogrammi=pose.map(([stato,durata,a,b,c,piega],id)=>{
   const asse=polar(perno,a,-22/d);
   const punta=polar(perno,a,80/d);
   const centro=polar(punta,b,63/d);
   const r=id-inizio;
   const libera=id>=stacco&&id<inTasca;
   const sganciata=id>=stacco&&r<10;
   const centroMasso=id<stacco?centro:posizione(r,d,centro);
   const apertura=Math.max(0,Math.min(1,(r-25)/10,(52-r)/6));
   const ang=(b-90-piega)*(1-.94*apertura);
   const delta=polar([0,0],ang,12/d);
   const a1=somma(centro,delta);
   const a2=somma(centro,delta.map(i=>-i));
   let parti={};
   function piano(nome){return parti[nome]=quadro(w,h);}
   const rotazione=fase(r);
   parti.base=rotazione?fisso('base',piccola?petiteWarwick(rotazione):warwick(rotazione)):base;
   argano(piano('argano'),r,piccola,punta,perno);
   guida(piano('guida'),r,piccola);
   ruota(piano('cassa'),peso,ancoraC,asse,c,Math.ceil(44/d));
   braccio(piano('braccio'),perno,asse,a,piccola);
   const corda=piano('fionda');
   fune(corda,punta,a1,piccola,'h');
   if(sganciata){
     // Il capo sganciato prima si apre quindi ricade oltre la tasca.
     const calata=r>=0?[90,100,119,145,178,205,232,252,268,277][r]:[59,48,35,20,7,0,10,24,36,53,70,89,101,110,107,96,84,75,71,73,79,87,94,96,94,90][id-stacco];
     const fine=polar(a2,calata,(52+Math.max(0,r)*1.3)/d);
     const ansa=polar(a2,calata-20+Math.max(0,r)*2,(28+Math.max(0,r)*.45)/d);
     fune(corda,a2,ansa,piccola,'g');
     fune(corda,ansa,fine,piccola,'g');
     corda.anello(...fine,piccola?1:2,1,'gdi');
   }else fune(corda,punta,a2,piccola,'g');
   const sasso=piano('masso');
   if(centroMasso){
     ruota(sasso,pietra,ancoraM,centroMasso,0,Math.ceil(11/d),r>=30?Math.ceil(225/d):Infinity);
     impronta(sasso,r,piccola,centroMasso);
   }
   ruota(piano('tasca'),cuoio[+libera],ancoraM,centro,ang,Math.ceil(20/d));
   const completo=quadro(w,h);
   for(const g of [...Object.values(parti),fronte])completo.incolla(g,0,0);
   return {id,durata,stato,asse,punta,centro,centroMasso,completo,parti};
 });
 return {w,h,perno,origine,base,fronte,fotogrammi,pietra,ancoraM};
}

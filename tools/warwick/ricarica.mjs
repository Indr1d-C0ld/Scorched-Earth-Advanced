// SPDX-License-Identifier: GPL-3.0-only
// Argano, chiave mobile, montacarichi e guida di legno per il masso di ricambio.
const rnd=Math.round;
const int=(x,a,b)=>Math.max(a,Math.min(x,b));
const fra=(r,a,b)=>int((r-a)/(b-a),0,1);
const punto=([x,y],[u,v],k)=>[rnd(x+(u-x)*k),rnd(y+(v-y)*k)];
const sulCerchio=([x,y],a,d)=>[x+rnd(d*Math.cos(a)),y+rnd(d*Math.sin(a))];

export function fase(r){
 if(r<1||r>38)return 0;
 // La ruota compie mezzo giro, con avvio e arresto graduali.
 const t=r/39;
 return Math.PI*(t-Math.sin(2*Math.PI*t)/(2*Math.PI));
}

export function argano(g,r,piccola,punta,perno){
 if(r<=0||r>=44)return;
 const d=piccola?2:1,hub=piccola?[52,105]:[103,211];
 const a=fase(r);
 const aggancio=punto(perno,punta,.76);
 const fattore=Math.min(fra(r,1,10),1-fra(r,37,44));
 const testa=punto(hub,aggancio,fattore);
 const {anello:o,p,m,l}=g;
 // Il canapo in recupero porta legature in canapa e un gancio di ferro.
 if(fattore>0){
   const dx=testa[0]-hub[0],dy=testa[1]-hub[1];
   const dist=Math.max(1,Math.hypot(dx,dy));
   const passo=(i,v=0)=>[hub[0]+rnd((i*dx-v*dy)/dist),hub[1]+rnd((i*dy+v*dx)/dist)];
   for(let j=piccola?0:-1;j<=1;j++){
     l(...passo(0,j),...passo(dist,j),j===0?'m':'0');
   }
   for(let i=dist;i>0;i-=piccola?6:11){
     p(...passo(i),'s');
     if(!piccola){p(...passo(i-1),'n');p(...passo(i,1),'k');}
   }
   o(...testa,piccola?2:4,0,'0');o(...testa,piccola?1:3,0,'76532');
   if(!piccola)o(...testa,1,0,'10');
 }
 // Sotto la fune scorre il rocchetto. Un legaccio rosso rende visibile il moto.
 o(...hub,piccola?3:6,0,'0');o(...hub,piccola?2:5,0,'nmlkj');
 o(...hub,piccola?1:3,0,'1');
 if(!piccola)o(...hub,2,0,'sqpji');
 const tag=sulCerchio(hub,a-Math.PI/2,piccola?9:18);
 if(r<39){
   if(piccola)m(tag[0]-1,tag[1]-1,'0s0','rqj','0o0');
   else m(tag[0]-3,tag[1]-3,'  000  ',' 0nsr0 ','0sqppj0','0nrooi0',' 0poi0 ','  000  ');
 }
}

// Prima posizione dietro il bordo della slitta, poi salita e rotolamento.
export function posizione(r,d,centro){
 if(r<30)return null;
 if(r>=47)return centro;
 const [x,y]=[
   [238,232],[238,228],[238,223],[238,217],[238,211],[238,205],
   [238,200],[238,196],[238,194],[237,194],[234,195],[228,196],
   [220,198],[210,200],[198,203],[185,205],[174,207]
 ][r-30];
 return [rnd(x/d),rnd(y/d)];
}

export function guida(g,r,piccola){
 if(r<27||r>=55)return;
 const d=piccola?2:1;
 const {l,b,anello:o,m}=g;
 const c=x=>rnd(x/d);
 const h=Math.min(fra(r,31,38),1-fra(r,47,54));
 const t=Math.min(fra(r,27,30),1-fra(r,51,55));
 const destra=c(238),su=c(224-20*h);
 const bordo=c(225);
 // Sportello. Le ante si separano ai lati del montacarichi.
 b(c(219),bordo,c(249),bordo+c(4),'0');
 for(let i=0;i<=(piccola?1:3);i++){
   const colore=piccola?'61'[i]:'7521'[i];
   l(c(219),bordo+i,c(231-10*t),bordo+i,colore);
   l(c(249-5+10*(t-1)),bordo+i,c(249),bordo+i,colore);
 }
 if(h<=0)return;
 // Puntelli incrociati e sponda retrattile del piano inclinato.
 for(let i=0;i<=(piccola?1:3);i++){
   l(c(227)+i,bordo,c(246)-i,su,piccola?'m0'[i]:'0nl1'[i]);
   l(c(246)-i,bordo,c(227)+i,su,piccola?'l0'[i]:'0lk1'[i]);
 }
 const lung=Math.min(fra(r,34,40),1-fra(r,47,52));
 const sinistra=c(229-59*lung),fondo=c(224-20*h+14*lung);
 for(let j=0;j<(piccola?3:6);j++){
   const tinta=piccola?'0m1'[j]:'0nmlj0'[j];
   l(sinistra,fondo+j,destra,su+j,tinta);
   l(destra,su+j,c(247),su+j,tinta);
 }
 if(lung>.15){
   const accento=punto([sinistra,fondo],[destra,su],.48);
   if(piccola)m(accento[0]-1,accento[1],'62','31','11');
   else m(accento[0]-2,accento[1],'0750','0540','0h30','0320','0210','0110');
 }
 const fermo=Math.min(fra(r,31,36),1-fra(r,48,53));
 if(fermo>0){
   for(let x=0;x<(piccola?2:4);x++)l(c(247)+x,su,c(247)+x,su-c(11*fermo),piccola?'m0'[x]:'0ml0'[x]);
 }
 const cardine=[c(237),c(222)];
 o(...cardine,piccola?3:6,0,'0');o(...cardine,piccola?2:5,0,'75431');
 o(...cardine,piccola?1:3,0,'0');
 const piolo=sulCerchio(cardine,-h*Math.PI*1.5,piccola?1:3);
 o(...piolo,piccola?0:1,0,'sqp');
}
export function impronta(g,r,piccola,centro){
 if(r<30||r>=47)return;
 // La vena sulla pietra ruota, il bordo in luce resta rivolto verso il cielo.
 const [x,y]=sulCerchio(centro,1.3+(centro[0]*(piccola?2:1)-238)/10,piccola?2:5);
 if(piccola)g.p(x,y,'3');
 else g.m(x-1,y-1,'54 ',' 34','  6');
 // Durante la salita la parte inferiore della pietra è dietro al parapetto.
 g.pix.fill(0,g.w*(piccola?113:225));
}

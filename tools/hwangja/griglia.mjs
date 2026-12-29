// SPDX-License-Identifier: GPL-3.0-only
import {writeFileSync} from "node:fs";
import {deflateSync, crc32} from "node:zlib";
import {COLORI, INIZIO, tinte} from "./palette.mjs";
const ints = (value) => {const a=Buffer.alloc(4);a.writeUInt32BE(value);return a;};
function blocco(id, bytes=Buffer.alloc(0)) {
  const corpo=Buffer.concat([Buffer.from(id),bytes]);
  return Buffer.concat([ints(bytes.length),corpo,ints(crc32(corpo))]);
}
const carte = Object.fromEntries(Object.keys(COLORI).map((ch,i)=>[ch,i+INIZIO]));
carte['.']=0;
export function quadro(w,h) {
  const pix=Buffer.alloc(w*h);
  const livelli=new Map();let attivo=null;
  const livello=nome=>{if(!livelli.has(nome))livelli.set(nome,Buffer.alloc(w*h));attivo=livelli.get(nome);};
  const p=(x,y,c)=>{
    if (x<0||x>=w||y<0||y>=h||!Number.isInteger(x)||!Number.isInteger(y)) throw Error('Pixel fuori tavola '+[x,y,c]);
    if (typeof c==='number') pix[y*w+x]=c;
    else if(c in carte) pix[y*w+x]=carte[c];
    else throw Error('Tinta mancante '+[x,y,c]);
    if(attivo)attivo[y*w+x]=pix[y*w+x];
  };
  function r(x,y,s){for(let i=0;i<s.length;++i)if(s[i]!==' ') p(x+i,y,s[i]);}
  function m(x,y,...s){s.forEach((v,i)=>r(x,y+i,v));}
  function b(x0,y0,x1,y1,c) {for(let y=y0;y<=y1;++y)for(let x=x0;x<=x1;++x)p(x,y,c);}
  function l(x0,y0,x1,y1,c){
    const d=Math.max(1,Math.abs(x1-x0),Math.abs(y1-y0));
    for(let i=0;i<=d;i++) p(Math.round(x0+(x1-x0)*i/d),Math.round(y0+(y1-y0)*i/d),c);
  }
  function poly(c,...a){
    for(let y=0;y<h;y++){
      let sp=[];
      for(let i=0;i<a.length;i+=2){
        let j=(i+2)%a.length,x1=a[i],y1=a[i+1],x2=a[j],y2=a[j+1];
        if(Math.min(y1,y2)<=y&&y<Math.max(y1,y2))sp.push(Math.round(x1+(x2-x1)*(y-y1)/(y2-y1)));
      }
      sp.sort((x,y)=>x-y);
      for(let i=0;i<sp.length;i+=2)l(sp[i],y,sp[i+1],y,c);
    }
    for(let i=0;i<a.length;i+=2){const j=(i+2)%a.length;l(a[i],a[i+1],a[j],a[j+1],c);}
  }
  // Anelli per righe, con apertura, ombre e quarti in luce specificati dal disegnatore.
  function anello(x,y,r1,r2,toni) {
    for(let iy=-r1;iy<=r1;iy++)for(let ix=-r1;ix<=r1;ix++){
      const d2=ix*ix+iy*iy;
      if(d2<(r1+0.45)**2&&(r2===0||d2>=(r2-0.55)**2)) {
        const luce = (ix*.43+iy*.91)/Math.sqrt(d2||1);
        p(x+ix,y+iy,toni[Math.floor((luce<-.84?0:luce<-.36?.26:luce<.26?.52:luce<.85?.76:.99)*toni.length)]);
      }
    }
  }
  function salva(name){
    const scan = Buffer.alloc((w+1)*h);
    for(let y=0;y<h;y++)pix.copy(scan,y*(w+1)+1,y*w,y*w+w);
    const data=Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),
      blocco('IHDR',Buffer.concat([ints(w),ints(h),Buffer.from([8,3,0,0,0])])),
      blocco('PLTE',Buffer.concat([Buffer.alloc(3*INIZIO),tinte])),
      blocco('tRNS',Buffer.from([0])),blocco('IDAT',deflateSync(scan,{level:9})),blocco('IEND')]);
    writeFileSync(name+'.png',data);
    console.log(name,w,h,new Set(pix).size-(pix.includes(0)?1:0),'tinte');
  }
  function incolla(t,x0,y0,z=1){
    for(let y=0;y<t.h;y++)for(let x=0;x<t.w;x++)if(t.pix[y*t.w+x]) b(x0+x*z,y0+y*z,x0+x*z+z-1,y0+y*z+z-1,t.pix[y*t.w+x]);
  }
  function salvaLivelli(nome){
    const prova=quadro(w,h);
    for (const id of ["base","canna","fronte"]){
      const piano=quadro(w,h);
      livelli.get(id).copy(piano.pix);
      piano.salva(nome+"-"+id);
      prova.incolla(piano,0,0);
    }
    if(!prova.pix.equals(pix)) throw Error("Livelli incoerenti per "+nome);
  }
  return {livelli,w,h,pix,p,r,m,b,l,poly,anello,salva,incolla,livello,salvaLivelli,livelli};
}

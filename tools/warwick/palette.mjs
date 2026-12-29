// SPDX-License-Identifier: GPL-3.0-only
/** Tavolozza locale della bottega. Una lettera corrisponde a un indice. */
export const INIZIO = 1;
export const COLORI = {
  // Ferro, grafite, acciaio lucidato, bagliore caldo
  '0':'100e1a','1':'211a28','2':'332a37','3':'4e4149','4':'685a5e',
  '5':'887b7b','6':'aba39a','7':'d0d6c6','8':'fff6d4',
  // Verde oliva, dalla fessura al bordo in luce
  a:'28262a',b:'393629',c:'504a2c',d:'6e6739',e:'938847',f:'b3a559',g:'d3c674',h:'efdf98',
  // Legno verniciato
  i:'391c1c',j:'612a1c',k:'884122',l:'b6612a',m:'e08a3d',n:'ffc97b',
  // Bronzo e ottone
  o:'792618',p:'ac491a',q:'d7791e',r:'f6a424',s:'ffd25e',t:'fff29d',
  // Vetro
  u:'39616d',v:'68b6bd',w:'c9f4e3'
};
export const tinte = Buffer.from(Object.values(COLORI).join(''),'hex');

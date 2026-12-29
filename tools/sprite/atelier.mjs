// Costruisce i PNG con le sole API standard di Node.js, nella directory dei sorgenti.
import {writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {tinte} from './palette.mjs';
import {napoleon,petitNapoleon} from './napoleon.mjs';
import {paladin,petitPaladin} from './paladin.mjs';
import {ballista,petiteBallista} from './ballista.mjs';
import {confronto,tavola} from './tavola.mjs';

process.chdir(fileURLToPath(new URL('.',import.meta.url)));
writeFileSync('pezzi.rgb',tinte);
const righe = [
  ['BALLISTA ROMANA', ballista(), petiteBallista()],
  ['NAPOLEON 1857', napoleon(), petitNapoleon()],
  ['M109A6 PALADIN', paladin(), petitPaladin()]
];
for(const [id,nome] of ['ballista','napoleon','paladin'].entries()){
  const [,grande,piccolo]=righe[id];
  if(grande.w!==piccolo.w*2 || grande.h!==piccolo.h*2)throw Error('Dimensioni incoerenti');
  for(const pezzo of [grande,piccolo]){
    if(!pezzo.pix.subarray(-pezzo.w).some(x=>x!==0))throw Error('Appoggio assente');
    if(pezzo.pix.some(x=>x>32))throw Error('Indice fuori tavolozza');
  }
  grande.salva(nome);
  grande.salvaLivelli(nome);
  piccolo.salva(nome+'-small');
  piccolo.salvaLivelli(nome+'-small');
}
confronto(...righe[1].slice(1),...righe[2].slice(1));
tavola(righe);

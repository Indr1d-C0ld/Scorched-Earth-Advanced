# Warwick · Sprite sheets and collision masks · Atlanti e sagome

## English

The two original indexed sheets each contain 96 frames. The first 40 cover release and the next 56 rewind the winch. The stone separates at frame 14, 880 ms from launch. Only the persistent chassis and the front layer define the target. Moving rope, rotating arm and counterweight are cosmetic. The large stone uses the opaque outline of its own sprite.

From the project root, run `node tools/warwick/ricrea.mjs generated` with Node.js 26. The script writes four PNGs under `generated/assets` and two headers under `generated/src`. To regenerate the shipped data directly, pass `.` instead of `generated`. Playing and building the game use the existing files.

## Italiano

I due atlanti originali contengono 96 fotogrammi ciascuno. I primi 40 mostrano il lancio, i successivi 56 la ricarica. Il Masso si stacca al fotogramma 14 dopo 880 ms. La sagoma comprende il telaio sempre visibile e il primo piano. Corda, braccio e contrappeso animati sono decorativi. La pietra usa il profilo dei pixel opachi del proprio disegno.

Dalla radice del progetto esegui `node tools/warwick/ricrea.mjs generated` con Node.js 26. Lo script crea quattro PNG in `generated/assets` e due intestazioni in `generated/src`. Usa `.` come destinazione per aggiornare direttamente i file distribuiti. La compilazione e il gioco usano i file già presenti.

[GPL-3.0-only](../../LICENSE)

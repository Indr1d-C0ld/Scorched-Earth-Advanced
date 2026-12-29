# Scorched Earth Advanced · Sprite

[Three systems at 3× / Tre sistemi a 3×](tavola.png) · [Two scales at 4× / Due taglie a 4×](confronto.png)

## English

Run `node atelier.mjs` with Node.js 22.2 or newer. No packages are required. The source redraws both sizes separately on an integer grid. Each PNG uses palette indices 1–32 with transparent index 0. The optional `pezzi.rgb` stores those 32 colors as RGB triples. Place the horizontal center of each sprite at ground level on its last pixel row. For both sizes, draw `-base`, `-canna` and `-fronte` in order. Only the middle layer rotates. The overview uses separately drawn layers at half resolution. The carriage follows the ground, while elevation stays relative to the horizon. The generator verifies recomposition, dimensions, palette limits and ground contact. See the table for the native pixel coordinates of the pivot and exit, measured from the top left. The models are artistic interpretations for the game.

## Italiano

Eseguire `node atelier.mjs` con Node.js 22.2 o successivo. Non servono pacchetti aggiuntivi. Ogni taglia è disegnata su griglia indipendente. I PNG usano gli indici 1–32 con l'indice 0 trasparente. Il file facoltativo `pezzi.rgb` contiene le 32 triplette RGB. Appoggio al centro orizzontale sull'ultima riga. Sovrapporre in ordine `-base`, `-canna` e `-fronte` per entrambe le taglie. Ruota soltanto il livello centrale. In panoramica si usano i tre livelli disegnati a metà risoluzione. Il telaio segue il terreno, mentre l’alzo resta riferito all’orizzonte. Il generatore verifica ricomposizione, dimensioni, indici e appoggi. Le coordinate sono espresse in pixel a partire dall'angolo superiore sinistro. I modelli sono interpretazioni grafiche per il gioco.

| PNG | px | Pivot / Perno | Exit / Uscita |
|---|---|---|---|
| ballista.png | 144 × 80 | 79, 33 | 137, 14 |
| ballista-small.png | 72 × 40 | 39, 16 | 68, 7 |
| napoleon.png | 144 × 80 | 82, 30 | 141, 10 |
| napoleon-small.png | 72 × 40 | 41, 15 | 71, 5 |
| paladin.png | 216 × 108 | 109, 48 | 4, 13 |
| paladin-small.png | 108 × 54 | 54, 24 | 2, 6 |

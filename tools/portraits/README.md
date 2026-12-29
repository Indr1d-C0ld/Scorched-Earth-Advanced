# Portraits · Ritratti

## English

The game uses four original 64 × 64 character cards and four 24 × 24 HUD portraits. Each face has a ready, hit and victory pose. Every pixel is either transparent (0) or an existing interface ink (224–255). The order is Ada Ferri, Berto Riva, Nora Sesti and Tito Bruni. Their default gaze alternates right and left. The renderer mirrors the face when the player changes sides.

Run the following command at the project root using Node.js 26 to regenerate the C++20 arrays. No extra packages are required. The header ships with the source so a normal game build needs no JavaScript tools.

```sh
node tools/portraits/build.mjs src/portraits.hpp
```

## Italiano

Il gioco usa quattro schede originali di 64 × 64 pixel e quattro miniature di 24 × 24 pixel. Per ogni volto sono disponibili tre pose, a riposo, all'impatto e in vittoria. Ogni pixel è trasparente (0) oppure usa uno dei colori dell'interfaccia (224–255). L'ordine è Ada Ferri, Berto Riva, Nora Sesti e Tito Bruni. Il loro sguardo alterna destra e sinistra. Il gioco specchia il volto in base al lato in campo.

Esegui il comando qui sopra dalla radice del progetto con Node.js 26 per rigenerare le tabelle C++20. Non sono richiesti pacchetti aggiuntivi. L'intestazione è inclusa nei sorgenti, quindi per compilare il gioco è sufficiente la normale procedura di compilazione.

[GPL-3.0-only](../../LICENSE)

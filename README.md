# Scorched Earth Advanced

**[English](#english) · [Italiano](#italiano)** &nbsp;|&nbsp; [Linux x86-64](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.1) &nbsp;|&nbsp; [Controls · Comandi](#controls--comandi) &nbsp;|&nbsp; [Build](#build--compilazione) &nbsp;|&nbsp; [GPLv3](LICENSE)

![Ada opens a gap in the ridge. Berto moves forward and fires back through it.](docs/images/il-secondo-colpo.gif)

*Two turns on Ridge 631, recorded in the Linux alpha. [Still image of the first impact](docs/images/impatto.png).*<br>
*Due turni sulla cresta 631, registrati nell'alfa per Linux. [Fotogramma del primo impatto](docs/images/impatto.png).*

## English

**Two players. One ridge. Who gets to use the gap first?**

Scorched Earth Advanced is an independent turn-based artillery game inspired by the pick-up-and-play duels of the MS-DOS era. Choose a machine, read the landscape and pass the controls to a friend or play against the computer. Every crater stays on the field for the rest of the duel.

**Playable alpha · v0.1.0-alpha.1** — Native C++20 and SDL3 for x86-64 Linux. The interface is in Italian. This guide includes menu names and their meanings. The game runs offline with its own artwork and sound effects.

### Get into the game

1. Download the [Linux archive and its SHA-256 checksum](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.1). Extract the whole directory and keep `assets` beside `ScorchedEarthAdvanced`.
2. Run `./ScorchedEarthAdvanced` from that directory. You need a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference build uses Debian 13. Audio is optional.
3. Pick **Duello rapido** for a local two-player match. Leave the first aim alone and press **Space**. After the explosion, press **Tab** to compare the old ridge with the new one. **Enter** passes the turn.
4. For a solo match, open **Prepara partita** and set **Avversario** to **Computer**. Berto stays under computer control when sides switch.

| Before the shot · Prima del tiro | After the shot · Dopo il tiro |
|---|---|
| ![The intact hill blocks Ada's shot.](docs/images/duello.png) | ![The old outline shows how much of the ridge disappeared.](docs/images/varco.png) |

### Make the first decision count

Ada has one shell that can dig deeply into the ridge. If she fires it now, Berto may get the first clear shot through the opening. A solid ball saves the shell for later. Moving can make an opponent's last aim useless, but each machine pays a different price for it.

| Machine | Advantage | Trade-off |
|---|---|---|
| Roman ballista | Starts in cover and can keep up a steady pace | Cannot leave its chosen position |
| Model 1857 Napoleon | Choose between a solid ball and a single shell that digs deeper | Repositioning spends the turn |
| M109A6 Paladin | Can reposition and fire a normal shot on the same turn | After a heavy shot it must use a normal shot before firing heavy again |

Each side starts with four points of integrity. Cover absorbs one point on the next hit. Bring your opponent to zero, or keep more integrity at the end of twelve individual turns. Equal scores at the limit give a draw.

### Set up your own match

- **Prepara partita** lets you choose both machines, terrain, starting positions, wind, movement and aiming assistance. You can play a mirror match or mix eras. A small preview shows where the pieces will start.
- **Terreno** offers five profiles in the valley. Try **Due crinali**, where a first hit may open one ridge while the other still blocks the reply. Pick one of four deployments. You can change the starting positions even with movement disabled.
- **Vento** can be calm, blow in either direction or change in repeatable gusts. Pick one of three strengths. Calm disables the strength control and remembers the previous selection.
- **Arcade** previews the likely impact. **Tattica** shows only the start of the trajectory. The same choice under the same conditions has the same outcome.
- **Allenamento** gives you both sides and disables computer play. At the result screen, press **R** before accepting the shot to recover the previous terrain, resources and wind. Keep your last aim and change just one decision. A competitive duel has no individual retries.
- **Ripeti identica** restores the starting conditions. **Rivincita** swaps sides. Try the same pair of machines in both directions before judging the matchup.

Try the [three ways to play on one hill](docs/field-guide.md#english) or the separate [pencil-and-paper game](docs/duel.md#english). The paper version uses fixed distances and heights. The digital version lets you choose your angle and power.

### Explore the valley

The world spans **1920 × 1080 pixels**. The game draws a **960 × 540 frame with an indexed palette of 256 colors**. Zoom out to see the valley, drag across the ridge or zoom in over a wheel. Camera position does not change aim, wind or collision.

![The wide view of the valley, including the castle, lake, two positions and the central ridge.](docs/images/panorama.png)

| [Set up a match · Prepara partita](docs/images/prepara.png) | [Play the computer · Sfida il computer](docs/images/computer.png) | [Close view · Dettaglio](docs/images/napoleon.png) |
|---|---|---|
| ![Match setup](docs/images/prepara.png) | ![Berto takes aim](docs/images/computer.png) | ![Napoleon sprite up close](docs/images/napoleon.png) |

### What is still in development

The first valley has alternative terrain profiles. The three historical machines use fictional game values so that different eras can meet on one field. Balance, broader terrain generation, weather, more materials and a historical catalog are ongoing design work. The alpha offers local play. There is no network multiplayer.

## Italiano

**Due avversari, una cresta. Chi sfrutterà per primo il varco?**

Scorched Earth Advanced è un gioco indipendente di artiglieria a turni ispirato all'immediatezza dei duelli per MS-DOS. Scegli il pezzo, osserva il paesaggio e passa i comandi a un amico oppure affronta il computer. Ogni cratere rimane sul campo per tutto il duello.

**Alfa giocabile · v0.1.0-alpha.1** — Versione nativa per Linux x86-64 in C++20 e SDL3. L'interfaccia è in italiano. Il gioco funziona offline con grafica ed effetti sonori propri.

### Prima partita

1. Scarica [l'archivio Linux e la sua impronta SHA-256](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.1). Estrai la cartella intera mantenendo `assets` accanto a `ScorchedEarthAdvanced`.
2. Avvia `./ScorchedEarthAdvanced` dalla cartella estratta. Occorrono un desktop grafico, SDL 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Il sistema di riferimento è Debian 13. L'audio è facoltativo.
3. Seleziona **Duello rapido** per giocare in due sullo stesso computer. Lascia la mira iniziale e premi **Spazio**. Dopo l'esplosione confronta la cresta con il vecchio profilo usando **Tab**. Con **Invio** passi la mano.
4. Per giocare da solo apri **Prepara partita** e scegli **Avversario → Computer**. Berto resta al computer anche nella rivincita a lati invertiti.

### La prima scelta

Ada ha una sola granata capace di scavare a fondo. Se la usa subito, il primo a sfruttare il passaggio potrebbe essere Berto. Con la palla piena conserva la granata per dopo. Uno spostamento può vanificare la mira precedente dell'avversario, ma ogni mezzo paga un prezzo diverso.

| Sistema | Vantaggio | Rinuncia |
|---|---|---|
| Ballista romana | Inizia al riparo e mantiene un ritmo costante | Rimane sulla piazzola scelta |
| Napoleon modello 1857 | Sceglie fra la palla piena e un'unica granata che scava più a fondo | Per cambiare posizione rinuncia al tiro |
| M109A6 Paladin | Può muoversi e usare il tiro normale nello stesso turno | Dopo il tiro pesante deve effettuare un tiro normale prima di poterlo ripetere |

Ogni lato parte con quattro punti d'integrità. Il riparo assorbe un punto al prossimo centro. Vince chi azzera l'avversario o conserva più integrità al termine di dodici turni individuali. A parità si pareggia.

### Configura la sfida

- **Prepara partita** consente di scegliere entrambi i pezzi, il terreno, lo schieramento, il vento, il movimento e gli aiuti alla mira. Puoi usare mezzi identici oppure mescolare le epoche. Una miniatura mostra dove inizieranno i pezzi.
- **Terreno** propone cinque profili nella valle. Prova **Due crinali**. Quando il primo cede, il secondo potrebbe ancora fermare la risposta. Puoi scegliere fra quattro schieramenti anche con il movimento disattivato.
- **Vento** può essere calmo, soffiare in una delle due direzioni o variare a raffiche ripetibili. Sono disponibili tre intensità. In calma il controllo si disattiva e conserva la selezione precedente.
- **Arcade** anticipa il punto d'impatto. **Tattica** mostra solo la partenza del tiro. A parità di condizioni e comandi l'esito rimane lo stesso.
- **Allenamento** ti affida entrambi i lati e disattiva l'avversario automatico. Prima di accettare il tiro, premi **R** nel riepilogo per ripristinare terreno, risorse e vento. Puoi conservare la mira appena provata e cambiare una sola scelta. Nel duello competitivo ogni tiro è definitivo.
- **Ripeti identica** ripristina le condizioni iniziali. **Rivincita** inverte i lati. Prova la stessa coppia di pezzi da entrambi i versanti prima di giudicare l'abbinamento.

Prova [tre modi di giocare sulla stessa cresta](docs/field-guide.md#italiano) oppure il [duello con carta e matita](docs/duel.md#italiano). Sul foglio le distanze e le quote sono fisse. Nella versione digitale puoi regolare angolo e forza.

| Deployment preview · Anteprima dello schieramento | Twin ridges · Due crinali |
|---|---|
| ![Schieramento ravvicinato sulla mappa a due crinali.](docs/images/crinali-menu.png) | ![Il Napoleon e il Paladin sono separati da due cime.](docs/images/crinali.png) |

### Esplora la valle

Il mondo misura **1920 × 1080 pixel**. Il gioco disegna un fotogramma di **960 × 540 pixel con una palette indicizzata di 256 colori**. Allontanati per vedere tutta la valle, trascina la vista sopra la cresta o avvicinati ai raggi della ruota. La visuale lascia invariati mira, vento e collisioni.

![Dai bracci della ballista ai cingoli del Paladin, i tre mezzi sono disegnati a due scale.](tools/sprite/tavola.png)

### Sviluppi in corso

La prima valle offre profili di terreno alternativi. I tre mezzi storici usano valori di fantasia per consentire il confronto fra epoche. Restano da approfondire il bilanciamento, la generazione dei paesaggi, il meteo, i materiali e il catalogo storico. L'alfa consente di giocare in locale. Il multigiocatore in rete non è disponibile.

## Controls · Comandi

| Keys / Tasti | English | Italiano |
|---|---|---|
| ↑ ↓ · ← → | Elevation · Power | Angolo · Forza |
| Shift + arrows | Change by five | Modifica di cinque unità |
| Tab | Change shot or compare ground after a shot | Cambia tiro o confronta il terreno dopo il colpo |
| M · Space | Plan or cancel a move · Confirm action | Prepara o annulla la manovra · Conferma l'azione |
| R · Enter | Retry in practice · Accept result | Riprova in Allenamento · Accetta l'esito |
| WASD · Drag | Pan the camera | Sposta la visuale |
| Wheel · + / − | Zoom at pointer · Zoom at center | Zoom sul puntatore · Zoom al centro |
| 0 · 1 · 2 · 3 | Valley · Duel · Left unit · Right unit | Valle · Duello · Pezzo sinistro · Pezzo destro |
| H · F1 · F2 | Panels · Help · Sound effects | Pannelli · Guida · Effetti sonori |
| F11 · Esc | Fullscreen · Pause or back | Schermo intero · Pausa o indietro |

## Build · Compilazione

**English.** Use CMake 3.20 or newer, a C++20 compiler and development packages for SDL3 and libpng. From the repository root, run the following commands. The game uses the included PNG and WAV files. Regenerating artwork is optional.

**Italiano.** Servono CMake 3.20 o successivo, un compilatore C++20 e i pacchetti di sviluppo di SDL3 e libpng. Esegui questi comandi dalla radice del repository. Il gioco utilizza i PNG e WAV inclusi. La rigenerazione della grafica è facoltativa.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/ScorchedEarthAdvanced
```

[Quick start · Avvio](LEGGIMI.md) · [Sprite sources · Sorgenti degli sprite](tools/sprite/README.md) · [Landscape generator · Generatore del paesaggio](tools/paesaggi/README.md) · [Title screen · Schermata iniziale](docs/images/menu.png)

## Art and sound · Grafica e suono

The vehicles are original indexed sprites drawn separately for two viewing distances. Compare the [wheel spokes at both scales](docs/images/napoleon-pixel-study.png). The [initial visual concept](docs/images/first-impact-concept.png) was made with image generation during preproduction. In-game graphics come from the pixel-art tools in this repository. Four original sound effects were created with Sound and prepared for offline playback.

Gli sprite originali dei mezzi sono disegnati separatamente a due scale. Confronta [i raggi delle ruote nelle due versioni](docs/images/napoleon-pixel-study.png). Il [primo bozzetto](docs/images/first-impact-concept.png) è stato realizzato con generazione di immagini in preproduzione. La grafica del programma proviene dagli strumenti di pixel art inclusi in questo repository. I quattro effetti originali sono stati creati con Sound e preparati per la riproduzione offline.

## Feedback · Segnalazioni

[Open an issue · Apri una segnalazione](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/issues)

Include the version, operating system, field, two machines, wind, turn number and last action. A screenshot before and after the shot helps distinguish a camera issue from a change in terrain.

Indica versione, sistema operativo, campo, mezzi, vento, turno e ultima azione. Due immagini prima e dopo il colpo aiutano a distinguere un problema di visuale da un cambiamento del terreno.

## License · Licenza

This independent project is distributed under the [GNU General Public License, version 3](LICENSE) (`GPL-3.0-only`). It does not include the original *Scorched Earth* executable, data or artwork.

Questo progetto indipendente è distribuito con [licenza GNU GPL versione 3](LICENSE) (`GPL-3.0-only`). L'eseguibile, i dati e la grafica dello *Scorched Earth* originale sono esclusi dal progetto.

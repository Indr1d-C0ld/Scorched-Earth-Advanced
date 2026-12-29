# Scorched Earth Advanced

**[English](#english) · [Italiano](#italiano)** &nbsp;|&nbsp; [Linux x86-64](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.2) &nbsp;|&nbsp; [Controls · Comandi](#controls--comandi) &nbsp;|&nbsp; [Build](#build--compilazione) &nbsp;|&nbsp; [GPLv3](LICENSE)

![Ada opens a gap in the ridge. Berto moves forward and fires back through it.](docs/images/il-secondo-colpo.gif)

*Two turns on Ridge 631, recorded in the first Linux alpha. [Still image of the first impact](docs/images/impatto.png).*<br>
*Due turni sulla cresta 631, registrati nella prima alfa per Linux. [Fotogramma del primo impatto](docs/images/impatto.png).*

## English

**Two players. One ridge. Who gets to use the gap first?**

Scorched Earth Advanced is an independent turn-based artillery game inspired by the pick-up-and-play duels of the MS-DOS era. Choose a machine, read the landscape and pass the controls to a friend or play against the computer. Every crater stays on the field for the rest of the duel.

**Playable alpha · v0.1.0-alpha.2** — Native C++20 and SDL3 for x86-64 Linux. The interface is in Italian. This guide includes menu names and their meanings. The game runs offline with its own artwork and sound effects.

**New in the second alpha** — Pick a machine from the illustrated catalog, share a six-digit ridge with a friend and watch the wheels settle into a crater. Try the [turn seven challenge](#the-turn-seven-challenge) to see how a shot that worked a moment ago can fall short.

### Get into the game

1. Download the [Linux archive and its SHA-256 checksum](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.2). Extract the whole directory and keep `assets` beside `ScorchedEarthAdvanced`.
2. Run `./ScorchedEarthAdvanced` from that directory. You need a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference build uses Debian 13. Audio is optional.
3. Pick **Duello rapido** for a local two-player match. Leave the first aim alone and press **Space**. After the explosion, press **Tab** to compare the old ridge with the new one. **Enter** passes the turn.
4. For a solo match, open **Prepara partita** and set **Avversario** to **Computer**. Berto stays under computer control when sides switch.

| Before the shot · Prima del tiro | After the shot · Dopo il tiro |
|---|---|
| ![The intact hill blocks Ada's shot.](docs/images/duello.png) | ![The old outline shows how much of the ridge disappeared.](docs/images/varco.png) |

### Make the first decision count

Open **Catalogo** with **C** from the main menu or match setup. Browse with the wheel or arrow keys. The cards show each shot's damage, how wide a crater it digs and what you give up by moving. **Tab** changes the player, **Enter** assigns the machine and **Esc** backs out without changing the lineup.

| [1 · Roman ballista](docs/images/catalogo-ballista.png) | [2 · Napoleon](docs/images/catalogo-napoleon.png) | [3 · Paladin](docs/images/catalogo-paladin.png) |
|---|---|---|
| ![Ballista card with its starting cover](docs/images/catalogo-ballista.png) | ![Napoleon card with the two ammunition choices](docs/images/catalogo-napoleon.png) | ![Paladin card with normal and heavy shots](docs/images/catalogo-paladin.png) |

Ada has one shell that can dig deeply into the ridge. If she fires it now, Berto may get the first clear shot through the opening. A solid ball saves the shell for later. Moving can make an opponent's last aim useless, but each machine pays a different price for it.

| Machine | Advantage | Trade-off |
|---|---|---|
| Roman ballista | Starts in cover and can keep up a steady pace | Cannot leave its chosen position |
| Model 1857 Napoleon | Choose between a solid ball and a single shell that digs deeper | Repositioning spends the turn |
| M109A6 Paladin | Can reposition and fire a normal shot on the same turn | After a heavy shot it must use a normal shot before firing heavy again |

Each side starts with four points of integrity. Cover absorbs one point on the next hit. Bring your opponent to zero, or keep more integrity at the end of twelve individual turns. Equal scores at the limit give a draw.

### Set up your own match

- **Prepara partita** lets you choose both machines, terrain, starting positions, wind, movement and aiming assistance. You can play a mirror match or mix eras. A small preview shows where the pieces will start.
- **Terreno** offers five fixed profiles and a generated ridge. Try **Due crinali**, where a first hit may open one ridge while the other still blocks the reply. Pick one of four deployments. You can change the starting positions even with movement disabled.
- **Vento** can be calm, blow in either direction or change in repeatable gusts. Pick one of three strengths. Calm disables the strength control and remembers the previous selection.
- **Arcade** previews the likely impact. **Tattica** shows only the start of the trajectory. The same choice under the same conditions has the same outcome.
- **Allenamento** gives you both sides and disables computer play. At the result screen, press **R** before accepting the shot to recover the previous terrain, resources and wind. Keep your last aim and change just one decision. A competitive duel has no individual retries.
- **Ripeti identica** restores the starting conditions. **Rivincita** swaps sides. Try the same pair of machines in both directions before judging the matchup.

Try the [three ways to play on one hill](docs/field-guide.md#english) or the separate [pencil-and-paper game](docs/duel.md#english). The paper version uses fixed distances and heights. The digital version lets you choose your angle and power.

### The turn seven challenge

1. Start a fresh session. Open **Prepara partita**, press **S**, type **792021** and press **Enter**. Change only **Avversario** to **Computer**. Keep the classic deployment, calm weather and the starting Napoleon against the Paladin.
2. Keep Ada's initial settings. Fire with **Space** and accept each turn with **Enter**. After Berto's sixth-turn shot, press **2** and **H** to inspect Ada's wheel. The chassis has tilted into a crater. The barrel still aims relative to the horizon, but the shot starts lower.
3. Use **1** and **H** to return to the duel. Keep firing unchanged to see where the next shot lands. Then select **Ripeti identica** and try one adjustment on turn seven.

<details>
<summary>Show the two tested outcomes</summary>

With no adjustment Ada hits the ridge and eventually loses 0–1 on turn ten. On the second run, tap ↑ seven times on turn seven to change the angle from 15 to 22. Leave power at 75. Ada wins 3–0 on that turn.

</details>

| [Turn seven · Turno sette](docs/images/seme-appoggio.png) | [Wheel in the crater · Ruota nel cratere](docs/images/seme-ruota.png) |
|---|---|
| ![Ada's Napoleon has dropped below its starting position.](docs/images/seme-appoggio.png) | ![At 300% zoom the wheel touches the floor of the crater.](docs/images/seme-ruota.png) |

**Share a ridge.** Try **111111** for a low pass. All one million six-digit codes give distinct central profiles in generator version 1. The platforms and backdrop stay fixed. Generated **000631** differs from the original **Cresta 631**. To reproduce a match after quitting, keep the code, settings and moves. The game does not save them to disk.

### Explore the valley

The world spans **1920 × 1080 pixels**. The game draws a **960 × 540 frame with an indexed palette of 256 colors**. Zoom out to see the valley, drag across the ridge or zoom in over a wheel. Camera position does not change aim, wind or collision.

![The wide view of the valley, including the castle, lake, two positions and the central ridge.](docs/images/panorama.png)

| [Set up a match · Prepara partita](docs/images/prepara.png) | [Play the computer · Sfida il computer](docs/images/computer.png) | [Close view · Dettaglio](docs/images/napoleon.png) |
|---|---|---|
| ![Match setup](docs/images/prepara.png) | ![Berto takes aim](docs/images/computer.png) | ![Napoleon sprite up close](docs/images/napoleon.png) |

### What is still in development

The three historical machines use fictional game values. Work continues on balance, new landscapes, weather, materials and catalog entries. Play is local only.

**Known limits.** Units settle on the ground without sliding or tipping over. Their collision shapes are approximate, so a near miss at the edge of a sprite can register as a hit. In the results screen the barrel may follow the tilt of the chassis. This display detail has no effect on the shot.

## Italiano

**Due avversari, una cresta. Chi sfrutterà per primo il varco?**

Scorched Earth Advanced è un gioco indipendente di artiglieria a turni ispirato all'immediatezza dei duelli per MS-DOS. Scegli il pezzo, osserva il paesaggio e passa i comandi a un amico oppure affronta il computer. Ogni cratere rimane sul campo per tutto il duello.

**Alfa giocabile · v0.1.0-alpha.2** — Versione nativa per Linux x86-64 in C++20 e SDL3. L'interfaccia è in italiano. Il gioco funziona offline con grafica ed effetti sonori propri.

**Novità della seconda alfa** — Scegli un pezzo dal catalogo illustrato, condividi una cresta con un codice di sei cifre e osserva le ruote che scendono nei crateri. Nella [sfida del settimo turno](#la-sfida-del-settimo-turno) scoprirai perché un tiro che prima andava a segno può fermarsi sulla cresta.

### Prima partita

1. Scarica [l'archivio Linux e la sua impronta SHA-256](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.2). Estrai la cartella intera mantenendo `assets` accanto a `ScorchedEarthAdvanced`.
2. Avvia `./ScorchedEarthAdvanced` dalla cartella estratta. Occorrono un desktop grafico, SDL 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Il sistema di riferimento è Debian 13. L'audio è facoltativo.
3. Seleziona **Duello rapido** per giocare in due sullo stesso computer. Lascia la mira iniziale e premi **Spazio**. Dopo l'esplosione confronta la cresta con il vecchio profilo usando **Tab**. Con **Invio** passi la mano.
4. Per giocare da solo apri **Prepara partita** e scegli **Avversario → Computer**. Berto resta al computer anche nella rivincita a lati invertiti.

### La prima scelta

Premi **C** nel menu principale o in preparazione per aprire il **Catalogo**. Sfoglia le schede con la rotella o le frecce. Confronta danni, raggio dello scavo e costo della manovra per [ballista](docs/images/catalogo-ballista.png), [Napoleon](docs/images/catalogo-napoleon.png) e [Paladin](docs/images/catalogo-paladin.png). **Tab** cambia il destinatario, **Invio** assegna il pezzo ed **Esc** torna indietro senza modificare lo schieramento.

Ada ha una sola granata capace di scavare a fondo. Se la usa subito, il primo a sfruttare il passaggio potrebbe essere Berto. Con la palla piena conserva la granata per dopo. Uno spostamento può vanificare la mira precedente dell'avversario, ma ogni mezzo paga un prezzo diverso.

| Sistema | Vantaggio | Rinuncia |
|---|---|---|
| Ballista romana | Inizia al riparo e mantiene un ritmo costante | Rimane sulla piazzola scelta |
| Napoleon modello 1857 | Sceglie fra la palla piena e un'unica granata che scava più a fondo | Per cambiare posizione rinuncia al tiro |
| M109A6 Paladin | Può muoversi e usare il tiro normale nello stesso turno | Dopo il tiro pesante deve effettuare un tiro normale prima di poterlo ripetere |

Ogni lato parte con quattro punti d'integrità. Il riparo assorbe un punto al prossimo centro. Vince chi azzera l'avversario o conserva più integrità al termine di dodici turni individuali. A parità si pareggia.

### Configura la sfida

- **Prepara partita** consente di scegliere entrambi i pezzi, il terreno, lo schieramento, il vento, il movimento e gli aiuti alla mira. Puoi usare mezzi identici oppure mescolare le epoche. Una miniatura mostra dove inizieranno i pezzi.
- **Terreno** propone cinque profili fissi e una cresta generata da seme. Prova **Due crinali**. Quando il primo cede, il secondo potrebbe ancora fermare la risposta. Puoi scegliere fra quattro schieramenti anche con il movimento disattivato.
- **Vento** può essere calmo, soffiare in una delle due direzioni o variare a raffiche ripetibili. Sono disponibili tre intensità. In calma il controllo si disattiva e conserva la selezione precedente.
- **Arcade** anticipa il punto d'impatto. **Tattica** mostra solo la partenza del tiro. A parità di condizioni e comandi l'esito rimane lo stesso.
- **Allenamento** ti affida entrambi i lati e disattiva l'avversario automatico. Prima di accettare il tiro, premi **R** nel riepilogo per ripristinare terreno, risorse e vento. Puoi conservare la mira appena provata e cambiare una sola scelta. Nel duello competitivo ogni tiro è definitivo.
- **Ripeti identica** ripristina le condizioni iniziali. **Rivincita** inverte i lati. Prova la stessa coppia di pezzi da entrambi i versanti prima di giudicare l'abbinamento.

Prova [tre modi di giocare sulla stessa cresta](docs/field-guide.md#italiano) oppure il [duello con carta e matita](docs/duel.md#italiano). Sul foglio le distanze e le quote sono fisse. Nella versione digitale puoi regolare angolo e forza.

| Deployment preview · Anteprima dello schieramento | Twin ridges · Due crinali |
|---|---|
| ![Schieramento ravvicinato sulla mappa a due crinali.](docs/images/crinali-menu.png) | ![Il Napoleon e il Paladin sono separati da due cime.](docs/images/crinali.png) |

### La sfida del settimo turno

1. Avvia il gioco, apri **Prepara partita**, premi **S**, digita **792021** e premi **Invio**. Cambia soltanto **Avversario** in **Computer**. Mantieni lo schieramento classico, la calma e il Napoleon contro il Paladin.
2. Conserva la mira iniziale di Ada. Spara con **Spazio** e accetta ogni turno con **Invio**. Dopo il sesto turno di gioco, premi **2** e **H** per osservare la [ruota di Ada nel cratere](docs/images/seme-ruota.png). L'affusto si è inclinato. L'angolo di tiro resta riferito all'orizzonte, ma il colpo parte più in basso.
3. Premi **1** e **H** per tornare alla [vista del duello](docs/images/seme-appoggio.png). Continua a sparare senza cambiare la mira e osserva dove finisce il colpo. Scegli poi **Ripeti identica** e prova una sola correzione al settimo turno.

<details>
<summary>Mostra gli esiti delle due prove</summary>

Senza correzioni Ada colpisce la cresta e perde 0–1 al decimo turno. Alla seconda partita, al turno sette, premi ↑ sette volte per portare l'angolo da 15 a 22. Lascia la forza a 75. Ada vince subito 3–0.

</details>

**Condividi una cresta.** Prova **111111** per un passo aperto. Nella versione 1 del generatore il milione di codici produce altrettanti profili centrali distinti. Le piazzole e il fondale restano fissi. Il seme **000631** crea un rilievo diverso dalla **Cresta 631** originale. Per ripetere una partita dopo aver chiuso il gioco annota anche impostazioni e mosse. Il programma non le salva su disco.

| [Preview · Anteprima di 792021](docs/images/seme-792021.png) | [Close deployment · Schieramento ravvicinato](docs/images/seme-duello.png) |
|---|---|
| ![Una guglia al centro del campo generato.](docs/images/seme-792021.png) | ![La stessa guglia con i due mezzi vicini e il vento a raffiche.](docs/images/seme-duello.png) |

*Same seed, different setup. These images use close deployment and strong gusts.*<br>
*Stesso seme, impostazioni diverse. In queste immagini i mezzi sono ravvicinati e il vento soffia a raffiche di intensità 3.*

### Esplora la valle

Il mondo misura **1920 × 1080 pixel**. Il gioco disegna un fotogramma di **960 × 540 pixel con una palette indicizzata di 256 colori**. Allontanati per vedere tutta la valle, trascina la vista sopra la cresta o avvicinati ai raggi della ruota. La visuale lascia invariati mira, vento e collisioni.

![Dai bracci della ballista ai cingoli del Paladin, i tre mezzi sono disegnati a due scale.](tools/sprite/tavola.png)

### Sviluppi in corso

I tre mezzi storici usano valori di fantasia. Prosegue il lavoro su bilanciamento, nuovi paesaggi, meteo, materiali e schede del catalogo. Si gioca in locale.

**Limiti noti.** I pezzi si assestano sul terreno senza scivolare o ribaltarsi. Le sagome di collisione sono approssimative. Un colpo che sfiora il bordo dello sprite può contare come centro. Nella schermata del risultato la canna può seguire l'inclinazione del telaio. Questo dettaglio grafico non influisce sul tiro.

## Controls · Comandi

| Keys / Tasti | English | Italiano |
|---|---|---|
| C · 1 / 2 / 3 · Tab | Open catalog · Pick a card · Switch player | Apri catalogo · Scegli scheda · Cambia giocatore |
| S · R · Enter / Esc | In setup, edit seed · Randomize · Apply / cancel | In preparazione, modifica seme · Estrai a caso · Applica / annulla |
| Delete · Backspace | Zero selected digit · Step back and zero a digit | Azzera cifra · Arretra e azzera una cifra |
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

Include the version, operating system, fixed field or six-digit seed, deployment, two machines, wind, turn number and last action. A screenshot before and after the shot helps distinguish a camera issue from a change in terrain.

Indica versione, sistema operativo, campo fisso o seme di sei cifre, schieramento, mezzi, vento, turno e ultima azione. Due immagini prima e dopo il colpo aiutano a distinguere un problema di visuale da un cambiamento del terreno.

## License · Licenza

This independent project is distributed under the [GNU General Public License, version 3](LICENSE) (`GPL-3.0-only`). It does not include the original *Scorched Earth* executable, data or artwork.

Questo progetto indipendente è distribuito con [licenza GNU GPL versione 3](LICENSE) (`GPL-3.0-only`). L'eseguibile, i dati e la grafica dello *Scorched Earth* originale sono esclusi dal progetto.

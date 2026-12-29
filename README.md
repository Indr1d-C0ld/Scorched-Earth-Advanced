# Scorched Earth Advanced

**[English](#english) · [Italiano](#italiano)** &nbsp;|&nbsp; [Linux x86-64](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.9) &nbsp;|&nbsp; [Controls · Comandi](#controls--comandi) &nbsp;|&nbsp; [Build](#build--compilazione) &nbsp;|&nbsp; [GPLv3](LICENSE)

![Berto adjusts his aim as the two winds change over Capo Rame.](docs/images/correttore.gif)

*Capo Rame, seed 170343. Watch Berto’s four turns with the human turns cut out. The wind on turn 6 matches turn 2. On turn 8 it matches turn 4. [Eighth alpha](docs/images/strati.gif) · [Seventh alpha](docs/images/ripara-cresta.gif) · [Fifth alpha](docs/images/turno-di-risposta.gif) · [First alpha](docs/images/il-secondo-colpo.gif).*<br>
*Capo Rame, seme 170343. Nella ripresa vedi solo i quattro turni di Berto. Al sesto ritrova il vento del secondo. All’ottavo quello del quarto. [Ottava alfa](docs/images/strati.gif) · [Settima alfa](docs/images/ripara-cresta.gif) · [Quinta alfa](docs/images/turno-di-risposta.gif) · [Prima alfa](docs/images/il-secondo-colpo.gif).*

## English

**Two players. One ridge. Who gets to use the gap first?**

Scorched Earth Advanced is an independent turn-based artillery game inspired by the pick-up-and-play duels of the MS-DOS era. Choose a machine, read the landscape and pass the controls to a friend or play against the computer. Every shot can open a path for either player.

**Playable alpha · v0.1.0-alpha.9** — Native C++20 and SDL3 for x86-64 Linux. The interface is in Italian. This guide includes menu names and their meanings. The game runs offline with its own artwork and sound effects.

**New in the ninth alpha** — Try [CPU Correttore](#which-shot-does-berto-remember). Berto can adjust an earlier miss or repeat a hit when the same winds return. Watch the sign beside his name as he aims.

**CPU timing in the [source build](#build--compilazione)** — Press **F3** in [match setup](docs/images/tempo-prepara.png) or during play to cycle through one second, three seconds and **Manuale**. In [manual mode](docs/images/tempo-aumento.png), pan and zoom while the computer aims, then press **Enter** or click **Invio / Via** to let it act. The Linux alpha.9 download uses the original one-second delay.

![A duel at sunset beneath the lighthouse at Capo Rame.](docs/images/costa-duello.png)

### Get into the game

1. Download the [Linux archive and its SHA-256 checksum](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.9). Extract the whole directory and keep `assets` beside `ScorchedEarthAdvanced`.
2. Run `./ScorchedEarthAdvanced` from that directory. You need a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference build uses Debian 13. Audio is optional.
3. Pick **Duello rapido** for a local two-player match. Leave the first aim alone and press **Space**. After the explosion, press **Tab** to compare the old ridge with the new one. **Enter** passes the turn.
4. For a solo match, open **Prepara partita**. On **Avversario**, press **→** once from **Locale** for **CPU Classico** or twice for [CPU Correttore](docs/images/correttore-prepara.png). The computer controls the second player even after a change of sides. Challenges always use CPU Classico.

| Before the shot · Prima del tiro | After the shot · Dopo il tiro |
|---|---|
| ![The intact hill blocks Ada's shot.](docs/images/duello.png) | ![The old outline shows how much of the ridge disappeared.](docs/images/varco.png) |

### Make the first decision count

Press **C** at the main menu or in match setup to open **Catalogo**. Browse with the wheel, arrow keys or **1–5**. Each card shows damage, crater size and what it costs to move. **Tab** changes sides, **Enter** assigns the visible machine and **Esc** cancels.

Press **F** to bookmark a card, browse and press **F** again to return and clear the bookmark. Try **5, F, 1**. The [flag on 5](docs/images/hwangja-torna.png) marks the Hwangja, while the triangle and confirmation button point to the ballista. Press **F** to see the Hwangja again.

| [1 · Roman ballista](docs/images/catalogo-ballista.png) | [2 · Napoleon](docs/images/catalogo-napoleon.png) | [3 · Paladin](docs/images/catalogo-paladin.png) |
|---|---|---|
| ![Ballista card with its starting cover](docs/images/catalogo-ballista.png) | ![Napoleon card with the two ammunition choices](docs/images/catalogo-napoleon.png) | ![Paladin card with normal and heavy shots](docs/images/catalogo-paladin.png) |

Ada has one shell that can dig deeply into the ridge. If she fires it now, Berto may get the first clear shot through the opening. A solid ball saves the shell for later. Moving can make an opponent's last aim useless, but each machine pays a different price for it.

| Machine | Advantage | Trade-off |
|---|---|---|
| Roman ballista | Starts in cover and can keep up a steady pace | Cannot leave its chosen position |
| Model 1857 Napoleon | Choose between a solid ball and a single shell that digs deeper | Repositioning spends the turn |
| M109A6 Paladin | Can reposition and fire a normal shot on the same turn | After a heavy shot it must use a normal shot before firing heavy again |
| [Warwick trebuchet](docs/images/catalogo-trabucco.png) | One delayed boulder can deal three damage | Fixed position, no starting cover, opponent can respond |
| [Hwangja Chongtong](docs/images/catalogo-hwangja.png) | Can rebuild one gap in the ridge | Fixed sled, no starting cover, rebuilding costs a turn |

Each side starts with four points of integrity. Cover absorbs one point on the next hit. Bring your opponent to zero, or keep more integrity at the end of twelve individual turns. Equal scores at the limit give a draw.

### Which shot does Berto remember?

**CPU Correttore** keeps track of its own shots in the current game. Watch the two wind arrows. When the wind changes, the most useful shot to remember might be two attempts back.

1. In **Prepara partita**, choose **C**, **4**, **Enter** on the first row for the trebuchet and **C**, **5**, **Enter** on the second for the Hwangja. Keep Ada on the left and Berto on the right. Press **S**, enter **170343** and confirm.
2. Select **Ravvicinato** deployment, **Tattica** aiming and **Duello**. Set **Strati** to **No**. Use **V** to enable **Due venti**, starting with the upper wind blowing right and the lower wind blowing left, both at 3. On the **Avversario** row, move right twice from **Locale**, past **CPU Classico** to **CPU Correttore**.
3. Choose **Inizia duello**. Press **Space** to launch each **Masso**. Set the angle and power to **67/95**, **5/100**, **67/90** and **67/95**, in that order. Press **Enter** at each result screen, including Berto's. Watch his aim on turns 2 and 4. Which shot would you expect him to change on turn 6?

<details><summary>Compare Berto's four replies</summary>

| Turn | Upper and lower winds | Berto's reply |
|---|---|---|
| 2 | → ← | 65/70 falls short. |
| 4 | ← → | The same shot hits. |
| 6 | → ← | Berto adds five power to the shot from turn 2. At 65/75 he still falls short. |
| 8 | ← → | He repeats the hit from turn 4 at 65/70 and wins 0–2. |

Berto starts each leg and rematch with a clean slate. The short message during aim explains his choice. Press **H** to hide the display.

</details>

**Would he repair the ridge?** From **Vince Berto Riva**, press **↓, ↓, Enter** for **Prepara partita**. Keep the same setup, switch to **Arcade** and start a fresh duel. Throw a **Masso** at **69/94**. After Berto replies, press **Tab** for **Macigno** and launch at **7/100**. Watch what he does before the boulder falls. After the boulder lands on turn 5, use **Esc → Menu → Prepara partita**. On **Schieramento**, press **←** once for **Classico** and repeat the two throws. Keep **CPU Correttore** as your opponent. In the closer deployment Berto repairs the ridge. In the standard deployment he can win before the boulder lands.

[Turn 6](docs/images/correttore-aumento.png) · [Turn 8](docs/images/correttore-ripeti.png) · [Repair](docs/images/correttore-ripara.png)

### Layers

Press **G** in [Prepara partita](docs/images/strati-prepara.png) or click **Strati** under the right machine. The outline of the ridge stays the same. Look for [pale columns of rock](docs/images/strati-panoramica.png) beneath the brown soil. A hit removes less rock than soil. The Hwangja can [restore a gap](docs/images/strati-ripara.png) along with its original materials.

| Soil · Dust and clods | Rock · Angular chips |
|---|---|
| ![A cloud of brown dust on impact.](docs/images/strati-terra-impatto.png) | ![Fragments of stone scatter above the ridge.](docs/images/strati-roccia-impatto.png) |

### Can the low shot get through?

The Paladin has cut a notch in the ridge. Can the Napoleon fire straight through it? Try both arcs before changing the terrain.

1. In **Prepara partita**, use **C**, **3**, **Enter** on the first row for the Paladin and **C**, **2**, **Enter** on the second for the Napoleon. Press **S**, enter **792021** and confirm. Choose **Classico** deployment, **Calmo** wind with **Due venti** off, **Arcade** aiming and **Allenamento** practice. Press **G** to set **Strati** to **Sì**.
2. From the left, use **Tab** to select **Pesante**. Fire at **24/63** (angle/power). At the summary, **Tab** hides or shows the old outline. Compare it with the notch. Press **Enter** to accept.
3. From the right, use **Tab** to select **Palla piena** and fire at **29/63**. Check the first contact and the score. Before accepting, press **R** to replay the same turn at **60/77**.
4. Start a fresh match with the same setup, changing only **Strati** to **No**. Does the lower shot still need more clearance?

<details><summary>Compare the two paths</summary>

With layers on, a lip of rock catches the low shot. Both players keep four points. The higher shot clears the ridge and leaves the Paladin on two. With layers off, the opening is big enough for either shot.

</details>

**For the earlier exercises below, turn Strati off.**

### Hwangja Chongtong

The fifth machine takes its shape from a Korean bronze piece cast in 1587. The red sled and the terrain ability are inventions for the game. See the [bilingual manual](LEGGIMI.md) for the museum entry and the [sprite drawings](tools/hwangja/README.md) for the recoil animation.

| [The fifth card](docs/images/catalogo-hwangja.png) | [Recoil up close](docs/images/hwangja-rinculo-1.png) |
|---|---|
| ![Hwangja on its red sled.](docs/images/catalogo-hwangja.png) | ![The bronze recoils above the runners.](docs/images/hwangja-rinculo-1.png) |

**Ripara cresta** is experimental. Once per sled, through turn 11, press **M** instead of firing. Use **← / →** to [choose a gap](docs/images/cresta-due-destra.png). Press **M** again to cancel or **Space** to rebuild. Only eligible craters on the central ridge can be restored. Both sides can dig through the new ground.

### Who owns the ridge?

You have one turn to stop a falling boulder. Would you give up your shot to put the hill back in its path?

1. In **Prepara partita**, open the first machine with **C** and choose **4**, **Enter** for the trebuchet. On the second machine use **C**, **5**, **Enter** for the Hwangja. Press **S**, enter **170343** and confirm. Choose **Classico** deployment, **Calmo** wind, **Arcade** aiming and **Allenamento** practice. You control both players.
2. Fire **Masso** at **69/87** (angle/power). Look for a notch just to the right of the summit. Press **Enter** to accept. On the right, fire **Palla piena** at **85/100** to leave that notch untouched. Accept again.
3. Back on the left, press **Tab** for **Macigno** and launch at **5/100**. Accept the throw. While the stone hangs in the air, try a shot at **65/75** from the right. At the summary, press **R** before accepting.
4. Now press **M** for **Ripara cresta**. Look at the hatching and the warning for the incoming stone. Press **Space** and accept with **Enter**. What stopped the stone? Try **Masso** at **5/100** from the left, then **R** and **67/100**.

<details><summary>Compare the two replies</summary>

The shot from the right would hit the trebuchet but leave the notch open. Repairing the ridge instead keeps both players at four points. A small lip survives the impact. It catches another low throw, but the higher one clears it.

Try the same opening with **Macigno** at **63/100** on turn three. Will the repair still help?

</details>

| Before the repair | Preview | Impact |
|---|---|---|
| ![A gap opens on the ridge.](docs/images/cresta-bassa-varco.png) | ![Hatching marks the selected ground.](docs/images/cresta-bassa-scelta.png) | ![The stone hits the repaired ridge.](docs/images/cresta-bassa-caduta.png) |

### One turn to respond

The fourth catalog card shows the modern Warwick replica. Its animation follows the counterweight, throwing arm and sling through release and reloading. You can play while the crew winds the arm back.

| [Launch](docs/images/trabucco-lancio.png) | [The defender's decision](docs/images/trabucco-risposta.png) |
|---|---|
| ![The sling releases a stone over Capo Rame.](docs/images/trabucco-lancio.png) | ![The Paladin can move before the boulder falls.](docs/images/trabucco-risposta.png) |

**Masso** lands on your turn and deals two damage on a direct hit. **Tab** selects **Macigno**, available once through turn ten. The stone pauses in flight. A ring marks the threatened position. After the opponent acts, the stone continues with the original wind. It deals three damage if it hits the opponent on the mark, two on any other direct hit. Remaining cover absorbs one point.

Watch the forecast as you plan your reply. Moving away from the mark can reduce the damage or avoid it entirely. Win before the stone lands and the duel ends there. Two trebuchets can have stones in the air together. The first one launched falls first.

**Try the same aim twice.** From a fresh start, press **C**, **4**, **Enter** to give the left player the trebuchet. Select the right player and press **C**, **1**, **Enter** for the ballista. Keep **Cresta 631**, calm wind and the standard positions. In a local duel, set the trebuchet to 67/100 and the ballista to 71/100. Keep both settings for the rest of the match. Repeat the duel, changing only the first throw to **Macigno**.

<details><summary>Compare the two results</summary>

The ballista starts with cover. [Opening with Masso](docs/images/trabucco-masso.png) leaves it enough integrity to win 1–0 on turn four. [Opening with Macigno](docs/images/trabucco-annuncio.png) costs the ballista two points after cover. A regular throw on turn three gives the trebuchet a 2–0 win.

</details>

### Choose the players

Open **Prepara partita** and press **P**, or click either portrait. Pick a face with **1–4**. Press **Tab** to pick for the other seat. Choosing the same face swaps the two players. **Enter** confirms the pair and **Esc** restores the previous one.

Try **3, Tab, 4, Enter** for Nora Sesti against Tito Bruni. Set **Avversario** to **CPU Classico** and choose **Andata e ritorno**. In the first match, look for Tito on the right. When the players swap sides, he opens from the left and the computer still controls him. The portraits react to hits and victories. Each player gets the same capabilities with a given machine.

**Duello rapido** still opens a local match between Ada Ferri and Berto Riva.

| [Player selection](docs/images/volti-coppia.png) | [Tito takes the opening shot](docs/images/volti-ritorno.png) |
|---|---|
| ![Nora and Tito selected for the two seats.](docs/images/volti-coppia.png) | ![Tito opens the second leg from the left.](docs/images/volti-ritorno.png) |

### Four solo challenges

Press **S** at the main menu to open **Sfide**. Choose **1–4**, press **Tab** for a hint or the field preview and press **Enter** to start. Every challenge is available from the outset.

| Player | Decision | Goal |
|---|---|---|
| [Ada](docs/images/sfide-ada.png) | When should the Paladin advance? | Win with at least three integrity points. Fire normal rounds at 9/92 throughout. |
| [Berto](docs/images/sfide-berto.png) | What happens when the wind reverses? | Win by turn seven. Fire the first three stones at 18/83. On the fourth shot, only power may change. |
| [Nora](docs/images/sfide-nora.png) | When should the Napoleon spend its only shell? | Win with at least two points. Stay put and keep 15/75. |
| [Tito](docs/images/sfide-tito.png) | Is it worth using the heavy round against cover? | Win without moving. Fire exactly one heavy round and keep 9/92 for every shot. |

Only committed actions count. Press **Space** or **Enter**, or click **Fuoco** (fire) or **Sposta** (move) to confirm. You can change your mind until you confirm. **Esc** shows the rules and any missed condition. Berto can [win the duel on turn nine](docs/images/sfide-berto-tardi.png) and still miss his deadline. Choose **Riprova** to restart on the same side. Your regular match settings are preserved.

### Set up your own match

- **Prepara partita** lets you choose both machines, terrain, starting positions, wind, movement and aiming assistance. You can play a mirror match or mix eras. A small preview shows where the pieces will start.
- **Terreno** offers five fixed profiles and a generated ridge. Try **Due crinali**, where a first hit may open one ridge while the other still blocks the reply. Pick one of four deployments. You can change the starting positions even with movement disabled.
- **Vento** can be calm, blow in either direction or change in repeatable gusts. Pick one of three strengths. Calm disables the strength control and remembers the previous selection.
- **Arcade** previews the likely impact. **Tattica** shows only the start of the trajectory. The same choice under the same conditions has the same outcome.
- **Allenamento** gives you both sides and disables computer play. At the result screen, press **R** before accepting the shot to recover the previous terrain, resources and wind. Keep your last aim and change just one decision. A competitive duel has no individual retries.
- **Ripeti identica** restores the starting conditions. **Rivincita** swaps sides. Try the same pair of machines in both directions before judging the matchup.

Try the [three ways to play on one hill](docs/field-guide.md#english) or the separate [pencil-and-paper game](docs/duel.md#english). The paper version uses fixed distances and heights. The digital version lets you choose your angle and power.

### Two winds

Press **V** in [Prepara partita](docs/images/venti-prepara.png) to turn on **Due venti**. Use **← / →** on **Vento** to choose which way each current starts. **Intensità** sets the strength to 3, 5 or 8. Press **V** again to restore your previous wind settings.

The currents flow in opposite directions and both reverse every two turns. The arrows at the sides mark their boundary, 500 pixels below the top of the world. Watch a high shot cross the boundary twice. A low shot can stay in the same current all the way. Pan, zoom or [hide the panels with H](docs/images/venti-pulita.png) without changing the flight.

A [trebuchet](#one-turn-to-respond) can have a **Macigno** in the air when the wind turns. Check **LANCIO** for the winds that still apply to the incoming boulder. The panel at the top shows the winds for your reply.

![Two opposing currents over the valley](docs/images/venti-panorama.png)

### The turn three challenge

The shot that hit on turn one falls short on turn three. You still have the same angle and power. Look at the arrows above the ridge before changing either.

1. From a fresh start, open **Prepara partita**. Press **S**, enter **170343** and confirm. Press **V** for **Due venti**, set **Modalità** to **Allenamento** and keep the default machines and positions. Check that the top arrow points right and the bottom arrow points left, both at strength **3**.
2. You control both players. Press **Tab** to load **Palla piena** on Ada's Napoleon. Set the angle to **65** and power to **70**. Fire with **Space** and accept with **Enter**. Berto's Paladin has two points left. Use **Normale** at **75/87** for Berto and accept his shot.
3. Check both arrows on turn three. Fire again with Ada's original settings. Press **R** at the result screen to retry. Can you finish the duel this turn by changing only the angle?

<details><summary>See one solution</summary>

The winds reverse after each pair of turns. Ada's high shot now spends most of its flight fighting the upper wind. Hold **Shift** and tap **↓** seven times to go from 65 to 30. Keep power at 70. This shot stays in the lower wind and clears the ridge for a 4–0 win.

| Turn one · High arc | Turn three · Same aim, short of the target | Retry · Low arc |
|---|---|---|
| ![The upper wind carries the ball right.](docs/images/venti-alto.png) | ![A new crater just past the ridge.](docs/images/venti-corto.png) | ![The lower wind carries the ball over the tip.](docs/images/venti-cambio.png) |

Try reversing the starting arrows on the **Vento** row. On the same hill, open with 30/70 and switch to 65/70 on turn three.

</details>

### Two legs on the same ridge

In **Prepara partita**, set **Modalità** to **Andata e ritorno** and choose **Inizia serie**. Pick a friend or the computer. After the first leg, the players swap seats. The machines stay on their platforms. The original ground, wind sequence, ammunition and cover return, so both players get to open with the same machine under the same conditions.

Each player scores their remaining integrity at the end of each leg. The higher total wins. If Ada wins the first leg 1–0, Berto can draw the series by winning the return leg by one point, or take it by winning by two or more. After a 4–0 loss, only a 4–0 win can save a draw. **Nuova serie** starts both scores at zero.

| [Half-time · Intervallo](docs/images/serie-intervallo.png) | [Return leg · Ritorno](docs/images/serie-ritorno.png) |
|---|---|
| ![Berto needs a two-point margin to win the series.](docs/images/serie-intervallo.png) | ![Berto opens the return leg with the Napoleon.](docs/images/serie-ritorno.png) |

### The turn nine challenge

1. Start a fresh session. Open **Prepara partita**, press **S**, type **000358** and press **Enter**. Change only **Avversario** to **CPU Classico**. Leave **Modalità** on **Duello** for the first attempt.
2. Fire with **Space** and accept each turn with **Enter**. Keep Ada's initial settings. On turn eight, Berto digs under the Napoleon's wheel. At the start of turn nine, press **2** for a close look. The barrel still aims relative to the horizon, but the shot starts lower.
3. Press **1** to see the duel again. Try the shot unchanged. Then choose **Ripeti identica** and make just one adjustment on turn nine.

<details>
<summary>Show the two tested outcomes</summary>

With no adjustment Ada hits the ridge and [loses 0–1 on turn ten](docs/images/sfida-000358-sconfitta.png). On the second run, tap ↑ once on turn nine to change the angle from 15 to 16. Leave power at 75. [Ada wins 1–0 immediately](docs/images/sfida-000358-vittoria.png).

</details>

| [Initial aim · Mira iniziale](docs/images/sfida-000358-prima.png) | [One tap · Una tacca](docs/images/sfida-000358-correzione.png) |
|---|---|
| ![Ada aims from the floor of the crater on turn nine.](docs/images/sfida-000358-prima.png) | ![The same shot with one extra degree of elevation.](docs/images/sfida-000358-correzione.png) |

**Share a ridge.** Try **111111** for a low pass. All one million six-digit codes give distinct central profiles in generator version 1. The platforms and backdrop stay fixed. Generated **000631** differs from the original **Cresta 631**. To reproduce a match after quitting, keep the code, settings and moves. The game does not save them to disk.

### Explore the valley

In **Prepara partita**, press **D** for the Dolomites or **R** for Capo Rame. You can also click a postcard. The gold diamond marks the backdrop for both players. The terrain, wind and shots stay the same. Look for the harbor in the west and a watchtower on the eastern cliffs. Restarting the game restores the Dolomites.

![The full coastline at half scale.](docs/images/costa-panorama.png)

The world spans **1920 × 1080 pixels**. The game draws a **960 × 540 frame with an indexed palette of 256 colors**. Zoom out to see the valley, drag across the ridge or zoom in over a wheel. Camera position does not change aim, wind or collision.

![The wide view of the valley, including the castle, lake, two positions and the central ridge.](docs/images/panorama.png)

| [Set up a match · Prepara partita](docs/images/prepara.png) | [Play the computer · Sfida il computer](docs/images/computer.png) | [Close view · Dettaglio](docs/images/napoleon.png) |
|---|---|---|
| ![Match setup](docs/images/prepara.png) | ![Berto takes aim](docs/images/computer.png) | ![Napoleon sprite up close](docs/images/napoleon.png) |

### What is still in development

All five machines use fictional game values. The computer's choices in matches with a trebuchet are experimental. Work continues on balance, weather, terrain materials and catalog entries. Play is local only.

**Known limits.** Units settle without sliding or tipping over. A projectile has a visible radius, so its edge can make contact before its center reaches a machine. In the [wide view](docs/images/seme-contatto.png) the smaller sprites follow the same aiming angle. The trebuchet's fixed structure counts for collisions. Its swinging arm and rope do not. A series lasts only for the current session.

The [second alpha's turn seven challenge](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/blob/v0.1.0-alpha.2/README.md#the-turn-seven-challenge) uses the earlier collision rules. The same inputs can give different results in this build.

## Italiano

**Due avversari, una cresta. Chi sfrutterà per primo il varco?**

Scorched Earth Advanced è un gioco indipendente di artiglieria a turni ispirato all'immediatezza dei duelli per MS-DOS. Scegli il pezzo, osserva il paesaggio e passa i comandi a un amico oppure affronta il computer. Ogni colpo può aprire un varco per entrambi.

**Alfa giocabile · v0.1.0-alpha.9** — Versione nativa per Linux x86-64 in C++20 e SDL3. L'interfaccia è in italiano. Il gioco funziona offline con grafica ed effetti sonori propri.

**Novità della nona alfa** — Prova [CPU Correttore](#quale-tiro-ricorda-berto). Quando ritrova gli stessi venti, Berto può correggere un tiro corto o ripetere un centro. Durante la mira osserva il segno accanto al nome.

**Tempo CPU nella [versione compilata dai sorgenti](#build--compilazione)** — Premi **F3** in [preparazione](docs/images/tempo-prepara.png) o in partita per scegliere un secondo, tre secondi o **Manuale**. In [modalità manuale](docs/images/tempo-aumento.png) puoi spostare e ingrandire la visuale mentre il computer mira. Premi **Invio** o fai clic su **Invio / Via** per farlo agire. Il pacchetto Linux della nona alfa conserva l’attesa di un secondo.

![Il faro di Capo Rame al tramonto e la scelta del paesaggio.](docs/images/costa-prepara.png)

### Prima partita

1. Scarica [l'archivio Linux e la sua impronta SHA-256](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/releases/tag/v0.1.0-alpha.9). Estrai la cartella intera mantenendo `assets` accanto a `ScorchedEarthAdvanced`.
2. Avvia `./ScorchedEarthAdvanced` dalla cartella estratta. Occorrono un desktop grafico, SDL 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Il sistema di riferimento è Debian 13. L'audio è facoltativo.
3. Seleziona **Duello rapido** per giocare in due sullo stesso computer. Lascia la mira iniziale e premi **Spazio**. Dopo l'esplosione confronta la cresta con il vecchio profilo usando **Tab**. Con **Invio** passi la mano.
4. Per giocare da solo apri **Prepara partita**. Sulla riga **Avversario**, da **Locale** premi **→** una volta per **CPU Classico** o due per [CPU Correttore](docs/images/correttore-prepara.png). Il computer guida il secondo concorrente anche a lati invertiti. Le sfide usano sempre CPU Classico.

### La prima scelta

Premi **C** nel menu principale o in preparazione per aprire il **Catalogo**. Sfoglia le schede con la rotella, le frecce o i tasti **1–5**. Confronta danni, raggio dello scavo e costo della manovra per [ballista](docs/images/catalogo-ballista.png), [Napoleon](docs/images/catalogo-napoleon.png), [Paladin](docs/images/catalogo-paladin.png), [trabucco](docs/images/catalogo-trabucco.png) e [Hwangja](docs/images/catalogo-hwangja.png). **Tab** cambia il destinatario, **Invio** assegna il pezzo visibile ed **Esc** annulla.

Premi **F** per fissare una scheda, sfogliane altre e premi di nuovo **F** per tornare alla prima e togliere il segnalibro. Prova **5, F, 1**. Il [segnalibro sul 5](docs/images/hwangja-torna.png) indica lo Hwangja. Il triangolo e il pulsante di conferma indicano la ballista. Premi **F** per rivedere lo Hwangja.

Ada ha una sola granata capace di scavare a fondo. Se la usa subito, il primo a sfruttare il passaggio potrebbe essere Berto. Con la palla piena conserva la granata per dopo. Uno spostamento può vanificare la mira precedente dell'avversario, ma ogni mezzo paga un prezzo diverso.

| Sistema | Vantaggio | Rinuncia |
|---|---|---|
| Ballista romana | Inizia al riparo e mantiene un ritmo costante | Rimane sulla piazzola scelta |
| Napoleon modello 1857 | Sceglie fra la palla piena e un'unica granata che scava più a fondo | Per cambiare posizione rinuncia al tiro |
| M109A6 Paladin | Può muoversi e usare il tiro normale nello stesso turno | Dopo il tiro pesante deve effettuare un tiro normale prima di poterlo ripetere |
| Trabucco di Warwick | Il Macigno può infliggere tre danni | Rimane fermo, parte senza riparo e lascia al rivale un turno di risposta |
| Hwangja Chongtong | Può riparare una breccia nella cresta | Slitta fissa, nessun riparo iniziale, riparare costa un turno |

Ogni lato parte con quattro punti d'integrità. Il riparo assorbe un punto al prossimo centro. Vince chi azzera l'avversario o conserva più integrità al termine di dodici turni individuali. A parità si pareggia.

### Quale tiro ricorda Berto?

**CPU Correttore** ricorda i propri tiri nella partita in corso. Osserva le due frecce del vento. Quando le correnti si invertono, la mira più utile può risalire a due tentativi prima.

1. In **Prepara partita** scegli **C**, **4**, **Invio** sulla prima riga per il trabucco e **C**, **5**, **Invio** sulla seconda per lo Hwangja. Lascia Ada a sinistra e Berto a destra. Premi **S**, digita **170343** e conferma.
2. Scegli schieramento **Ravvicinato**, mira **Tattica** e modalità **Duello**. Lascia **Strati** su **No**. Con **V** attiva **Due venti** e parti col vento alto verso destra e quello basso verso sinistra, entrambi a 3. Sulla riga **Avversario**, da **Locale** premi due volte la freccia destra per passare da **CPU Classico** a **CPU Correttore**.
3. Scegli **Inizia duello**. Premi **Spazio** per ciascun lancio del **Masso**. Imposta angolo e forza nell’ordine **67/95**, **5/100**, **67/90** e **67/95**. Premi **Invio** dopo ogni riepilogo, compresi quelli di Berto. Osserva la sua mira al secondo e al quarto turno. Quale dei due tiri ti aspetti che corregga al sesto?

<details><summary>Confronta le quattro risposte di Berto</summary>

| Turno | Vento alto e basso | Risposta di Berto |
|---|---|---|
| 2 | → ← | Il tiro a 65/70 è corto. |
| 4 | ← → | Con la stessa mira fa centro. |
| 6 | → ← | Berto aggiunge cinque punti di forza al tiro del secondo turno. A 65/75 è ancora corto. |
| 8 | ← → | Ripete il centro del quarto turno a 65/70 e vince 0–2. |

A ogni manche e rivincita Berto riparte senza ricordi. Durante la mira una breve frase spiega la sua scelta. Con **H** puoi nascondere le indicazioni.

</details>

**Gli conviene riparare la cresta?** Da **Vince Berto Riva** premi **↓, ↓, Invio** per tornare a **Prepara partita**. Passa alla mira **Arcade** e avvia un nuovo duello lasciando il resto invariato. Lancia un **Masso** a **69/94**. Dopo la risposta di Berto premi **Tab** per il **Macigno** e lancialo a **7/100**. Guarda cosa fa Berto prima della caduta. Dopo la caduta al turno 5 scegli **Esc → Menu → Prepara partita**. Su **Schieramento** premi **←** una volta per scegliere **Classico** e ripeti i due lanci. Lascia **CPU Correttore** come avversario. A distanza ravvicinata Berto ripara la cresta. Con lo schieramento classico riesce a vincere prima che cada la pietra.

[Turno 6](docs/images/correttore-aumento.png) · [Turno 8](docs/images/correttore-ripeti.png) · [Riparazione](docs/images/correttore-ripara.png)

### Strati

Premi **G** in [Prepara partita](docs/images/strati-prepara.png) o fai clic su **Strati** sotto il mezzo di destra. Il profilo della cresta rimane lo stesso. Cerca le [colonne di roccia chiara](docs/images/strati-panoramica.png) sotto la terra bruna. A parità di colpo lo scavo nella roccia è meno profondo. Lo Hwangja può [colmare una breccia](docs/images/strati-ripara.png) restituendo anche i materiali originari.

| Terra · Polvere e zolle | Roccia · Schegge spigolose |
|---|---|
| ![Una nuvola di polvere bruna all'impatto.](docs/images/strati-terra-impatto.png) | ![Frammenti di pietra sopra la cresta.](docs/images/strati-roccia-impatto.png) |

### Il tiro basso trova un varco?

Il Paladin ha aperto una breccia nella cresta. La palla del Napoleon riuscirà a passarci? Prova entrambi gli archi prima di cambiare il terreno.

1. In **Prepara partita**, sulla prima riga premi **C**, **3**, **Invio** per il Paladin. Sulla seconda premi **C**, **2**, **Invio** per il Napoleon. Premi **S**, digita **792021** e conferma. Scegli schieramento **Classico**, vento **Calmo** con **Due venti** disattivato, mira **Arcade** e modalità **Allenamento**. Con **G** imposta **Strati** su **Sì**.
2. Da sinistra usa **Tab** per selezionare il **Pesante**. Tira a **24/63** (angolo/forza). Nel riepilogo **Tab** nasconde o mostra il vecchio profilo. Confrontalo con la breccia. Accetta con **Invio**.
3. Da destra seleziona **Palla piena** con **Tab** e tira a **29/63**. Osserva il primo contatto e il punteggio. Prima di accettare, premi **R** per ripetere lo stesso turno a **60/77**.
4. Riparti con le stesse impostazioni, cambiando solo **Strati** in **No**. Il tiro basso trova ancora un ostacolo?

<details><summary>Confronta i due percorsi</summary>

Con gli strati attivi un piccolo spigolo di roccia ferma il tiro basso. Entrambi conservano quattro punti. Il tiro alto scavalca la cresta e lascia il Paladin a due. Con gli strati disattivati la breccia è abbastanza ampia per entrambi i tiri.

</details>

**Per ripetere gli esercizi delle versioni precedenti qui sotto, disattiva Strati.**

### Lo Hwangja Chongtong

Il quinto pezzo si ispira a un bronzo coreano fuso nel 1587. La slitta vermiglia e la possibilità di riparare il terreno sono invenzioni del gioco. Il [manuale bilingue](LEGGIMI.md) riporta la fonte museale. Nei [disegni dello sprite](tools/hwangja/README.md) puoi seguire le fasi del rinculo.

| [La quinta scheda](docs/images/catalogo-hwangja.png) | [Il rinculo da vicino](docs/images/hwangja-rinculo-1.png) |
|---|---|
| ![Lo Hwangja sulla slitta vermiglia.](docs/images/catalogo-hwangja.png) | ![Il bronzo arretra sopra i pattini.](docs/images/hwangja-rinculo-1.png) |

**Ripara cresta** è una mossa sperimentale. Una volta per slitta, entro il turno 11, premi **M** al posto del tiro. Usa **← / →** per [scegliere una breccia](docs/images/cresta-due-destra.png). Premi di nuovo **M** per annullare o **Spazio** per riparare. Puoi colmare solo gli scavi idonei sulla cresta centrale. Entrambi i giocatori possono scavare di nuovo il terreno recuperato.

### Di chi è la cresta?

Hai un turno per fermare il Macigno in arrivo. Rinunceresti al tiro per ricostruire la cresta lungo il suo percorso?

1. In **Prepara partita**, sulla prima riga premi **C**, **4**, **Invio** per il trabucco. Sulla seconda premi **C**, **5**, **Invio** per lo Hwangja. Premi **S**, digita **170343** e conferma. Scegli schieramento **Classico**, vento **Calmo**, mira **Arcade** e modalità **Allenamento**. Controlli entrambi i lati.
2. Lancia il **Masso** a **69/87** (angolo/forza). Cerca l'incavo appena a destra della cima. Accetta con **Invio**. Da destra tira la **Palla piena** a **85/100** per lasciare intatto il varco. Accetta di nuovo.
3. Di nuovo a sinistra, premi **Tab** per il **Macigno** e lancialo a **5/100**. Accetta il lancio. Mentre la pietra è in aria prova il tiro da destra a **65/75**. Nel riepilogo premi **R** prima di accettare.
4. Ora premi **M** per **Ripara cresta**. Osserva il tratteggio e l'avviso della pietra in arrivo. Premi **Spazio** e accetta con **Invio**. Dove si è fermata la pietra? Da sinistra prova il **Masso** a **5/100**, poi premi **R** e riprova a **67/100**.

<details><summary>Confronta le due risposte</summary>

Il tiro da destra colpirebbe il trabucco lasciando aperto il varco. Riparando la cresta entrambi restano a quattro punti. Dopo l'impatto rimane un piccolo rialzo. Basta a fermare un altro lancio basso, ma quello alto lo supera.

Ripeti l'apertura cambiando solo il lancio del **Macigno** al terzo turno. Con **63/100** ti conviene ancora riparare?

</details>

| Prima della riparazione | Anteprima | Impatto |
|---|---|---|
| ![Si apre un varco nella cresta.](docs/images/cresta-bassa-varco.png) | ![Il tratteggio evidenzia la terra selezionata.](docs/images/cresta-bassa-scelta.png) | ![Il Macigno si ferma sul rilievo recuperato.](docs/images/cresta-bassa-caduta.png) |

### Un turno per rispondere

La quarta scheda del catalogo presenta la replica moderna di Warwick. Segui il contrappeso, il braccio e la fionda fino al distacco della pietra. Durante la ricarica dell'argano la partita prosegue.

| La scelta del lanciatore | Il turno della caduta |
|---|---|
| ![Il primo avviso sul campo costiero.](docs/images/trabucco-annuncio.png) | ![La pietra ricade sul campo delle Dolomiti.](docs/images/trabucco-caduta.png) |

Il **Masso** arriva nel turno di lancio e vale due danni sul centro. Con **Tab** scegli il **Macigno**, disponibile una volta entro il turno dieci. La pietra rimane sospesa e un anello indica la piazzola minacciata. Dopo la risposta del rivale riprende il volo col vento del lancio. Infligge tre danni se colpisce il rivale rimasto sul segno, due su ogni altro centro. Il riparo ancora disponibile assorbe un punto.

Osserva come cambia la previsione mentre prepari la risposta. Spostarti può ridurre il danno o evitare del tutto il colpo. Se vinci prima della caduta, la partita finisce lì. [Due trabucchi](docs/images/trabucco-serie.png) possono avere entrambi una pietra in volo. Cade per prima quella lanciata per prima.

**Prova due volte con la stessa mira.** Da un nuovo avvio premi **C**, **4**, **Invio** per il trabucco a sinistra. Seleziona il concorrente di destra e premi **C**, **1**, **Invio** per la ballista. Mantieni **Cresta 631**, calma e schieramento classico. In duello locale imposta 67/100 sul trabucco e 71/100 sulla ballista. Conserva la mira dei due pezzi fino alla fine. Ripeti la partita cambiando soltanto il primo tiro in **Macigno**.

<details><summary>Confronta i due risultati</summary>

La ballista parte al riparo. [Aprendo col Masso](docs/images/trabucco-masso.png) le rimane abbastanza integrità per vincere 1–0 al quarto turno. [Aprendo col Macigno](docs/images/trabucco-annuncio.png) le togli due punti anche dopo il riparo. Al turno tre il Masso basta al trabucco per vincere 2–0.

</details>

### Scegli i concorrenti

In **Prepara partita** premi **P** o fai clic su uno dei due ritratti. Scegli un volto con **1–4** e premi **Tab** per passare all'altra postazione. Se scegli un volto già assegnato, i due concorrenti si scambiano. **Invio** conferma la coppia ed **Esc** ripristina la precedente.

Prova **3, Tab, 4, Invio** per schierare Nora Sesti contro Tito Bruni. Imposta **Avversario** su **CPU Classico** e scegli **Andata e ritorno**. All'andata trovi Tito sulla destra. Al ritorno apre lui da sinistra, sempre guidato dal computer. I ritratti reagiscono ai colpi e alla vittoria. A parità di mezzo, ogni concorrente ha le stesse possibilità.

**Duello rapido** continua ad aprire una partita locale tra Ada Ferri e Berto Riva.

![I quattro concorrenti e la scelta di Nora e Tito.](docs/images/volti-coppia.png)

### Quattro sfide in solitaria

Nel menu principale premi **S** per aprire **Sfide**. Scegli con **1–4**, alterna anteprima del campo e indizio con **Tab** e premi **Invio** per iniziare. Puoi affrontarle in qualsiasi ordine.

| Concorrente | Decisione | Obiettivo |
|---|---|---|
| [Ada](docs/images/sfide-ada.png) | Quando conviene avanzare con il Paladin? | Vinci con almeno tre tacche. Usa sempre il Normale a 9/92. |
| [Berto](docs/images/sfide-berto.png) | Come cambia il tiro quando si inverte il vento? | Vinci entro il turno sette. Lancia le prime tre pietre a 18/83. Al quarto tiro puoi cambiare solo la forza. |
| [Nora](docs/images/sfide-nora.png) | Quando conviene usare l'unica granata del Napoleon? | Vinci con almeno due tacche. Resta in posizione e mantieni 15/75. |
| [Tito](docs/images/sfide-tito.png) | Vale la pena usare il Pesante contro il riparo? | Vinci senza avanzare. Lancia esattamente un Pesante e mantieni 9/92 per tutti i tiri. |

Contano solo le azioni confermate con **Spazio**, **Invio** o un clic su **Fuoco** o **Sposta**. Prima di confermare puoi cambiare mira o annullare una manovra. **Esc** mostra le regole e l'eventuale condizione mancata. Berto può [vincere il duello al nono turno](docs/images/sfide-berto-tardi.png) e mancare il limite della sfida. Con **Riprova** ricominci dallo stesso lato per tentare di anticipare la vittoria. Le impostazioni della partita personale restano disponibili.

| La prima scelta di Ada | Il vento di Berto |
|---|---|
| ![La scheda di Ada mostra il terreno iniziale.](docs/images/sfide-ada.png) | ![L'indizio per Berto si apre con Tab.](docs/images/sfide-berto.png) |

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

### Due venti

Premi **V** in [Prepara partita](docs/images/venti-prepara.png) per attivare **Due venti**. Sulla riga **Vento** usa **← / →** per scegliere il verso iniziale delle correnti. Alla voce **Intensità** puoi scegliere fra 3, 5 e 8. Premi di nuovo **V** per ripristinare il vento precedente.

Le correnti soffiano in direzioni opposte e si invertono ogni due turni. Le frecce ai lati della valle indicano la quota che le separa, 500 pixel sotto il bordo superiore del mondo. Segui un tiro alto mentre attraversa il confine in salita e in discesa. Un tiro basso può restare nella stessa corrente fino all'impatto. Puoi spostare la vista, cambiare zoom o [nascondere i pannelli con H](docs/images/venti-pulita.png) senza alterare il volo.

Quando cambia il vento, il **Macigno** del [trabucco](#un-turno-per-rispondere) può essere ancora in aria. La targa **LANCIO** ricorda le correnti che accompagnano la pietra in arrivo. Il pannello in alto mostra quelle che incontrerai nella tua risposta.

![Due correnti opposte sopra la valle](docs/images/venti-panorama.png)

### La sfida del terzo turno

Al primo turno fai centro. Al terzo, con la stessa mira, la palla cade corta. Prima di correggere il tiro osserva le due frecce sopra la cresta.

1. Da un nuovo avvio apri **Prepara partita**. Premi **S**, digita **170343** e conferma. Premi **V** per attivare **Due venti**, scegli **Allenamento** alla voce **Modalità** e lascia invariati mezzi e schieramento. La freccia in alto deve puntare a destra, quella in basso a sinistra. Entrambe indicano **3**.
2. Controlli entrambi i concorrenti. Con il Napoleon di Ada premi **Tab** per caricare la **Palla piena**. Imposta angolo **65** e forza **70**. Spara con **Spazio** e accetta con **Invio**. Al Paladin di Berto restano due tacche. Con Berto rispondi con il **Normale** a **75/87** e conferma.
3. Al turno tre controlla le frecce. Ripeti il tiro di Ada con la mira iniziale. Nel riepilogo premi **R** per riprovare. Riesci a chiudere il duello in questo turno cambiando soltanto l'angolo?

<details><summary>Scopri una soluzione</summary>

Le correnti si invertono ogni due turni. Sul vecchio arco la palla ora passa gran parte del volo controvento. Tieni premuto **Maiuscole** e premi **↓** sette volte per passare da 65 a 30. Mantieni la forza a 70. La palla resta nella corrente bassa, supera la cresta e Ada vince 4–0.

| Turno uno · Arco alto | Turno tre · Stessa mira, tiro corto | Riprova · Arco basso |
|---|---|---|
| ![Il vento in alto spinge la palla a destra.](docs/images/venti-alto.png) | ![Un cratere appena oltre la cresta.](docs/images/venti-corto.png) | ![Il vento in basso porta la palla appena sopra la punta.](docs/images/venti-cambio.png) |

Prova a invertire le frecce iniziali sulla riga **Vento**. Sulla stessa collina apri con 30/70 e passa a 65/70 al terzo turno.

</details>

### Andata e ritorno

In **Prepara partita**, scegli **Modalità → Andata e ritorno** e premi **Inizia serie**. Puoi affrontare un amico o il computer. Al ritorno vi scambiate i posti. I mezzi restano sulle piazzole. Il terreno torna intatto e ripartono la stessa sequenza di vento, le scorte e i ripari iniziali. Entrambi avrete così l'occasione di aprire con lo stesso pezzo.

Ogni concorrente somma l'integrità che conserva alla fine di ciascuna manche. Se Ada vince l'andata 1–0, a Berto basta vincere il ritorno di un punto per pareggiare la serie. Con due punti di scarto la vince. Dopo una sconfitta per 4–0, soltanto un 4–0 a favore può salvare il pareggio. **Nuova serie** azzera i punteggi.

| [Preparazione](docs/images/serie-prepara.png) | [Vittoria in rimonta](docs/images/serie-risultato.png) | [Serie pari](docs/images/serie-pari.png) |
|---|---|---|
| ![Selezione della serie su 000358.](docs/images/serie-prepara.png) | ![Berto rimonta e vince 4–1.](docs/images/serie-risultato.png) | ![I concorrenti chiudono sul 4–4.](docs/images/serie-pari.png) |

### La sfida del nono turno

1. Avvia il gioco, apri **Prepara partita**, premi **S**, digita **000358** e premi **Invio**. Cambia soltanto **Avversario** in **CPU Classico**. Per la prima prova lascia **Modalità** su **Duello**.
2. Spara con **Spazio** e accetta ogni turno con **Invio**. Mantieni la mira iniziale di Ada. All'ottavo turno Berto scava sotto la ruota del Napoleon. All'inizio del nono premi **2** per osservare il pezzo da vicino. L'angolo di tiro resta riferito all'orizzonte, ma il colpo parte più in basso.
3. Premi **1** per tornare alla vista del duello. Prova il tiro senza modifiche. Scegli poi **Ripeti identica** e cambia una sola regolazione al nono turno.

<details>
<summary>Mostra gli esiti delle due prove</summary>

Senza correzioni Ada colpisce la cresta e [perde 0–1 al decimo turno](docs/images/sfida-000358-sconfitta.png). Alla seconda partita, al nono turno, premi ↑ una volta per portare l'angolo da 15 a 16. Lascia la forza a 75. [Ada vince subito 1–0](docs/images/sfida-000358-vittoria.png).

</details>

**Condividi una cresta.** Prova **111111** per un passo aperto. Nella versione 1 del generatore il milione di codici produce altrettanti profili centrali distinti. Le piazzole e il fondale restano fissi. Il seme **000631** crea un rilievo diverso dalla **Cresta 631** originale. Per ripetere una partita dopo aver chiuso il gioco annota anche impostazioni e mosse. Il programma non le salva su disco.

| [Preview · Anteprima di 792021](docs/images/seme-792021.png) | [Close deployment · Schieramento ravvicinato](docs/images/seme-duello.png) |
|---|---|
| ![Una guglia al centro del campo generato.](docs/images/seme-792021.png) | ![La stessa guglia con i due mezzi vicini e il vento a raffiche.](docs/images/seme-duello.png) |

*Seed 792021 with close deployment and strong gusts.*<br>
*Seme 792021 con schieramento ravvicinato e raffiche di intensità 3.*

### Esplora la valle

In **Prepara partita** premi **D** per le Dolomiti o **R** per Capo Rame. Puoi anche fare clic su una cartolina. Il rombo dorato indica la scelta comune ai due giocatori. Terreno, vento e tiri restano invariati. Cerca il porto a ponente e la torre di guardia sulle scogliere a levante. Al riavvio ritrovi le Dolomiti.

![La costa di Capo Rame in panoramica.](docs/images/costa-panorama.png)

Il mondo misura **1920 × 1080 pixel**. Il gioco disegna un fotogramma di **960 × 540 pixel con una palette indicizzata di 256 colori**. Allontanati per vedere tutta la valle, trascina la vista sopra la cresta o avvicinati ai raggi della ruota. La visuale lascia invariati mira, vento e collisioni.

![Dai bracci della ballista ai cingoli del Paladin, i tre mezzi sono disegnati a due scale.](tools/sprite/tavola.png)

### Sviluppi in corso

I cinque mezzi usano valori di fantasia. Le scelte del computer nelle partite con il trabucco sono sperimentali. Prosegue il lavoro su bilanciamento, meteo, materiali del terreno e schede del catalogo. Si gioca in locale.

**Limiti noti.** I pezzi si assestano senza scivolare o ribaltarsi. Il bordo del proiettile può toccare il mezzo prima del suo centro. In [panoramica](docs/images/seme-contatto.png) le miniature seguono lo stesso alzo. Per il trabucco conta la struttura fissa. Il braccio oscillante e la corda sono esclusi dalle collisioni. La serie rimane in memoria solo durante la sessione.

La [sfida del settimo turno della seconda alfa](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/blob/v0.1.0-alpha.2/README.md#la-sfida-del-settimo-turno) usa le regole di collisione precedenti. In questa versione gli stessi comandi possono dare esiti diversi.

## Controls · Comandi

| Keys / Tasti | English | Italiano |
|---|---|---|
| C · 1–5 · Tab | Open catalog · Pick a card · Switch player | Apri catalogo · Scegli scheda · Cambia giocatore |
| F | Catalog, bookmark a card, return or clear | Catalogo, fissa una scheda, torna o libera |
| S · 1–4 · Tab · Enter | Main menu, challenges · Pick player · Hint · Start | Menu principale, sfide · Scegli concorrente · Indizio · Inizia |
| P · 1–4 · Tab · Enter | Setup, portraits · Pick player · Switch seat · Confirm | Preparazione, ritratti · Scegli concorrente · Cambia lato · Conferma |
| D / R | Setup, Dolomites / Capo Rame | Preparazione, Dolomiti / Capo Rame |
| V | Setup, enable Two winds or restore previous wind | Preparazione, attiva Due venti o ripristina il vento precedente |
| G | Setup, toggle rock layers | Preparazione, attiva o disattiva Strati |
| S · R · Enter / Esc | In setup, open seed editor · Random seed in editor · Apply / cancel | In preparazione, apri editor del seme · Estrai a caso nell'editor · Applica / annulla |
| Delete · Backspace | Zero selected digit · Step back and zero a digit | Azzera cifra · Arretra e azzera una cifra |
| ↑ ↓ · ← → | Elevation · Power | Angolo · Forza |
| Shift + arrows | Change by five | Modifica di cinque unità |
| Tab | Change shot or compare ground after a shot | Cambia tiro o confronta il terreno dopo il colpo |
| M · Space | Plan or cancel a move or repair · Confirm action | Prepara o annulla manovra o riparazione · Conferma |
| R · Enter | Retry in practice · Accept result | Riprova in Allenamento · Accetta l'esito |
| WASD · Drag | Pan the camera | Sposta la visuale |
| Wheel · + / − | Zoom at pointer · Zoom at center | Zoom sul puntatore · Zoom al centro |
| 0 · 1 · 2 · 3 | Valley · Duel · Left unit · Right unit | Valle · Duello · Pezzo sinistro · Pezzo destro |
| H · F1 · F2 | Panels · Help · Sound effects | Pannelli · Guida · Effetti sonori |
| F3 · Enter / Invio | Source build · Change CPU timing · Confirm in manual mode | Versione dai sorgenti · Cambia Tempo CPU · Conferma in Manuale |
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

[Trebuchet animation and sprite sources · Animazione e sorgenti del trabucco](tools/warwick/README.md)

[Portraits · Ritratti](tools/portraits/README.md) · [Capo Rame](tools/capo-rame/) · [Ada's result · Risultato di Ada](docs/images/sfide-ada-vinta.png)

The vehicles are original indexed sprites drawn separately for two viewing distances. Compare the [wheel spokes at both scales](docs/images/napoleon-pixel-study.png). The [initial visual concept](docs/images/first-impact-concept.png) was made with image generation during preproduction. In-game graphics come from the pixel-art tools in this repository. Four original sound effects were created with Sound and prepared for offline playback.

Gli sprite originali dei mezzi sono disegnati separatamente a due scale. Confronta [i raggi delle ruote nelle due versioni](docs/images/napoleon-pixel-study.png). Il [primo bozzetto](docs/images/first-impact-concept.png) è stato realizzato con generazione di immagini in preproduzione. La grafica del programma proviene dagli strumenti di pixel art inclusi in questo repository. I quattro effetti originali sono stati creati con Sound e preparati per la riproduzione offline.

## Feedback · Segnalazioni

[Open an issue · Apri una segnalazione](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/issues)

Include the version, operating system, fixed field or six-digit seed, deployment, two machines, wind, turn number and last action. A screenshot before and after the shot helps distinguish a camera issue from a change in terrain.

Indica versione, sistema operativo, campo fisso o seme di sei cifre, schieramento, mezzi, vento, turno e ultima azione. Due immagini prima e dopo il colpo aiutano a distinguere un problema di visuale da un cambiamento del terreno.

## License · Licenza

This independent project is distributed under the [GNU General Public License, version 3](LICENSE) (`GPL-3.0-only`). It does not include the original *Scorched Earth* executable, data or artwork.

Questo progetto indipendente è distribuito con [licenza GNU GPL versione 3](LICENSE) (`GPL-3.0-only`). L'eseguibile, i dati e la grafica dello *Scorched Earth* originale sono esclusi dal progetto.

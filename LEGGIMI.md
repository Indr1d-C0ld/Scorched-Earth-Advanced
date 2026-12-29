# Scorched Earth Advanced · v0.1.0-alpha.6

## Avvio

Su Linux x86-64 estrai tutta la cartella e avvia `./ScorchedEarthAdvanced`. Conserva `assets` accanto all'eseguibile. Sono necessari un desktop grafico, SDL3 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Riferimento per questa build, Debian 13 con `libsdl3-0`, `libpng16-16t64`, `libstdc++6` e `libc6`. L'audio è facoltativo. Si gioca offline.

**Duello rapido** avvia due giocatori locali. Prova il primo tiro proposto, guarda la breccia e premi Invio per dare a Berto un'occasione di risposta. Vince chi azzera l'avversario o conserva più integrità al turno 12. A parità il duello termina in pareggio.

Se un cratere toglie appoggio alla ruota, alla base o ai cingoli, il mezzo può scendere e inclinarsi fino a 45°. Il perno si sposta con il mezzo. L’angolo di tiro resta riferito all’orizzonte. Controlla la mira dopo ogni scavo.

**Prepara partita** mostra i mezzi e il profilo selezionato. Cambia la cresta 631 con il valico, la vetta, i due crinali o la sella laterale. Lo schieramento può essere classico, ravvicinato o avanzato su un solo lato. Con il vento attivo scegli tra tre intensità. In calma l’intensità è disabilitata e il valore scelto resta memorizzato per quando riattivi il vento. Le raffiche seguono la stessa sequenza a ogni nuova partita. In modalità Arcade vedi il punto di arrivo previsto. In modalità Tattica solo la prima parte della traiettoria.

**Due venti**

In **Prepara partita** premi **V** o fai clic su **Due venti** sotto il mezzo di sinistra. Nella riga **Vento**, ← e → scambiano le direzioni di partenza. **Intensità** sceglie 3, 5 o 8 in unità di gioco. La prima attivazione propone 3. Premi di nuovo V per tornare al vento ordinario, comprese le raffiche o la calma. La partita ricorda separatamente le due configurazioni, anche quando la calma disattiva l'intensità.

Le frecce indicano il verso sullo schermo per entrambi i lati. Il centro del proiettile usa la corrente alta sopra le tacche laterali e quella bassa dalla tacca in giù, anche in discesa. Il confine resta a 500 pixel dal bordo superiore del mondo mentre scavi, sposti la vista o cambi lo zoom. Con la tacca fuori campo, una sottolineatura indica la fascia visibile. **H** nasconde i pannelli e i riferimenti. In Tattica restano i due venti e solo i primi punti della mira.

Le correnti si invertono ogni due turni, dopo un turno per parte. Un **Macigno** conserva i due venti del lancio fino alla caduta. Se differiscono da quelli del turno attuale, la targa **LANCIO** accanto all'avviso mostra i versi e le intensità della prima pietra in arrivo. In Allenamento, **R** nel riepilogo ripristina il turno con il suo terreno, i venti e gli eventuali Macigni sospesi. La manche di ritorno ricomincia con i versi iniziali.

**La prova del terzo turno.** In Allenamento scegli il seme **170343**, schieramento classico, Napoleon e Paladin. Attiva Due venti con alto → 3 e basso ← 3. Con Tab passa alla Palla piena e prova 65/70. Accetta con Invio. Rispondi con il Normale a 75/87 e conferma. Al terzo turno osserva le frecce e ripeti il primo tiro. Nel riepilogo premi R e confronta 30/70. Bastano sette pressioni di ↓ tenendo premuto Maiuscole.

**Sfide.** Dal menu scegli Sfide o premi S. Usa le frecce, la rotella, i tasti 1–4 o il mouse per scegliere un volto. Tab alterna l’anteprima del campo e un indizio. Invio avvia il duello contro il computer. Tutte le sfide sono disponibili subito.

- **Ada · Un passo prima.** Vinci con almeno tre tacche di integrità. Usa sempre il Normale a 9/92.
- **Berto · Il fischio cambia.** Vinci entro il turno 7. Per i primi tre tiri mantieni 18/83. Per il quarto puoi variare solo la forza.
- **Nora · Una sola granata.** Vinci con almeno due tacche, senza avanzare. Mantieni la mira a 15/75.
- **Tito · Una tacca di troppo.** Vinci senza avanzare. Mantieni 9/92 e lancia esattamente un Pesante.

Contano le azioni confermate con Spazio, Invio o il pulsante di azione in basso a destra. Prima di agire puoi provare un’altra mira, cambiare munizione o annullare una manovra. Il duello continua anche se fallisci l’obiettivo. Esc apre la pausa con le regole e il motivo di un eventuale insuccesso. Dalla pausa e dal risultato, **Riprova** ricrea il turno iniziale con gli stessi lati, **Sfide** riapre le schede e **Menu** riporta alla schermata principale. Le impostazioni della partita personale restano disponibili in Prepara partita.

**Paesaggio.** In Prepara partita premi D per le Dolomiti o R per Capo Rame. Puoi anche fare clic sulle due cartoline in alto. Il rombo dorato indica la scelta per entrambi i giocatori. La vista del campo si aggiorna subito. Terreno, seme, vento e regole restano invariati. La scelta vale per tutta la sessione, anche nelle sfide, nelle rivincite e nelle due manche. Al riavvio ritrovi le Dolomiti.

**Concorrenti.** In Prepara partita premi P o fai clic su un ritratto. Scegli tra Ada Ferri, Berto Riva, Nora Sesti e Tito Bruni. Con Tab o un clic sulla barra superiore passi alla seconda persona. Le frecce e la rotella scorrono i volti liberi. I tasti 1–4 o un clic sulla scheda selezionano una persona. Scegliere quella già assegnata al rivale scambia i due posti. Invio conferma entrambe le scelte, Esc le annulla. Ogni coppia ha le stesse possibilità. Duello rapido ripristina Ada e Berto.

Con **Avversario · Computer** la seconda persona scelta, inizialmente a destra, resta controllata dal computer anche dopo lo scambio dei lati. In **Allenamento** entrambi i lati sono controllati localmente e R permette di riprovare l'ultima scelta prima della conferma. Selezionare il computer disattiva l'allenamento e viceversa.

**Andata e ritorno.** In Prepara partita scegli Modalità e premi ← da Duello. Scegli i mezzi delle due piazzole, imposta l'avversario locale o il computer, poi seleziona Inizia serie. Nell'andata apre chi è a sinistra. Nel ritorno scambiatevi i posti. I mezzi restano sulle loro piazzole. Apre il ritorno chi era a destra, anche se controllato dal computer. Il terreno torna integro e ripartono le condizioni iniziali, comprese le raffiche e le scorte.

Ogni manche dura al massimo dodici turni. Conferma l'ultimo riepilogo con Invio per vedere i punti. Ogni concorrente conserva un punto per ogni tacca d'integrità rimasta. Dopo un 1–0, chi è sotto pareggia vincendo con uno scarto di uno e supera il rivale con due punti di scarto. Dopo un 4–0 si può solo raggiungere il pari con un altro 4–0. Vince la somma più alta, da zero a otto. Il pari chiude la serie senza spareggi.

Con Invio o un clic su Gioca il ritorno avvii la seconda manche. Esc apre la pausa con il punteggio. Abbandona serie chiede conferma e annulla i punti. Riprova è riservato all'Allenamento. A fine serie Nuova serie mantiene le impostazioni e azzera il tabellone. Chiudendo il programma la serie si interrompe.

Quando inizi, riprendi la partita o confermi un riepilogo, ripetere lo stesso tasto entro un quarto di secondo conta come una sola pressione. Anche un doppio clic nello stesso punto conferma una sola volta. Puoi regolare subito la mira o premere Spazio dopo Invio per sparare.

**Terreno da seme**. Premi S nella preparazione o fai clic su «S SEME». Digita sei cifre per vedere il profilo cambiare in tempo reale. Le frecce orizzontali scelgono la cifra e quelle verticali ne modificano il valore. Canc azzera la cifra selezionata. Backspace arretra di una posizione e azzera la cifra, fermandosi alla prima. Dopo aver scritto tutte e sei le cifre, Backspace azzera per prima l’ultima. Puoi usare anche il tastierino o le piccole frecce sopra e sotto le cifre. Con + e − passi al numero successivo o precedente. R propone un nuovo numero casuale. Invio applica il profilo, Esc annulla. Le frecce sulla riga Terreno alternano i cinque campi fissi e il campo da seme.

Prova 111111 per un passo aperto o 792021 per una guglia. Il seme 000631 è distinto dalla cresta fissa 631. Il codice resta visibile in partita, in pausa anche con i pannelli nascosti e sul risultato finale. La rivincita ricrea lo stesso terreno intatto e scambia i lati. R nel riepilogo di Allenamento ripristina lo stato di inizio turno. Il codice identifica solo il profilo centrale nella versione 1 del generatore. Per rigiocare dopo aver chiuso il gioco annota anche le opzioni, che restano in memoria solo durante la sessione.

**Trabucco.** Con C e 4 puoi assegnarlo a una o entrambe le piazzole. È fisso e senza riparo iniziale. Il Masso arriva subito e vale due danni sul centro. Tab seleziona il Macigno una volta entro il turno 10. Arriva dopo la risposta del rivale, con il vento di lancio. Sul bersaglio rimasto nella piazzola segnata infligge tre danni. Un altro centro ne infligge due. L'eventuale riparo assorbe un punto sul primo centro, compreso un tiro ricaduto sul proprio mezzo.

Con due trabucchi il secondo può rispondere lanciando il proprio Macigno. Le due pietre restano in volo insieme e cadono nell'ordine dei lanci, ciascuna dopo la risposta del rivale. Se il duello finisce prima di una caduta, la pietra rimasta in aria viene annullata. Dopo il turno 10 resta disponibile il Masso.

L'avviso iniziale è una stima. Durante la risposta ogni cambio di mira o manovra aggiorna il danno previsto dopo il tiro. Un colpo vincente annulla la caduta. In Allenamento premi R nel riepilogo del lancio o della risposta per riprovare, Invio per accettare. La ricarica animata non condiziona i turni. Nell'incontro con il trabucco il computer è in prova e confronta poche azioni visibili.

**Catalogo** è accessibile con C dal menu e dalla preparazione. Se evidenzi la seconda riga, il catalogo si apre sul concorrente di destra. Sfoglia le schede con le frecce o la rotella, premi 1–4 per aprirne una direttamente. Tab cambia il destinatario. Con Invio assegni il pezzo e torni alla preparazione per controllare il campo o avviare il duello. Esc esce senza modifiche. Puoi usare anche il mouse sui pulsanti.

Le schede mostrano il danno massimo di un centro diretto e il raggio dello scavo in pixel del mondo. La scala di visualizzazione non cambia questi valori. Il costo di un tiro si esprime in scorte o vincoli al turno successivo. La granata è consumata anche quando manca il bersaglio. I ritmi di tiro del Paladin sono regole di gioco.

| Azione | Comando |
|---|---|
| Menu e opzioni | Frecce, Invio, Esc o clic sulle voci |
| Attiva Due venti o ripristina il vento ordinario | V in Prepara partita |
| Mira e forza | Su/giù e sinistra/destra. Maiuscole modifica di 5 per volta |
| Cambia tipo di tiro | Tab |
| Prepara o annulla la manovra | M |
| Conferma azione | Spazio, Invio o pulsante in basso a destra |
| Profilo precedente nel riepilogo | Tab |
| Riprova in Allenamento | R nel riepilogo |
| Accetta e passa la mano | Invio nel riepilogo |
| Muovi visuale | Trascina oppure WASD. Maiuscole sinistro accelera |
| Zoom | Rotella intorno al puntatore, + e − al centro |
| Vista | 0 panorama, 1 duello, 2 sinistra, 3 destra |
| Interfaccia e audio | H pannelli, F2 effetti sonori |
| Guida | F1, poi Tab per le regole dei pezzi |
| Finestra e pausa | F11 schermo intero, Esc pausa o ritorno |

Le dimensioni e i valori di partita sono di fantasia. Il generatore varia il rilievo centrale e mantiene la valle, gli sfondi e le piazzole originali. Il bilanciamento è in prova. Nessuna risorsa del gioco DOS è necessaria.

## Quick start

Extract the entire folder on x86-64 Linux. Run `./ScorchedEarthAdvanced` and keep `assets` beside the executable. Requires a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference system is Debian 13. The interface is in Italian. Audio is optional. This game runs offline.

Choose **Duello rapido** for a local two-player match. Open **Prepara partita** to pick equipment, one of five terrain profiles, four deployments, wind direction and strength, movement and aiming assistance. Calm disables the wind strength control and keeps its previous selection. The preview shows the selected terrain and starting positions. Set **Avversario** to **Computer** to put the second player, initially on the right, under computer control even after a side swap. **Allenamento** gives you both sides and lets you retry a turn before accepting. Practice mode and computer play are mutually exclusive. A player wins by reducing the opponent to zero integrity or by having more integrity after turn 12. Equal scores give a draw.

**Two winds**

In **Prepara partita**, press **V** or click **Due venti** below the left machine. Use ← or → on the **Vento** row to swap the opening directions. **Intensità** selects 3, 5 or 8 in game units. Two winds starts at 3. Press V again to restore the previous single wind, gusts or calm. The game remembers both setups separately, including the strength that was disabled in calm conditions.

Both players read the arrows in screen coordinates. The upper current applies when the projectile centre is above the side marks. The lower current applies at and below the marks, including on the way down. The boundary stays 500 pixels from the top of the world as you dig, pan or zoom. When the marks are off screen, an underline identifies the visible layer. **H** hides the panels and marks. In Tattica you can still see the two winds but only the first few aiming dots.

Directions reverse every two turns, after each side has played once. A **Macigno** keeps both launch winds until it lands. When they differ from the current winds, the **LANCIO** panel beside the warning shows the directions and strengths for the next stone to fall. In Allenamento, press **R** at the review to restore the turn, including its terrain, winds and any stones already in flight. The return leg starts with the original directions.

**The turn three challenge.** In Allenamento choose seed **170343**, standard deployment, Napoleon and Paladin. Set Due venti to upper → 3 and lower ← 3. Press Tab for Palla piena and try 65/70. Accept with Enter. Reply with Normale at 75/87 and confirm. On turn three check the arrows and repeat the first shot. Press R at the review and try 30/70. Hold Shift and press ↓ seven times to make the change.

**Challenges.** Choose **Sfide** at the main menu or press S. Select any of the four characters with the arrows, mouse wheel, number keys 1–4 or a click. Tab switches between the terrain preview and an optional hint. Press Enter to play against the computer. All challenges are available immediately.

- **Ada · Un passo prima.** Win with at least three integrity points. Use Normale at 9/92 for every shot.
- **Berto · Il fischio cambia.** Win by turn 7. Keep 18/83 for your first three shots. Only power may change on the fourth.
- **Nora · Una sola granata.** Win with at least two integrity points. Stay in place and keep 15/75.
- **Tito · Una tacca di troppo.** Win without moving. Keep 9/92 and fire exactly one Pesante.

Only actions confirmed with Space, Enter or the action button at bottom right count. You can adjust aim, switch ammunition or cancel a move before committing. If you miss a goal the duel continues and you can still win the match. Esc opens the pause screen with the rules and any failure reason. On pause or at the end, **Riprova** restores the original first turn and sides, **Sfide** returns to the cards and **Menu** returns to the main menu. Your personal settings remain available in Prepara partita.

**Scenery.** In Prepara partita press D for the Dolomites or R for Capo Rame, or click either postcard at the top. The gold diamond marks the shared backdrop. The field preview updates immediately. Terrain, seed, wind and rules stay the same. Your choice lasts for the session, including challenges, rematches and both legs of a series. Restarting restores the Dolomites.

**Players.** In Prepara partita press P or click a portrait to choose Ada Ferri, Berto Riva, Nora Sesti or Tito Bruni. Use Tab or click a top bar to switch players. Arrows and the mouse wheel cycle through available faces. Keys 1–4 or a click select a card. Choosing the other player’s face swaps the two seats. Enter confirms both choices and Esc cancels both. All characters play by the same rules. Duello rapido restores Ada and Berto.

Use arrow keys for the menu, elevation and power. Tab cycles shots. M plans or cancels a move. Space, Enter or the action button commits. After the shot, Tab compares the previous terrain, R retries in practice and Enter accepts the result. Drag or use WASD to pan. Zoom with the wheel or +/−. Keys 0–3 jump to the wide view, the duel and the two machines. H hides the interface. F1 opens help, F2 toggles sound effects, F11 toggles fullscreen and Esc opens pause.

**Two-leg match.** In Prepara partita, select Modalità and press ← from Duello to choose Andata e ritorno. Pick one machine for each position, choose local play or the computer and select Inizia serie. The player on the left goes first. At half-time the players swap seats, leaving both machines in place. The player previously on the right opens the return leg even when controlled by the computer. The game restores the original terrain, wind sequence, supplies and starting positions.

Each leg lasts up to twelve turns. Confirm the last turn with Enter to bank one point per remaining unit of integrity. If you lose the first leg by one, win the return by one to draw or by two to win the series. A 4–0 loss requires a 4–0 win to draw. The higher total across both legs wins, with up to eight points per player. A tie ends the series.

Press Enter or click Gioca il ritorno to start the return leg. Esc pauses and shows banked points. Abbandona serie asks for confirmation before discarding the score. Retry is exclusive to practice. Nuova serie keeps the settings and resets the scoreboard. Closing the game ends the series.

After starting or resuming play or accepting a shot report, pressing the same key again within a quarter of a second counts as one confirmation. Double-clicking the same spot also confirms only once. You can adjust your aim immediately or press Space after Enter to fire.

**Trebuchet.** Press C and 4 to equip one or both sides. The machine is fixed and starts without cover. A Masso lands immediately and deals two points on a direct hit. Tab selects a single Macigno through turn 10. It falls after the opponent replies, retaining the launch wind. A hit on the opponent still at the marked position deals three points. Other direct hits deal two. Cover absorbs one point on the first hit, even from a returning shot.

With two trebuchets the second player can reply with another Macigno. Both stones remain airborne together. Each falls after its own opponent's reply, in launch order. If the duel ends before a stone can land, that flight is cancelled. Only the Masso is available after turn 10.

The first warning is an estimate. During the reply, changing aim or planning a move updates the damage forecast after the shot. The warning tells you if your shot will use up cover before the stone lands. In practice press R at launch review to recover the Macigno or at reply review to try another defence. Enter accepts the reply and starts the descent. Retrying the next shot keeps the damage already taken. The winch animation never delays a turn. In matches with a trebuchet the experimental computer player compares a small set of visible actions.

Open **Catalogo** with C at the main menu or in setup. Arrows, the mouse wheel and 1–4 browse the four exhibits. Tab switches the recipient. Enter assigns the current piece and opens setup with the remaining settings intact. Esc cancels. All buttons are clickable. The table shows maximum direct damage and excavation radius in world pixels. A missed grenade still uses the only round. The Paladin firing modes are gameplay conventions.

If a crater undermines a wheel, base or track, the unit can sink and tilt up to 45°. The pivot follows the chassis. Aim angles stay relative to the horizon. Check your aim after each impact.

Press S in setup for a live preview of a **six-digit terrain seed**. Type the digits or select one with left/right and adjust it with up/down. Delete zeroes the selected digit. Backspace moves left and zeroes that digit, stopping at the first position. After entering all six digits, Backspace clears the last one first. The keypad and on-screen arrows work too. Use + or − to step through adjacent codes, R to pick a random one, Enter to apply or Esc to cancel. The Terrain row cycles between the five fixed profiles and the generated one. Try 111111 for a low pass and 792021 for a spire. The generated 000631 differs from the fixed Cresta 631. Generator version 1 changes the central ridge and preserves the platforms and backdrop.

The code stays visible during play, on the pause screen even with the HUD hidden, and at the end of a match. A rematch resets the terrain and swaps sides, including the computer player. Retrying in practice restores the previous turn. Write down the seed **and** the settings before quitting. Only the terrain shape is encoded, and settings are kept for the current session.

## Fonti delle schede storiche · Historical references

- **Ballista romana**. [Trimontium Museum, Ballista replica](https://www.trimontium.co.uk/archive-item/ballista-replica-by-roman-military-research-society/). La scheda riguarda la famiglia di macchine romane. Il museo descrive una replica.
- **Napoleon modello 1857**. National Park Service, [Artillery at Kennesaw Mountain](https://www.nps.gov/kemo/learn/historyculture/upload/Artillery-at-Kennesaw-Mountain_A.pdf#page=1) e [Civil War Weapons in the Shenandoah Valley](https://www.nps.gov/articles/000/civil-war-weapons-in-the-shenandoah-valley.htm).
- **M109A6 Paladin**. Jason Cook, [«M109A6 Paladin: The Changing Face of DOD Acquisition»](https://asc.army.mil/docs/pubs/alt/2003/1_JanFeb/articles/34_M109A6_Paladin-Changing_Face_Of_DOD_Acquisition_200301.pdf#page=1), *Army AL&T*, gennaio–febbraio 2003, pp. 34–36. PB 70-03-1, ISSN 0892-8657. [Fascicolo completo · Full issue](https://asc.army.mil/docs/pubs/alt/archives/2003/Jan-Feb_2003.pdf#page=38).

- **Trabucco di Warwick · Warwick trebuchet**. [Warwick Castle, *Trebuchet Activity Pack*, p. 2](https://www.warwick-castle.com/media/eg1dorjy/trebuchet-activity-pack-activity-pack.pdf#page=2). Replica moderna basata su disegni dei secoli XIII e XIV. Modern replica based on 13th and 14th century drawings. Danni, tempi e traiettorie sono regole di fantasia. Damage, timing and trajectories are fictional game rules.

## Licenza · License

[GNU GPL versione 3 / GNU GPL version 3](LICENSE) · GPL-3.0-only

[Codice sorgente / Source code](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced) · tag `v0.1.0-alpha.6`

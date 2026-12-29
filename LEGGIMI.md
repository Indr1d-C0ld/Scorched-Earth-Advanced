# Scorched Earth Advanced · v0.1.0-alpha.3

## Avvio

Su Linux x86-64 estrai tutta la cartella e avvia `./ScorchedEarthAdvanced`. Conserva `assets` accanto all'eseguibile. Sono necessari un desktop grafico, SDL3 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Riferimento per questa build, Debian 13 con `libsdl3-0`, `libpng16-16t64`, `libstdc++6` e `libc6`. L'audio è facoltativo. Si gioca offline.

**Duello rapido** avvia due giocatori locali. Prova il primo tiro proposto, guarda la breccia e premi Invio per dare a Berto un'occasione di risposta. Vince chi azzera l'avversario o conserva più integrità al turno 12. A parità il duello termina in pareggio.

Se un cratere toglie appoggio alla ruota, alla base o ai cingoli, il mezzo può scendere e inclinarsi fino a 45°. Il perno si sposta con il mezzo. L’angolo di tiro resta riferito all’orizzonte. Controlla la mira dopo ogni scavo.

**Prepara partita** mostra i mezzi e il profilo selezionato. Cambia la cresta 631 con il valico, la vetta, i due crinali o la sella laterale. Lo schieramento può essere classico, ravvicinato o avanzato su un solo lato. Con il vento attivo scegli tra tre intensità. In calma l’intensità è disabilitata e il valore scelto resta memorizzato per quando riattivi il vento. Le raffiche seguono la stessa sequenza a ogni nuova partita. In modalità Arcade vedi il punto di arrivo previsto. In modalità Tattica solo la prima parte della traiettoria.

Con **Avversario · Computer** Berto resta controllato dal computer anche dopo lo scambio dei lati. In **Allenamento** entrambi i lati sono controllati localmente e R permette di riprovare l'ultima scelta prima della conferma. Selezionare il computer disattiva l'allenamento e viceversa.

**Andata e ritorno.** In Prepara partita scegli Modalità e premi ← da Duello. Scegli i mezzi delle due piazzole, imposta l'avversario locale o il computer, poi seleziona Inizia serie. Nell'andata Ada apre da sinistra e Berto risponde da destra. Nel ritorno scambiatevi i posti. I mezzi restano sulle loro piazzole. Berto, anche se controllato dal computer, apre il ritorno. Il terreno torna integro e ripartono le condizioni iniziali, comprese le raffiche e le scorte.

Ogni manche dura al massimo dodici turni. Conferma l'ultimo riepilogo con Invio per vedere i punti. Ogni concorrente conserva un punto per ogni tacca d'integrità rimasta. Dopo un 1–0, chi è sotto pareggia vincendo con uno scarto di uno e supera il rivale con due punti di scarto. Dopo un 4–0 si può solo raggiungere il pari con un altro 4–0. Vince la somma più alta, da zero a otto. Il pari chiude la serie senza spareggi.

Con Invio o un clic su Gioca il ritorno avvii la seconda manche. Esc apre la pausa con il punteggio. Abbandona serie chiede conferma e annulla i punti. Riprova è riservato all'Allenamento. A fine serie Nuova serie mantiene le impostazioni e azzera il tabellone. Chiudendo il programma la serie si interrompe.

Quando inizi, riprendi la partita o confermi un riepilogo, ripetere lo stesso tasto entro un quarto di secondo conta come una sola pressione. Anche un doppio clic nello stesso punto conferma una sola volta. Puoi regolare subito la mira o premere Spazio dopo Invio per sparare.

**Terreno da seme**. Premi S nella preparazione o fai clic su «S SEME». Digita sei cifre per vedere il profilo cambiare in tempo reale. Le frecce orizzontali scelgono la cifra e quelle verticali ne modificano il valore. Canc azzera la cifra selezionata. Backspace arretra di una posizione e azzera la cifra, fermandosi alla prima. Dopo aver scritto tutte e sei le cifre, Backspace azzera per prima l’ultima. Puoi usare anche il tastierino o le piccole frecce sopra e sotto le cifre. Con + e − passi al numero successivo o precedente. R propone un nuovo numero casuale. Invio applica il profilo, Esc annulla. Le frecce sulla riga Terreno alternano i cinque campi fissi e il campo da seme.

Prova 111111 per un passo aperto o 792021 per una guglia. Il seme 000631 è distinto dalla cresta fissa 631. Il codice resta visibile in partita, in pausa anche con i pannelli nascosti e sul risultato finale. La rivincita ricrea lo stesso terreno intatto e scambia i lati. R nel riepilogo di Allenamento ripristina lo stato di inizio turno. Il codice identifica solo il profilo centrale nella versione 1 del generatore. Per rigiocare dopo aver chiuso il gioco annota anche le opzioni, che restano in memoria solo durante la sessione.

**Catalogo** è accessibile con C dal menu e dalla preparazione. Se hai evidenziato la riga di Berto, la selezione parte da lui. Sfoglia le schede con le frecce o la rotella, premi 1, 2 o 3 per aprirne una direttamente. Tab cambia il destinatario. Con Invio assegni il pezzo e torni alla preparazione per controllare il campo o avviare il duello. Esc esce senza modifiche. Puoi usare anche il mouse sui pulsanti.

Le schede mostrano il danno massimo di un centro diretto e il raggio dello scavo in pixel del mondo. La scala di visualizzazione non cambia questi valori. Il costo di un tiro si esprime in scorte o vincoli al turno successivo. La granata è consumata anche quando manca il bersaglio. I ritmi di tiro del Paladin sono regole di gioco.

| Azione | Comando |
|---|---|
| Menu e opzioni | Frecce, Invio, Esc o clic sulle voci |
| Mira e forza | Su/giù e sinistra/destra. Maiuscole modifica di 5 per volta |
| Cambia tipo di tiro | Tab |
| Prepara o annulla la manovra | M |
| Conferma azione | Spazio |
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

Choose **Duello rapido** for a local two-player match. Open **Prepara partita** to pick equipment, one of five terrain profiles, four deployments, wind direction and strength, movement and aiming assistance. Calm disables the wind strength control and keeps its previous selection. The preview shows the selected terrain and starting positions. Set **Avversario** to **Computer** to play against Berto. **Allenamento** gives you both sides and lets you retry a turn before accepting. Practice mode and computer play are mutually exclusive. A player wins by reducing the opponent to zero integrity or by having more integrity after turn 12. Equal scores give a draw.

Use arrow keys for the menu, elevation and power. Tab cycles shots. M plans or cancels a move. Space commits. After the shot, Tab compares the previous terrain, R retries in practice and Enter accepts the result. Drag or use WASD to pan. Zoom with the wheel or +/−. Keys 0–3 jump to the wide view, the duel and the two machines. H hides the interface. F1 opens help, F2 toggles sound effects, F11 toggles fullscreen and Esc opens pause.

**Two-leg match.** In Prepara partita, select Modalità and press ← from Duello to choose Andata e ritorno. Pick one machine for each position, choose local play or the computer and select Inizia serie. Ada starts on the left. At half-time the players swap seats, leaving both machines in place. Berto opens the return leg even when controlled by the computer. The game restores the original terrain, wind sequence, supplies and starting positions.

Each leg lasts up to twelve turns. Confirm the last turn with Enter to bank one point per remaining unit of integrity. If you lose the first leg by one, win the return by one to draw or by two to win the series. A 4–0 loss requires a 4–0 win to draw. The higher total across both legs wins, with up to eight points per player. A tie ends the series.

Press Enter or click Gioca il ritorno to start the return leg. Esc pauses and shows banked points. Abbandona serie asks for confirmation before discarding the score. Retry is exclusive to practice. Nuova serie keeps the settings and resets the scoreboard. Closing the game ends the series.

After starting or resuming play or accepting a shot report, pressing the same key again within a quarter of a second counts as one confirmation. Double-clicking the same spot also confirms only once. You can adjust your aim immediately or press Space after Enter to fire.

Open **Catalogo** with C at the main menu or in setup. Arrows, the mouse wheel and 1–3 browse the three exhibits. Tab switches the recipient. Enter assigns the current piece and opens setup with the remaining settings intact. Esc cancels. All buttons are clickable. The table shows maximum direct damage and excavation radius in world pixels. A missed grenade still uses the only round. The Paladin firing modes are gameplay conventions.

If a crater undermines a wheel, base or track, the unit can sink and tilt up to 45°. The pivot follows the chassis. Aim angles stay relative to the horizon. Check your aim after each impact.

Press S in setup for a live preview of a **six-digit terrain seed**. Type the digits or select one with left/right and adjust it with up/down. Delete zeroes the selected digit. Backspace moves left and zeroes that digit, stopping at the first position. After entering all six digits, Backspace clears the last one first. The keypad and on-screen arrows work too. Use + or − to step through adjacent codes, R to pick a random one, Enter to apply or Esc to cancel. The Terrain row cycles between the five fixed profiles and the generated one. Try 111111 for a low pass and 792021 for a spire. The generated 000631 differs from the fixed Cresta 631. Generator version 1 changes the central ridge and preserves the platforms and backdrop.

The code stays visible during play, on the pause screen even with the HUD hidden, and at the end of a match. A rematch resets the terrain and swaps sides, including the computer player. Retrying in practice restores the previous turn. Write down the seed **and** the settings before quitting. Only the terrain shape is encoded, and settings are kept for the current session.

## Fonti delle schede storiche · Historical references

- **Ballista romana**. [Trimontium Museum, Ballista replica](https://www.trimontium.co.uk/archive-item/ballista-replica-by-roman-military-research-society/). La scheda riguarda la famiglia di macchine romane. Il museo descrive una replica.
- **Napoleon modello 1857**. National Park Service, [Artillery at Kennesaw Mountain](https://www.nps.gov/kemo/learn/historyculture/upload/Artillery-at-Kennesaw-Mountain_A.pdf#page=1) e [Civil War Weapons in the Shenandoah Valley](https://www.nps.gov/articles/000/civil-war-weapons-in-the-shenandoah-valley.htm).
- **M109A6 Paladin**. Jason Cook, [«M109A6 Paladin: The Changing Face of DOD Acquisition»](https://asc.army.mil/docs/pubs/alt/2003/1_JanFeb/articles/34_M109A6_Paladin-Changing_Face_Of_DOD_Acquisition_200301.pdf#page=1), *Army AL&T*, gennaio–febbraio 2003, pp. 34–36. PB 70-03-1, ISSN 0892-8657. [Fascicolo completo · Full issue](https://asc.army.mil/docs/pubs/alt/archives/2003/Jan-Feb_2003.pdf#page=38).

## Licenza · License

[GNU GPL versione 3 / GNU GPL version 3](LICENSE) · GPL-3.0-only

[Codice sorgente / Source code](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced) · tag `v0.1.0-alpha.3`

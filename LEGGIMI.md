# Scorched Earth Advanced · v0.1.0-alpha.1

## Avvio

Su Linux x86-64 estrai tutta la cartella e avvia `./ScorchedEarthAdvanced`. Conserva `assets` accanto all'eseguibile. Sono necessari un desktop grafico, SDL3 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Riferimento per questa build, Debian 13 con `libsdl3-0`, `libpng16-16t64`, `libstdc++6` e `libc6`. L'audio è facoltativo. Si gioca offline.

**Duello rapido** avvia due giocatori locali. Prova il primo tiro proposto, guarda la breccia e premi Invio per dare a Berto un'occasione di risposta. Vince chi azzera l'avversario o conserva più integrità al turno 12. A parità il duello termina in pareggio.

**Prepara partita** mostra i mezzi e il profilo selezionato. Cambia la cresta 631 con il valico, la vetta, i due crinali o la sella laterale. Lo schieramento può essere classico, ravvicinato o avanzato su un solo lato. Con il vento attivo scegli tra tre intensità. In calma l’intensità è disabilitata e il valore scelto resta memorizzato per quando riattivi il vento. Le raffiche seguono la stessa sequenza a ogni nuova partita. In modalità Arcade vedi il punto di arrivo previsto. In modalità Tattica solo la prima parte della traiettoria.

Con **Avversario · Computer** Berto resta controllato dal computer anche dopo lo scambio dei lati. In **Allenamento** entrambi i lati sono controllati localmente e R permette di riprovare l'ultima scelta prima della conferma. Selezionare il computer disattiva l'allenamento e viceversa.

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

Le dimensioni e i valori di partita sono di fantasia. L'orografia del primo scenario è fissa con profili alternativi. Il bilanciamento è in prova. Nessuna risorsa del gioco DOS è necessaria.

## Quick start

Extract the entire folder on x86-64 Linux. Run `./ScorchedEarthAdvanced` and keep `assets` beside the executable. Requires a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference system is Debian 13. The interface is in Italian. Audio is optional. This game runs offline.

Choose **Duello rapido** for a local two-player match. Open **Prepara partita** to pick equipment, one of five terrain profiles, four deployments, wind direction and strength, movement and aiming assistance. Calm disables the wind strength control and keeps its previous selection. The preview shows the selected terrain and starting positions. Set **Avversario** to **Computer** to play against Berto. **Allenamento** gives you both sides and lets you retry a turn before accepting. Practice mode and computer play are mutually exclusive. A player wins by reducing the opponent to zero integrity or by having more integrity after turn 12. Equal scores give a draw.

Use arrow keys for the menu, elevation and power. Tab cycles shots. M plans or cancels a move. Space commits. After the shot, Tab compares the previous terrain, R retries in practice and Enter accepts the result. Drag or use WASD to pan. Zoom with the wheel or +/−. Keys 0–3 jump to the wide view, the duel and the two machines. H hides the interface. F1 opens help, F2 toggles sound effects, F11 toggles fullscreen and Esc opens pause.

## Licenza · License

[GNU GPL versione 3 / GNU GPL version 3](LICENSE) · GPL-3.0-only

[Codice sorgente / Source code](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/tree/v0.1.0-alpha.1)

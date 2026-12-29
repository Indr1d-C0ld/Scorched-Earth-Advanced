# Scorched Earth Advanced · v0.1.0-alpha.9

## Avvio

Su Linux x86-64 estrai tutta la cartella e avvia `./ScorchedEarthAdvanced`. Conserva `assets` accanto all'eseguibile. Sono necessari un desktop grafico, SDL3 3.2 o successiva, libpng 1.6 e il runtime C++ di sistema. Riferimento per questa build, Debian 13 con `libsdl3-0`, `libpng16-16t64`, `libstdc++6` e `libc6`. L'audio è facoltativo. Si gioca offline.

**Duello rapido** avvia due giocatori locali. Prova il primo tiro proposto, guarda la breccia e premi Invio per dare a Berto un'occasione di risposta. Vince chi azzera l'avversario o conserva più integrità al turno 12. A parità il duello termina in pareggio.

Se un cratere toglie appoggio alla ruota, alla base o ai cingoli, il mezzo può scendere e inclinarsi fino a 45°. Il perno si sposta con il mezzo. L’angolo di tiro resta riferito all’orizzonte. Controlla la mira dopo ogni scavo.

**Prepara partita** mostra i mezzi e il profilo selezionato. Cambia la cresta 631 con il valico, la vetta, i due crinali o la sella laterale. Lo schieramento può essere Classico, Ravvicinato o avanzato su un solo lato. Con il vento attivo scegli tra tre intensità. In calma l’intensità è disabilitata e il valore scelto resta memorizzato per quando riattivi il vento. Le raffiche seguono la stessa sequenza a ogni nuova partita. In modalità Arcade vedi il punto di arrivo previsto. In modalità Tattica solo la prima parte della traiettoria.

**Il computer e la memoria dei tiri**

Nella riga **Avversario** di Prepara partita usa le frecce o fai clic sui due lati. Da **Locale** un passo a destra seleziona **CPU Classico**, il computer abituale. Un altro passo seleziona **CPU Correttore**. Da **CPU Classico** premi **←** per tornare a **Locale**. Le Sfide usano sempre **CPU Classico**. Il Duello rapido e l'Allenamento restano locali.

Il Correttore ricorda i propri tiri confermati e il vento di ciascuno. Con Due venti può tornare alla mira di quattro turni prima. Una nuova manche o rivincita azzera i ricordi. Durante la mira un segno e una frase spiegano la scelta. **H** nasconde entrambi. In Arcade il Correttore confronta le anteprime di poche mire. In Tattica si regola sui tiri già visti e sul terreno, senza conoscere l'impatto di una mira nuova. Vedi soltanto i primi punti dell'arco.

**Tempo CPU.** Scegli un avversario automatico in **Prepara partita**. In basso a destra, sotto **Strati**, fai clic su **F3 Tempo CPU** o premi **F3**. Ogni pressione passa da **1 sec** a **3 sec**, poi a **Manuale** e di nuovo a **1 sec**. Puoi cambiare anche in partita con **F3**, dalla prima pagina di **F1** o con il pulsante a sinistra durante la mira della CPU. Se cambi durante la mira, il tempo riparte senza cambiare la scelta del computer. Pausa e guida fermano il conto.

In **Manuale** osserva l'intenzione, sposta la visuale e usa lo zoom. Premi **Invio** o fai clic su **Invio / Via** a destra per dare il via alla mossa. Con i pannelli nascosti puoi ancora premere **Invio** oppure **H** per richiamarli. Attendi il riepilogo e confermalo normalmente. L'opzione vale per entrambi gli stili e per le sfide. Resta attiva anche dopo lo scambio dei lati. Al riavvio il tempo torna a un secondo.

**La prova del sesto turno.** Scegli il seme **170343**, schieramento **Ravvicinato**, Due venti con alto → 3 e basso ← 3 (**V**), Strati spenti, mira Tattica, modalità Duello. Schiera un trabucco a sinistra e lo Hwangja di CPU Correttore a destra. Tira sempre un Masso. Accetta con Invio ogni riepilogo, compresi quelli del computer.

| Turno tuo | Angolo e forza | Risposta del Correttore |
|---|---|---|
| 1 | 67/95 | 65/70 si ferma nella terra. |
| 3 | 5/100 | A venti invertiti 65/70 fa centro. |
| 5 | 67/90 | Tornano le correnti iniziali. Al turno 6 il Correttore aumenta la forza a 75. Il tiro resta corto. |
| 7 | 67/95 | Con le correnti del quarto turno ripete il centro a 65/70 e vince 0–2. |

**Due risposte al Macigno.** Mantieni **CPU Correttore** e le altre impostazioni della prova del sesto turno. Passa alla mira **Arcade**. Ricomincia con il Masso a **69/94**, conferma i primi due turni e premi **Tab** per il Macigno a **7/100**. Con lo schieramento **Ravvicinato** la slitta ripara la cresta. Dopo la caduta del Macigno entrambi hanno ancora quattro punti.

Ripeti cambiando soltanto lo schieramento in **Classico**. Il primo Masso ora colpisce e la risposta della slitta porta il punteggio sul 2–2. Al quarto turno il Correttore tira e vince 0–2 prima della caduta.

**Strati**

In **Prepara partita** premi **G** o fai clic su **Strati** sotto il mezzo di destra. All’inizio l’opzione è spenta. La vena di roccia chiara segue la cresta centrale, a volte affiora e a volte passa sotto la terra bruna. Scavare nella roccia costa il doppio. Una piccola scheggia si stacca anche se rimane un solo punto di scavo. Il rilievo iniziale e il volo restano uguali. La differenza si vede al tiro successivo.

In Arcade la mira indica **TERRA** o **ROCCIA** al primo contatto previsto col suolo. In Tattica scopri il materiale all’impatto. **Ripara cresta** ripristina anche la roccia dello scavo scelto. **R** nel riepilogo di Allenamento ripristina l'intero turno, vena compresa.

Prova il seme **170343** in Allenamento, schieramento Classico, vento Calmo, con un trabucco a sinistra e uno Hwangja a destra. Tira un Masso a **72/94**, osserva la polvere, premi **R** e confronta le schegge a **72/93**. Per vedere l’effetto sul passaggio premi di nuovo **R**, tira a **69/87** e conferma. Rispondi con la Palla a **85/100** e conferma. Il Masso a **7/98** si ferma sulla vena. Ripeti senza Strati per raggiungere la slitta.

**Il passaggio sul 792021.** Scegli Allenamento, schieramento Classico, vento Calmo e Strati attivi. Schiera il Paladin a sinistra e il Napoleon a destra. Sul seme **792021** premi Tab per il **Pesante** e tira a **24/63**. Conferma con Invio. Dal Napoleon seleziona la **Palla piena** con Tab e tira a **29/63**. La roccia ferma la palla e le integrità restano 4–4. Nel riepilogo premi **R**, alza la mira a **60/77** e riprova. La palla scavalca la cresta per il 2–4. A Strati spenti entrambi i tiri raggiungono il Paladin.

**H** nasconde anche il suggerimento sul materiale. La vena resta visibile nel terreno. Il materiale indicato nel riepilogo è quello toccato per primo, anche quando il tiro attraversa la terra e scava nella roccia. La previsione per un Macigno in volo può cambiare se prima della caduta qualcuno scava o ripara. La manche di ritorno ripristina la vena iniziale. Duello rapido e Sfide usano il terreno ordinario. Lascia **Strati spenti** per ripetere le altre guide alle condizioni originali.

**Due venti**

In **Prepara partita** premi **V** o fai clic su **Due venti** sotto il mezzo di sinistra. Nella riga **Vento**, ← e → scambiano le direzioni di partenza. **Intensità** sceglie 3, 5 o 8 in unità di gioco. La prima attivazione propone 3. Premi di nuovo V per tornare al vento ordinario, comprese le raffiche o la calma. La partita ricorda separatamente le due configurazioni, anche quando la calma disattiva l'intensità.

Le frecce indicano il verso sullo schermo per entrambi i lati. Il centro del proiettile usa la corrente alta sopra le tacche laterali e quella bassa dalla tacca in giù, anche in discesa. Il confine resta a 500 pixel dal bordo superiore del mondo mentre scavi, sposti la vista o cambi lo zoom. Con la tacca fuori campo, una sottolineatura indica la fascia visibile. **H** nasconde i pannelli e i riferimenti. In Tattica restano i due venti e solo i primi punti della mira.

Le correnti si invertono ogni due turni, dopo un turno per parte. Un **Macigno** conserva i due venti del lancio fino alla caduta. Se differiscono da quelli del turno attuale, la targa **LANCIO** accanto all'avviso mostra i versi e le intensità della prima pietra in arrivo. In Allenamento, **R** nel riepilogo ripristina il turno con il suo terreno, i venti e gli eventuali Macigni sospesi. La manche di ritorno ricomincia con i versi iniziali.

**La prova del terzo turno.** Lascia Strati spenti. In Allenamento scegli il seme **170343**, schieramento classico, Napoleon e Paladin. Attiva Due venti con alto → 3 e basso ← 3. Con Tab passa alla Palla piena e prova 65/70. Accetta con Invio. Rispondi con il Normale a 75/87 e conferma. Al terzo turno osserva le frecce e ripeti il primo tiro. Nel riepilogo premi R e confronta 30/70. Bastano sette pressioni di ↓ tenendo premuto Maiuscole.

**Sfide.** Dal menu scegli Sfide o premi S. Usa le frecce, la rotella, i tasti 1–4 o il mouse per scegliere un volto. Tab alterna l’anteprima del campo e un indizio. Invio avvia il duello contro il computer. Tutte le sfide sono disponibili subito.

- **Ada · Un passo prima.** Vinci con almeno tre tacche di integrità. Usa sempre il Normale a 9/92.
- **Berto · Il fischio cambia.** Vinci entro il turno 7. Per i primi tre tiri mantieni 18/83. Per il quarto puoi variare solo la forza.
- **Nora · Una sola granata.** Vinci con almeno due tacche, senza avanzare. Mantieni la mira a 15/75.
- **Tito · Una tacca di troppo.** Vinci senza avanzare. Mantieni 9/92 e lancia esattamente un Pesante.

Contano le azioni confermate con Spazio, Invio o il pulsante di azione in basso a destra. Prima di agire puoi provare un’altra mira, cambiare munizione o annullare una manovra. Il duello continua anche se fallisci l’obiettivo. Esc apre la pausa con le regole e il motivo di un eventuale insuccesso. Dalla pausa e dal risultato, **Riprova** ricrea il turno iniziale con gli stessi lati, **Sfide** riapre le schede e **Menu** riporta alla schermata principale. Le impostazioni della partita personale restano disponibili in Prepara partita.

**Paesaggio.** In Prepara partita premi D per le Dolomiti o R per Capo Rame. Puoi anche fare clic sulle due cartoline in alto. Il rombo dorato indica la scelta per entrambi i giocatori. La vista del campo si aggiorna subito. Terreno, seme, vento e regole restano invariati. La scelta vale per tutta la sessione, anche nelle sfide, nelle rivincite e nelle due manche. Al riavvio ritrovi le Dolomiti.

**Concorrenti.** In Prepara partita premi P o fai clic su un ritratto. Scegli tra Ada Ferri, Berto Riva, Nora Sesti e Tito Bruni. Con Tab o un clic sulla barra superiore passi alla seconda persona. Le frecce e la rotella scorrono i volti liberi. I tasti 1–4 o un clic sulla scheda selezionano una persona. Scegliere quella già assegnata al rivale scambia i due posti. Invio conferma entrambe le scelte, Esc le annulla. Ogni coppia ha le stesse possibilità. Duello rapido ripristina Ada e Berto.

Con **CPU Classico** o **CPU Correttore** la seconda persona scelta, inizialmente a destra, resta controllata dal computer anche dopo lo scambio dei lati. In **Allenamento** entrambi i lati sono controllati localmente e R permette di riprovare l'ultima scelta prima della conferma. Selezionare il computer disattiva l'allenamento e viceversa.

**Andata e ritorno.** In Prepara partita scegli Modalità e premi ← da Duello. Scegli i mezzi delle due piazzole, imposta l'avversario locale o il computer, poi seleziona Inizia serie. Nell'andata apre chi è a sinistra. Nel ritorno scambiatevi i posti. I mezzi restano sulle loro piazzole. Apre il ritorno chi era a destra, anche se controllato dal computer. Il terreno torna integro e ripartono le condizioni iniziali, comprese le raffiche e le scorte.

Ogni manche dura al massimo dodici turni. Conferma l'ultimo riepilogo con Invio per vedere i punti. Ogni concorrente conserva un punto per ogni tacca d'integrità rimasta. Dopo un 1–0, chi è sotto pareggia vincendo con uno scarto di uno e supera il rivale con due punti di scarto. Dopo un 4–0 si può solo raggiungere il pari con un altro 4–0. Vince la somma più alta, da zero a otto. Il pari chiude la serie senza spareggi.

Con Invio o un clic su Gioca il ritorno avvii la seconda manche. Esc apre la pausa con il punteggio. Abbandona serie chiede conferma e annulla i punti. Riprova è riservato all'Allenamento. A fine serie Nuova serie mantiene le impostazioni e azzera il tabellone. Chiudendo il programma la serie si interrompe.

Quando inizi, riprendi la partita o confermi un riepilogo, ripetere lo stesso tasto entro un quarto di secondo conta come una sola pressione. Anche un doppio clic nello stesso punto conferma una sola volta. Puoi regolare subito la mira o premere Spazio dopo Invio per sparare.

**Terreno da seme**. Premi S nella preparazione o fai clic su «S SEME». Digita sei cifre per vedere il profilo cambiare in tempo reale. Le frecce orizzontali scelgono la cifra e quelle verticali ne modificano il valore. Canc azzera la cifra selezionata. Backspace arretra di una posizione e azzera la cifra, fermandosi alla prima. Dopo aver scritto tutte e sei le cifre, Backspace azzera per prima l’ultima. Puoi usare anche il tastierino o le piccole frecce sopra e sotto le cifre. Con + e − passi al numero successivo o precedente. R propone un nuovo numero casuale. Invio applica il profilo, Esc annulla. Le frecce sulla riga Terreno alternano i cinque campi fissi e il campo da seme.

Prova 111111 per un passo aperto o 792021 per una guglia. Il seme 000631 è distinto dalla cresta fissa 631. Il codice resta visibile in partita, in pausa anche con i pannelli nascosti e sul risultato finale. La rivincita ricrea lo stesso terreno intatto e scambia i lati. R nel riepilogo di Allenamento ripristina lo stato di inizio turno. Il codice identifica solo il profilo centrale nella versione 1 del generatore. Per rigiocare dopo aver chiuso il gioco annota anche le opzioni, che restano in memoria solo durante la sessione.

**Hwangja Chongtong · 황자총통 (黃字銃筒).** L’iscrizione sul [bronzo conservato al National Museum of Korea](https://www.museum.go.kr/MUSEUM/contents/M0502000000.do?relicId=4402&schM=view&searchId=search) ne data la fusione al 1587, durante il regno di Seonjo nella Corea Joseon. Il museo paragona i quattro rilievi sul corpo ai nodi del bambù. La slitta e gli effetti sul terreno sono invenzioni del gioco.

Con C e 5 puoi schierarlo su entrambi i lati. La slitta è ferma e parte con quattro punti e nessun riparo. La Palla piena vale due punti al centro. Su Vetta, schieramento classico e calma, prova con due slitte a 65/75. Con tre tiri si arriva al 2–0.

**Ripara cresta.** Questa mossa è sperimentale. Una volta per slitta, entro il turno 11, puoi rinunciare al tiro e ricostruire una breccia della cresta centrale, anche se il movimento è disattivato. M o il pulsante Ripara mostra il primo scavo disponibile da sinistra. Scegli con le frecce orizzontali o con le due metà del pulsante Breccia. M annulla e restituisce la mira. Conferma con Spazio, Invio o il pulsante Ripara a destra. In Allenamento premi R nel riepilogo per ripristinare il turno prima di accettare con Invio.

Si possono ricostruire solo scavi interamente compresi nella fascia centrale, alle colonne da 790 a 1110. Sono esclusi scavi alterati, sovrapposti, già colmati, occupati dai pezzi o attraversati dalla sagoma di una pietra sospesa. Se manca uno scavo valido il comando spiega il motivo senza spendere la carica o il turno. Non ottieni uno scudo. La terra ritorna al profilo iniziale per entrambi e si può scavare di nuovo.

Il tratteggio mostra la terra selezionata. Con un Macigno in arrivo e mira Arcade, il tratto fitto anticipa la parte che resterà dopo la caduta e il tratto rado quella scavata di nuovo. Tattica mostra solo il ripristino e l’avviso della pietra. H nasconde i pannelli e il tratteggio. Il Macigno riprende dalla posizione sospesa con i venti di lancio. La riparazione può cambiare soltanto il resto del volo.

### Di chi è la cresta?

Lascia **Strati** e **Due venti** spenti.

Hai un turno per fermare il Macigno in arrivo. Rinunceresti al tiro per ricostruire la cresta lungo il suo percorso?

1. In **Prepara partita**, sulla prima riga premi **C**, **4**, **Invio** per il trabucco. Sulla seconda premi **C**, **5**, **Invio** per lo Hwangja. Premi **S**, digita **170343** e conferma. Scegli schieramento **Classico**, vento **Calmo**, mira **Arcade** e modalità **Allenamento**. Controlli entrambi i lati.
2. Lancia il **Masso** a **69/87** (angolo/forza). Cerca l'incavo appena a destra della cima. Accetta con **Invio**. Da destra tira la **Palla piena** a **85/100** per lasciare intatto il varco. Accetta di nuovo.
3. Di nuovo a sinistra, premi **Tab** per il **Macigno** e lancialo a **5/100**. Accetta il lancio. Mentre la pietra è in aria prova il tiro da destra a **65/75**. Nel riepilogo premi **R** prima di accettare.
4. Ora premi **M** per **Ripara cresta**. Osserva il tratteggio e l'avviso della pietra in arrivo. Premi **Spazio** e accetta con **Invio**. Dove si è fermata la pietra? Da sinistra prova il **Masso** a **5/100**, poi premi **R** e riprova a **67/100**.

**Confronta le due risposte**

Il tiro da destra colpirebbe il trabucco lasciando aperto il varco. Riparando la cresta entrambi restano a quattro punti. Dopo l'impatto rimane un piccolo rialzo. Basta a fermare un altro lancio basso, ma quello alto lo supera.

Ripeti l'apertura cambiando solo il lancio del **Macigno** al terzo turno. Con **63/100** ti conviene ancora riparare?

### Trabucco

Con C e 4 puoi assegnarlo a una o entrambe le piazzole. È fisso e senza riparo iniziale. Il Masso arriva subito e vale due danni sul centro. Tab seleziona il Macigno una volta entro il turno 10. Arriva dopo la risposta del rivale, con il vento di lancio. Sul bersaglio rimasto nella piazzola segnata infligge tre danni. Un altro centro ne infligge due. L'eventuale riparo assorbe un punto sul primo centro, compreso un tiro ricaduto sul proprio mezzo.

Con due trabucchi il secondo può rispondere lanciando il proprio Macigno. Le due pietre restano in volo insieme e cadono nell'ordine dei lanci, ciascuna dopo la risposta del rivale. Se il duello finisce prima di una caduta, la pietra rimasta in aria viene annullata. Dopo il turno 10 resta disponibile il Masso.

L'avviso iniziale è una stima. Durante la risposta ogni cambio di mira o manovra aggiorna il danno previsto dopo il tiro. Un colpo vincente annulla la caduta. In Allenamento premi R nel riepilogo del lancio o della risposta per riprovare, Invio per accettare. La ricarica animata non condiziona i turni. Nell'incontro con il trabucco il computer è in prova e confronta poche azioni visibili.

**Catalogo** è accessibile con C dal menu e dalla preparazione. Se evidenzi la seconda riga, il catalogo si apre sul concorrente di destra. Sfoglia le schede con le frecce o la rotella, premi 1–5 per aprirne una direttamente. F fissa la scheda visibile. Sulla stessa scheda F libera il segnalibro. Su un’altra scheda F torna alla prima e libera il segnalibro. Confermi sempre il numero visibile accanto al nome, anche se hai fissato una scheda diversa. Il segnalibro si cancella all’uscita. Tab cambia il destinatario. Con Invio assegni il pezzo e torni alla preparazione per controllare il campo o avviare il duello. Esc esce senza modifiche. Puoi usare anche il mouse sui pulsanti.

Le schede mostrano il danno massimo di un centro diretto e il raggio dello scavo in pixel del mondo. La scala di visualizzazione non cambia questi valori. Il costo di un tiro si esprime in scorte o vincoli al turno successivo. La granata è consumata anche quando manca il bersaglio. I ritmi di tiro del Paladin sono regole di gioco.

| Azione | Comando |
|---|---|
| Menu e opzioni | Frecce, Invio, Esc o clic sulle voci |
| Attiva o disattiva Strati | G in Prepara partita |
| Attiva Due venti o ripristina il vento ordinario | V in Prepara partita |
| Mira e forza | Su/giù e sinistra/destra. Maiuscole modifica di 5 per volta |
| Cambia tipo di tiro | Tab |
| Prepara o annulla la manovra o Ripara cresta | M |
| Cambia breccia con la slitta | ← / → dopo M |
| Fissa, libera o ritrova una scheda | F nel catalogo |
| Conferma azione | Spazio, Invio o pulsante in basso a destra |
| Profilo precedente nel riepilogo | Tab |
| Riprova in Allenamento | R nel riepilogo |
| Accetta e passa la mano | Invio nel riepilogo |
| Muovi visuale | Trascina oppure WASD. Maiuscole sinistro accelera |
| Zoom | Rotella intorno al puntatore, + e − al centro |
| Vista | 0 panorama, 1 duello, 2 sinistra, 3 destra |
| Tempo CPU | F3 cambia durata, Invio dà il via in Manuale |
| Interfaccia e audio | H pannelli, F2 effetti sonori |
| Guida | F1, poi Tab per le regole dei pezzi |
| Finestra e pausa | F11 schermo intero, Esc pausa o ritorno |

Le dimensioni e i valori di partita sono di fantasia. Il generatore varia il rilievo centrale e mantiene la valle, gli sfondi e le piazzole originali. Il bilanciamento è in prova. Nessuna risorsa del gioco DOS è necessaria.

## Quick start

Extract the entire folder on x86-64 Linux. Run `./ScorchedEarthAdvanced` and keep `assets` beside the executable. Requires a graphical desktop, SDL 3.2 or newer, libpng 1.6 and the standard C++ runtime. The reference system is Debian 13. The interface is in Italian. Audio is optional. This game runs offline.

Choose **Duello rapido** for a local two-player match. Open **Prepara partita** to pick equipment, one of five terrain profiles, four deployments, wind direction and strength, movement and aiming assistance. Calm disables the wind strength control and keeps its previous selection. The preview shows the selected terrain and starting positions. Set **Avversario** to **CPU Classico** or **CPU Correttore** to put the second player, initially on the right, under computer control even after a side swap. **Allenamento** gives you both sides and lets you retry a turn before accepting. Practice mode and computer play are mutually exclusive. A player wins by reducing the opponent to zero integrity or by having more integrity after turn 12. Equal scores give a draw.

**Computer opponents and shot memory**

On the **Avversario** row in Prepara partita, use the arrows or click either side. From **Locale**, move one step right for **CPU Classico**, the original computer opponent. Move one more step for **CPU Correttore**. From **CPU Classico** press **←** to return to **Locale**. Challenges always use **CPU Classico**. Quick duels and practice stay local.

Correttore remembers its own confirmed shots and the wind for each one. With Due venti it may return to a shot from four turns ago. A new leg or rematch clears the memory. An icon and a short message explain the choice while the computer aims. **H** hides both. In Arcade it compares previews of a few settings. In Tattica it relies on past shots and the landscape, without knowing where an untried shot will land. Only the first aiming dots are shown.

**CPU timing.** In **Prepara partita**, choose either computer opponent. Click **F3 Tempo CPU** at the bottom right below **Strati**, or press **F3**. Each press cycles through **1 sec**, **3 sec** and **Manuale**, then back to **1 sec**. During a match you can press **F3**, click the timing row on the first **F1** help page or click the button on the left while the computer aims. Changing the delay during aiming restarts the timer and keeps the chosen action. Help and pause stop the timer.

In **Manuale**, take your time to read the intention, pan and zoom. Press **Enter** or click **Invio / Via** on the right to let the computer act. With the panels hidden, **Enter** still works and **H** brings the panels back. Accept the result normally after the action. The preference applies to both computer styles and to challenges. It stays in effect when the players swap sides. Restarting the game restores the one-second delay.

**The sixth turn.** Choose seed **170343**, **Ravvicinato** deployment, Due venti with upper → 3 and lower ← 3 (**V**), Strati off, Tattica aiming and Duello. Place the trebuchet on the left and CPU Correttore with the Hwangja on the right. Always fire a Masso. Press Enter at every review, including the computer's.

| Your turn | Angle and power | Computer reply |
|---|---|---|
| 1 | 67/95 | 65/70 falls short. |
| 3 | 5/100 | With the currents reversed, 65/70 hits. |
| 5 | 67/90 | The first currents return. On turn 6 the computer raises power to 75. Its shot still falls short. |
| 7 | 67/95 | With the currents from turn 4 it repeats 65/70 and wins 0–2. |

**Two replies to a Macigno.** Keep **CPU Correttore** and the other settings from the sixth turn exercise. Switch to **Arcade** aiming. Start over with a Masso at **69/94**, confirm the first two turns and press **Tab** to select a Macigno at **7/100**. With **Ravvicinato** deployment, the sled repairs the ridge. Both players still have four points after the Macigno lands.

Repeat, changing only the deployment to **Classico**. This time the opening Masso hits, and the sled's reply ties the score at 2–2. On turn 4 the computer fires and wins 0–2 before the Macigno lands.

**Strati · Terrain layers**

In **Prepara partita**, press **G** or click **Strati** below the right machine. Layers start off. A pale seam follows the central ridge, breaking through the brown soil in places. Rock takes twice as much digging. A final spare point still chips off one rock pixel. The initial slope and flight stay the same. Look for the difference on the next shot.

Arcade aiming shows **TERRA** (soil) or **ROCCIA** (rock) at the predicted first ground contact. In Tattica the material is revealed on impact. **Ripara cresta** restores the original material in the selected cut. In Allenamento, **R** at the review restores the entire turn, including the seam.

Try seed **170343** in Allenamento with Classico deployment, Calmo wind, a trebuchet on the left and a Hwangja on the right. Fire a Masso at **72/94**, watch the dust, press **R** and compare the chips at **72/93**. To test clearance, press **R** again, fire at **69/87** and confirm. Reply with Palla at **85/100** and confirm. A Masso at **7/98** strikes the seam. Repeat with Strati off to reach the sled.

**Clearing the ridge on 792021.** Choose Allenamento, Classico deployment and Calmo wind, then enable Strati. Put the Paladin on the left and the Napoleon on the right. Select seed **792021**. Press Tab for **Pesante** and fire at **24/63**. Confirm with Enter. On the Napoleon, press Tab for **Palla piena** and fire at **29/63**. The rock stops the shot and both sides still have four points. Press **R** at the review and try **60/77**. The ball clears the ridge for 2–4. With Strati off both shots reach the Paladin.

**H** hides the material hint along with the other panels. The seam remains visible in the landscape. The review shows the first material struck, even when a shot cuts through soil into rock. Digging or repairing before a Macigno lands can change the forecast. The return leg restores the original seam. Duello rapido and Sfide use ordinary terrain. Leave **Strati off** for the other walkthroughs to reproduce their original conditions.

**Two winds**

In **Prepara partita**, press **V** or click **Due venti** below the left machine. Use ← or → on the **Vento** row to swap the opening directions. **Intensità** selects 3, 5 or 8 in game units. Two winds starts at 3. Press V again to restore the previous single wind, gusts or calm. The game remembers both setups separately, including the strength that was disabled in calm conditions.

Both players read the arrows in screen coordinates. The upper current applies when the projectile centre is above the side marks. The lower current applies at and below the marks, including on the way down. The boundary stays 500 pixels from the top of the world as you dig, pan or zoom. When the marks are off screen, an underline identifies the visible layer. **H** hides the panels and marks. In Tattica you can still see the two winds but only the first few aiming dots.

Directions reverse every two turns, after each side has played once. A **Macigno** keeps both launch winds until it lands. When they differ from the current winds, the **LANCIO** panel beside the warning shows the directions and strengths for the next stone to fall. In Allenamento, press **R** at the review to restore the turn, including its terrain, winds and any stones already in flight. The return leg starts with the original directions.

**The turn three challenge.** Leave Strati off. In Allenamento choose seed **170343**, standard deployment, Napoleon and Paladin. Set Due venti to upper → 3 and lower ← 3. Press Tab for Palla piena and try 65/70. Accept with Enter. Reply with Normale at 75/87 and confirm. On turn three check the arrows and repeat the first shot. Press R at the review and try 30/70. Hold Shift and press ↓ seven times to make the change.

**Challenges.** Choose **Sfide** at the main menu or press S. Select any of the four characters with the arrows, mouse wheel, number keys 1–4 or a click. Tab switches between the terrain preview and an optional hint. Press Enter to play against the computer. All challenges are available immediately.

- **Ada · Un passo prima.** Win with at least three integrity points. Use Normale at 9/92 for every shot.
- **Berto · Il fischio cambia.** Win by turn 7. Keep 18/83 for your first three shots. Only power may change on the fourth.
- **Nora · Una sola granata.** Win with at least two integrity points. Stay in place and keep 15/75.
- **Tito · Una tacca di troppo.** Win without moving. Keep 9/92 and fire exactly one Pesante.

Only actions confirmed with Space, Enter or the action button at bottom right count. You can adjust aim, switch ammunition or cancel a move before committing. If you miss a goal the duel continues and you can still win the match. Esc opens the pause screen with the rules and any failure reason. On pause or at the end, **Riprova** restores the original first turn and sides, **Sfide** returns to the cards and **Menu** returns to the main menu. Your personal settings remain available in Prepara partita.

**Scenery.** In Prepara partita press D for the Dolomites or R for Capo Rame, or click either postcard at the top. The gold diamond marks the shared backdrop. The field preview updates immediately. Terrain, seed, wind and rules stay the same. Your choice lasts for the session, including challenges, rematches and both legs of a series. Restarting restores the Dolomites.

**Players.** In Prepara partita press P or click a portrait to choose Ada Ferri, Berto Riva, Nora Sesti or Tito Bruni. Use Tab or click a top bar to switch players. Arrows and the mouse wheel cycle through available faces. Keys 1–4 or a click select a card. Choosing the other player’s face swaps the two seats. Enter confirms both choices and Esc cancels both. All characters play by the same rules. Duello rapido restores Ada and Berto.

Use arrow keys for the menu, elevation and power. Tab cycles shots. M plans or cancels movement or a repair. In repair mode, ← and → switch gaps. Space, Enter or the action button commits. After the shot, Tab compares the previous terrain, R retries in practice and Enter accepts the result. Drag or use WASD to pan. Zoom with the wheel or +/−. Keys 0–3 jump to the wide view, the duel and the two machines. H hides the interface. F1 opens help, F2 toggles sound effects, F3 cycles CPU timing, F11 toggles fullscreen and Esc opens pause.

**Two-leg match.** In Prepara partita, select Modalità and press ← from Duello to choose Andata e ritorno. Pick one machine for each position, choose local play or the computer and select Inizia serie. The player on the left goes first. At half-time the players swap seats, leaving both machines in place. The player previously on the right opens the return leg even when controlled by the computer. The game restores the original terrain, wind sequence, supplies and starting positions.

Each leg lasts up to twelve turns. Confirm the last turn with Enter to bank one point per remaining unit of integrity. If you lose the first leg by one, win the return by one to draw or by two to win the series. A 4–0 loss requires a 4–0 win to draw. The higher total across both legs wins, with up to eight points per player. A tie ends the series.

Press Enter or click Gioca il ritorno to start the return leg. Esc pauses and shows banked points. Abbandona serie asks for confirmation before discarding the score. Retry is exclusive to practice. Nuova serie keeps the settings and resets the scoreboard. Closing the game ends the series.

After starting or resuming play or accepting a shot report, pressing the same key again within a quarter of a second counts as one confirmation. Double-clicking the same spot also confirms only once. You can adjust your aim immediately or press Space after Enter to fire.

**Hwangja Chongtong · 황자총통 (黃字銃筒).** An inscription dates the casting of this bronze piece to 1587, during King Seonjo’s reign in Joseon Korea. The [National Museum of Korea, Bongwan14537](https://www.museum.go.kr/ENG/contents/E0402000000.do?relicId=4402&schM=view&searchId=search) compares the four raised bands on its body to bamboo joints. The sled and its effects on terrain are fictional.

Press C and 5 to equip either or both sides. The sled is fixed and starts with four points and no cover. A direct Palla piena hit deals two damage. Try two sleds at 65/75 on Vetta with standard deployment and calm wind. Three shots give a 2–0 win.

**Ripara cresta.** This action is experimental. Each sled may give up one shot through turn 11 to rebuild a gap on the central ridge, even with movement disabled. Press M or click Ripara to select the first valid gap from the left. Cycle with Left and Right or click either half of Breccia. M cancels and restores your aim. Confirm with Space, Enter or the rightmost Ripara button. In practice, press R at the review to restore the turn before accepting with Enter.

Only intact cuts fully inside columns 790 through 1110 qualify. Altered, overlapping, filled or occupied cuts are unavailable. A suspended stone touching the fill also prevents restoration. If no valid gap exists, the game explains why and keeps your turn and charge. The sled gains no shield. Both players share the restored terrain and can dig into it again.

Hatching marks the selected ground. With an incoming Macigno in Arcade, dense hatching shows what will remain after impact. Sparse lines show what the stone will remove. Tattica shows only the intended repair and the usual incoming warning. H hides panels and hatching. A suspended stone resumes with its launch winds. Only the rest of the flight can change.

### Who owns the ridge?

Leave **Strati** and **Due venti** off.

You have one turn to stop a falling boulder. Would you give up your shot to put the hill back in its path?

1. In **Prepara partita**, open the first machine with **C** and choose **4**, **Enter** for the trebuchet. On the second machine use **C**, **5**, **Enter** for the Hwangja. Press **S**, enter **170343** and confirm. Choose **Classico** deployment, **Calmo** wind, **Arcade** aiming and **Allenamento** practice. You control both players.
2. Fire **Masso** at **69/87** (angle/power). Look for a notch just to the right of the summit. Press **Enter** to accept. On the right, fire **Palla piena** at **85/100** to leave that notch untouched. Accept again.
3. Back on the left, press **Tab** for **Macigno** and launch at **5/100**. Accept the throw. While the stone hangs in the air, try a shot at **65/75** from the right. At the summary, press **R** before accepting.
4. Now press **M** for **Ripara cresta**. Look at the hatching and the warning for the incoming stone. Press **Space** and accept with **Enter**. What stopped the stone? Try **Masso** at **5/100** from the left, then **R** and **67/100**.

**Compare the two replies**

The shot from the right would hit the trebuchet but leave the notch open. Repairing the ridge instead keeps both players at four points. A small lip survives the impact. It catches another low throw, but the higher one clears it.

Try the same opening with **Macigno** at **63/100** on turn three. Will the repair still help?

### Trebuchet

Press C and 4 to equip one or both sides. The machine is fixed and starts without cover. A Masso lands immediately and deals two points on a direct hit. Tab selects a single Macigno through turn 10. It falls after the opponent replies, retaining the launch wind. A hit on the opponent still at the marked position deals three points. Other direct hits deal two. Cover absorbs one point on the first hit, even from a returning shot.

With two trebuchets the second player can reply with another Macigno. Both stones remain airborne together. Each falls after its own opponent's reply, in launch order. If the duel ends before a stone can land, that flight is cancelled. Only the Masso is available after turn 10.

The first warning is an estimate. During the reply, changing aim or planning a move updates the damage forecast after the shot. The warning tells you if your shot will use up cover before the stone lands. In practice press R at launch review to recover the Macigno or at reply review to try another defence. Enter accepts the reply and starts the descent. Retrying the next shot keeps the damage already taken. The winch animation never delays a turn. In matches with a trebuchet the experimental computer player compares a small set of visible actions.

Open **Catalogo** with C at the main menu or in setup. Arrows, the mouse wheel and 1–5 browse all five exhibits. Press F to bookmark the current page. Press F on that page to clear the bookmark, or on another page to return and clear it. Enter always confirms the visible page number next to the name. Leaving the catalog clears the bookmark. Tab switches the recipient. Enter assigns the current piece and opens setup with the remaining settings intact. Esc cancels. All buttons are clickable. The table shows maximum direct damage and excavation radius in world pixels. A missed grenade still uses the only round. The Paladin firing modes are gameplay conventions.

If a crater undermines a wheel, base or track, the unit can sink and tilt up to 45°. The pivot follows the chassis. Aim angles stay relative to the horizon. Check your aim after each impact.

Press S in setup for a live preview of a **six-digit terrain seed**. Type the digits or select one with left/right and adjust it with up/down. Delete zeroes the selected digit. Backspace moves left and zeroes that digit, stopping at the first position. After entering all six digits, Backspace clears the last one first. The keypad and on-screen arrows work too. Use + or − to step through adjacent codes, R to pick a random one, Enter to apply or Esc to cancel. The Terrain row cycles between the five fixed profiles and the generated one. Try 111111 for a low pass and 792021 for a spire. The generated 000631 differs from the fixed Cresta 631. Generator version 1 changes the central ridge and preserves the platforms and backdrop.

The code stays visible during play, on the pause screen even with the HUD hidden, and at the end of a match. A rematch resets the terrain and swaps sides, including the computer player. Retrying in practice restores the previous turn. Write down the seed **and** the settings before quitting. Only the terrain shape is encoded, and settings are kept for the current session.

## Fonti delle schede storiche · Historical references

- **Ballista romana**. [Trimontium Museum, Ballista replica](https://www.trimontium.co.uk/archive-item/ballista-replica-by-roman-military-research-society/). La scheda riguarda la famiglia di macchine romane. Il museo descrive una replica.
- **Napoleon modello 1857**. National Park Service, [Artillery at Kennesaw Mountain](https://www.nps.gov/kemo/learn/historyculture/upload/Artillery-at-Kennesaw-Mountain_A.pdf#page=1) e [Civil War Weapons in the Shenandoah Valley](https://www.nps.gov/articles/000/civil-war-weapons-in-the-shenandoah-valley.htm).
- **M109A6 Paladin**. Jason Cook, [«M109A6 Paladin: The Changing Face of DOD Acquisition»](https://asc.army.mil/docs/pubs/alt/2003/1_JanFeb/articles/34_M109A6_Paladin-Changing_Face_Of_DOD_Acquisition_200301.pdf#page=1), *Army AL&T*, gennaio–febbraio 2003, pp. 34–36. PB 70-03-1, ISSN 0892-8657. [Fascicolo completo · Full issue](https://asc.army.mil/docs/pubs/alt/archives/2003/Jan-Feb_2003.pdf#page=38).

- **Hwangja Chongtong**. [National Museum of Korea, Bongwan14537](https://www.museum.go.kr/ENG/contents/E0402000000.do?relicId=4402&schM=view&searchId=search). Il bronzo della Corea Joseon reca la data 1587 e rilievi simili ai nodi del bambù. La slitta e le regole del gioco sono invenzioni. This Joseon bronze bears the date 1587 and raised bands resembling bamboo joints. The sled and its game rules are fictional.

- **Trabucco di Warwick · Warwick trebuchet**. [Warwick Castle, *Trebuchet Activity Pack*, p. 2](https://www.warwick-castle.com/media/eg1dorjy/trebuchet-activity-pack-activity-pack.pdf#page=2). Replica moderna basata su disegni dei secoli XIII e XIV. Modern replica based on 13th and 14th century drawings. Danni, tempi e traiettorie sono regole di fantasia. Damage, timing and trajectories are fictional game rules.

## Licenza · License

[GNU GPL versione 3 / GNU GPL version 3](LICENSE) · GPL-3.0-only

[Codice sorgente / Source code](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced) · tag `v0.1.0-alpha.9`

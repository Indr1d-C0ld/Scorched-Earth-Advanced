# Scorched Earth Advanced

**[English](#english) · [Italiano](#italiano)** &nbsp;|&nbsp; [GPLv3](LICENSE) &nbsp;|&nbsp; [Report an issue / Segnala un problema](https://github.com/Indr1d-C0ld/Scorched-Earth-Advanced/issues)

![A bronze field gun and a tracked vehicle face each other across an Alpine ridge as the first shell hits the hill.](docs/images/first-impact-concept.png)

*First impact, the Dolomites. Early visual concept made with image generation, exported at 960 × 540 in 256 colors.*<br>
*Primo impatto sulle Dolomiti. Bozzetto iniziale realizzato con generazione di immagini, esportato a 960 × 540 in 256 colori.*

## English

**Two players. One ridge. Who gets to use the gap first?**

Scorched Earth Advanced is an independent turn-based artillery game inspired by the pick-up-and-play duels of the MS-DOS era. Choose a machine from a different century, read the landscape and pass the controls to a friend. The ground you hit stays changed for the rest of the round.

**Project stage** — The first paper duel is ready to play. The native C++20 and SDL3 prototype for Linux is in development. This initial project snapshot contains the illustrated design and a [complete pencil-and-paper game](docs/duel.md#english). No original DOS installation is needed.

### Play the first three turns

In the paper scenario **631**, Ada Ferri has a single shell capable of removing two layers of earth. Berto Riva waits on the far side of the ridge.

1. Ada fires. The shot falls short, breaking the ridge down from three layers to one.
2. Berto can fire through the gap before Ada gets another turn. If he changes position, Ada's last aim points at an empty platform.
3. Ada adjusts. Repeat the turn with a gust blowing to the right. The shot now clears the same gap and lands beyond Berto, leaving his cover intact.

The [playable rules](docs/duel.md#english) include the map, both movement rules and the conditions for a draw. Try the opening again with a solid ball. One layer of difference changes Berto's options.

### The first three machines

| Machine | What you gain | What you give up |
|---|---|---|
| Roman ballista | Starts in cover and can keep up a steady pace | Cannot leave its chosen position |
| Model 1857 Napoleon | Choose between a solid ball and a single shell that digs deeper | Repositioning spends the turn |
| M109A6 Paladin | Can reposition and fire low on the same turn | A high shot needs a recovery turn before it can be repeated |

These are game rules. Historical descriptions and the values used to balance mixed-era matches are kept separate. The first collection is a sample of a larger catalog planned around families, models, variants and documented examples.

### Reading the field

The playable view targets **960 × 540, 8-bit indexed color**. The first landscape extends beyond the starting frame. The camera is designed to let you inspect a wheel, move across the ridge or pull back to see the whole valley without changing the shot. The interface stays at screen scale.

![Two independently drawn sizes of the Napoleon sprite, enlarged to show the wheel spokes and bronze highlights.](docs/images/napoleon-pixel-study.png)

*Sprite study, enlarged. The smaller wheel has its own pattern of spokes. The bronze edge and the dark gap beneath the carriage keep the shape readable at a distance.*

### Development priorities

- **First playable build** — Free camera, two local players, choice of machines, wind, adjustable aim, persistent craters and a rematch.
- **Next playtests** — Compare the same shot before and after the hill changes. Swap sides and compare assisted and unassisted aim with identical rules.
- **Longer term** — More historical families, generated landscapes, weather, materials, crew personalities and a searchable catalog.

### Contributing

When reporting a problem, include the version or commit, operating system, field, two machines, wind, turn number and the last action. A screenshot before and after the shot helps distinguish a camera issue from a change in terrain. For a historical correction, link a source and identify the specific model or variant.

## Italiano

**Due avversari, una cresta. Chi sfrutterà per primo il varco?**

Scorched Earth Advanced è un gioco indipendente di artiglieria a turni ispirato all'immediatezza dei duelli per MS-DOS. Scegli un pezzo di un'altra epoca, osserva il paesaggio e passa i comandi a un amico. Il terreno conserva le tracce dei colpi per tutto lo scontro.

**Stato del progetto** — Il primo duello è giocabile su carta. È in sviluppo il prototipo nativo per Linux in C++20 e SDL3. Questa prima versione del progetto comprende la presentazione illustrata e il [regolamento completo per giocare con carta e matita](docs/duel.md#italiano). Non occorre il gioco DOS originale.

### Prova i primi tre turni

Nello scenario cartaceo **631**, Ada Ferri ha una sola granata capace di asportare due strati di terra. Berto Riva l'aspetta oltre la cresta.

1. Ada spara. Il colpo cade corto e riduce la cima da tre strati a uno.
2. Berto può sfruttare il varco prima che il turno torni ad Ada. Se cambia posizione, la mira precedente di Ada punta a una piazzola vuota.
3. Ada corregge il tiro. Ripeti il turno con una raffica verso destra. Il colpo supera lo stesso varco e cade oltre Berto, che conserva il riparo.

Il [regolamento](docs/duel.md#italiano) comprende il campo, le manovre e le condizioni per il pareggio. Prova a riaprire lo scontro con una palla piena. Basta uno strato di terra in più per cambiare le scelte di Berto.

### I primi tre sistemi

| Sistema | Vantaggio | Rinuncia |
|---|---|---|
| Ballista romana | Inizia al riparo e mantiene un ritmo costante | Rimane sulla piazzola scelta |
| Napoleon modello 1857 | Sceglie fra la palla piena e un'unica granata che scava più a fondo | Per cambiare posizione rinuncia al tiro |
| M109A6 Paladin | Può muoversi e tirare basso nello stesso turno | Dopo il tiro alto deve aspettare un turno prima di ripeterlo |

Queste sono regole di gioco. Le descrizioni storiche restano separate dai valori usati per bilanciare le partite fra epoche diverse. Le tre voci sono il campione iniziale di un catalogo organizzato per famiglie, modelli, varianti ed esemplari documentati.

### Leggere il campo

La visuale di gioco è pensata per **960 × 540 pixel e 256 colori indicizzati**. Il primo paesaggio prosegue oltre i bordi dell'inquadratura iniziale. La camera consentirà di osservare una ruota, attraversare la cresta o allontanarsi per vedere l'intera valle senza alterare la mira. L'interfaccia conserverà la sua scala sullo schermo.

[Studio del Napoleon a due scale](docs/images/napoleon-pixel-study.png) — Nella ruota più piccola i raggi sono ridisegnati. Il bordo in luce del bronzo e il vuoto scuro sotto l'affusto mantengono leggibile la sagoma in lontananza.

### Priorità di sviluppo

- **Prima versione giocabile** — Visuale libera, due giocatori locali, scelta dei mezzi, vento, mira regolabile, crateri persistenti e rivincita.
- **Prove successive** — Confrontare lo stesso tiro prima e dopo lo scavo. Invertire i lati e provare gli aiuti alla mira mantenendo le stesse regole.
- **Sviluppi futuri** — Altre famiglie storiche, generazione dei paesaggi, meteo, materiali, personaggi e catalogo consultabile.

### Come contribuire

Per segnalare un problema indica versione o commit, sistema operativo, campo, mezzi, vento, turno e ultima azione. Due immagini prima e dopo il colpo aiutano a distinguere un problema di visuale da un cambiamento del terreno. Per le correzioni storiche cita una fonte e specifica il modello o la variante.

## License · Licenza

This independent project is distributed under the [GNU General Public License, version 3](LICENSE) (`GPL-3.0-only`). It does not include the original *Scorched Earth* executable, data or artwork.

Questo progetto indipendente è distribuito con [licenza GNU GPL versione 3](LICENSE) (`GPL-3.0-only`). L'eseguibile, i dati e la grafica dello *Scorched Earth* originale sono esclusi dal progetto.

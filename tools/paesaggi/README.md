# Scorched Earth Advanced · La valle della cresta 631

Paesaggio originale di Scorched Earth Advanced. Il castello occidentale, il paese sul promontorio, il lago, le baite nel bosco orientale e le cime al tramonto sono disegnati a indici nativi. Le viste di lavoro sono [la zona del duello](vista.png) e [l'intera mappa](mappa.png), entrambe prive di mezzi e interfaccia.

## Materiali per il gioco

- [fondale.png](../../assets/fondale.png) copre l'intero mondo di 1920 × 1080 pixel. Il fondale è opaco anche nelle aree che lo scavo del terreno può rendere visibili.
- [terreno.png](../../assets/terreno.png) ha le stesse dimensioni. L'indice 0 è trasparente. Il primo pixel opaco in ogni colonna definisce il profilo iniziale.
- I due file hanno la stessa tavolozza PNG a 8 bit. Gli indici del paesaggio vanno da 1 a 191. Il programmatore può aggiungere i colori dei mezzi e dell'interfaccia fino al limite di 256 voci.
- L'origine è in alto a sinistra. Il lato occidentale della piazzola occupa le colonne 479–788, il lato orientale 1130–1443. La prima riga del suolo è 694 in entrambe le aree. Il crinale centrale occupa la zona fra i due appoggi.

## Rigenerazione

Su Linux con G++ C++20 e libz.so.1 eseguire `./genera.sh` in questa cartella. Per la consegna sono stati usati G++ 14.2 e il seme della scena 631. I file vengono riscritti nella directory del generatore. Le annotazioni, i punti di controllo, i colori e le regole dei singoli elementi si trovano nei sorgenti accanto alle immagini.

La scena è una prova artistica ripetibile. Il rilievo è definito con punti di controllo e variazioni procedurali. La generazione di mappe diverse durante il gioco e gli effetti degli impatti appartengono al motore.

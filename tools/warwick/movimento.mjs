// SPDX-License-Identifier: GPL-3.0-only
// Posa, durata in ms, angolo della trave e della fionda, inclinazione cassa,
// piega della tasca vuota. Angoli grafici, in senso orario partendo da destra.
export const pose=[
 ['ATTESA',  220,154,  6,12,0],
 ['TENSIONE',100,153,  5,10,0],
 ['TENSIONE', 80,154,  6, 8,0],
 ['SALITA',   70,157, 10, 6,0],
 ['SALITA',   60,162, 16, 5,0],
 ['SALITA',   50,170, 26, 8,0],
 ['SALITA',   50,180, 41,11,0],
 ['SALITA',   40,191, 63,14,0],
 ['SALITA',   40,203, 98,17,0],
 ['SALITA',   40,214,128,18,0],
 ['SALITA',   40,225,155,16,0],
 ['SALITA',   30,235,176,12,0],
 ['SALITA',   30,244,193, 7,0],
 ['SALITA',   30,251,210, 0,0],
 ['LANCIO',   30,257,228,-6,0],
 ['LANCIO',   30,263,246,-9,16],
 ['LANCIO',   30,269,266,-13,36],
 ['LANCIO',   40,276,289,-16,48],
 ['LANCIO',   40,284,312,-20,57],
 ['RITORNO',  40,291,338,-25,67],
 ['RITORNO',  50,297,363,-27,76],
 ['RITORNO',  50,302,387,-26,87],
 ['RITORNO',  50,306,411,-23,91],
 ['RITORNO',  60,308,434,-19,84],
 ['RITORNO',  60,308,454,-12,70],
 ['RITORNO',  60,306,468, -5,66],
 ['RITORNO',  60,302,475,  3,64],
 ['RITORNO',  60,298,474, 10,66],
 ['RITORNO',  60,295,467, 17,68],
 ['RITORNO',  60,293,456, 21,71],
 ['RIPOSO',   70,293,444, 22,74],
 ['RIPOSO',   70,294,435, 19,80],
 ['RIPOSO',   80,296,431, 14,86],
 ['RIPOSO',   80,298,433,  9,88],
 ['RIPOSO',   90,300,439,  6,85],
 ['RIPOSO',   90,302,447,  6,82],
 ['RIPOSO',  100,303,454,  8,79],
 ['RIPOSO',  110,303,456, 10,77],
 ['RIPOSO',  130,302,454, 12,78],
 ['RIPOSO',  200,301,450, 13,80],
];
export const stacco=14;

// Il primo e l'ultimo disegno della ricarica coincidono con F39 e F00.
export const inizio=pose.length;
export const arrivo=inizio+30;
export const inTasca=inizio+47;
const ritorno=[
 // Ripresa della corda e distensione della tasca
 [301,90,13,80], [301,91,13,78], [301,92,13,74], [301,93,13,67],
 [301,94,12,56], [301,94,12,43], [301,92,12,31], [301,90,12,19],
 [301,88,12,10], [301,87,11, 4], [301,87,11, 0],
 // Trazione progressiva e sollevamento della cassa
 [300,88,10], [298,88,10], [295,86,10], [291,83,11], [286,80,12],
 [280,76,13], [273,72,14], [266,69,15], [259,67,16], [252,67,17],
 [245,68,17], [238,70,16], [231,72,15], [224,74,14], [217,74,13],
 [210,73,12], [203,70,11], [196,65, 9], [189,59, 8], [182,45, 7],
 [175,34, 6], [169,25, 6], [164,18, 7], [160,13, 9], [157,10,11],
 [155, 8,13], [154, 6,14], [154, 6,15], [154, 6,15],
 // Si libera la guida, la pietra rotola e il braccio si ferma sul dente
 [154, 6,14], [154, 6,13], [154, 6,12], [154, 6,11], [154, 6,11],
 [154, 6,11], [154, 6,12], [153, 6,13], [153, 6,13], [154, 6,13],
 [154, 6,12], [154, 6,12], [154, 6,12], [154, 6,12], [154, 6,12], [154, 6,12]
];
for(const [r,[a,b,c,piega=0]] of ritorno.entries()){
 const [stato,ms]=r===0?['SCARICO',120]:r<=10?['RIPRESA',90]:
   r<=35?['ARGANO',100]:r<=39?['GUIDA',100]:r<=48?['CARICO',80]:
   r<=54?['BLOCCO',90]:['PRONTO',180];
 pose.push([stato,ms,a,b,c,piega]);
}

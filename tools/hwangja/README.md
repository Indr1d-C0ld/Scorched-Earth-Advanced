# Hwangja Chongtong

Original indexed sprites and recoil sequence. GPL-3.0-only. From the project root, choose a scratch directory and run the following commands with Node.js.

```sh
node tools/hwangja/ricrea.mjs scratch
cp scratch/hwangja.hpp src/
for layer in "" "-base" "-canna" "-fronte"
do
  cp "scratch/hwangja$layer.png" "scratch/hwangja-small$layer.png" assets/
done
node tools/sprite/maschere.mjs
```

The two recoil sheets and timing notes in scratch are for preview. The game uses the independent layers to follow elevation, recoil and slope. The last command also rebuilds the contact masks for the three earlier layered sprites.

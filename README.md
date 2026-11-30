# Kurssin käyttöjärjestelmä ja systeemiohjelmointi miniprojektit
### Project 1: Warmup to C and Unix programming
Reverse kääntää tekstin tiedostosta tai syötteestä päinvastoin.

Sisältää tiedostot:
reverse.c

### Project 2: Unix Utilities
My-cat lukee komentorivillä annetut tiedostot ja tulostaa niiden sisällöt standarditulosteeseen.

My-grep etsii tiedostoista (tai standardisyötteestä) käyttäjän antamaa hakutermiä ja tulostaa kaikki kohdat, mistä se löytyy.

My-zip pakkaa tiedoston käyttämällä RLE pakkausta. Eli aaabbc tulee a3b2c, se tallentaa sen binäärimuodossa.

My-unzip purkaa tiedoston, joka on pakattu my-zip toimesta. Eli muuttaa binäärimuodon takaisin merkeiksi.

Sisältää tiedostot:
my-cat.c, my-grep.c, my-zip.c, my-unzip.c

### Project 5: Parallel Zip

Pzip toimii kuten my-zip, mutta käyttää säikeitä mahdollistaaksen samanaikaisen kompressoinnin, jakamalla tiedoston osiin ja antamalla eri säikeiden käsitellä sen samaan aikaan.

Sisältää tiedostot:
pzip.c

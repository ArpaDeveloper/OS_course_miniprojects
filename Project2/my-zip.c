#include <stdio.h>
#include <stdlib.h>

//Aarni Viljanen
//LÄHTEET:
//[1] https://stackoverflow.com/questions/20176338/rle-compression-algorithm-c
//[2] https://dev.to/farhadrahimiklie/building-a-file-compressor-in-c-from-scratch-2n25
//[3] https://www.geeksforgeeks.org/c/fwrite-in-c/

//Main funktio (hallitsee komentorivin käskyt)
int main(int argc, char *argv[]){

    //Muuttujat (INT, koska fgetc palauttaa arvot tavuina)
    int n = 0; //Lukumäärä
    int cur; //Tämän hetkinen merkki
    int prev = EOF; //Aikaisempi merkki

    //Tarkista, että ainakin yksi tiedosto annettiin
    if(argc<2){
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    //Käy läpi kaikki tiedostot
    for(int i=1; i<argc; i++){

        //Avataan tiedosto lukutilassa
        FILE *fp = fopen(argv[i], "r");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fp == NULL){
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        //Käy tiedosto läpi merkki kerrallaan, kunnes tiedoston loppu saavutetaan (EOF) [1],[2]
        while ((cur = fgetc(fp)) != EOF){
            //Jos tämän hetkinen merkki on sama kuin aikaisempi kasvata lukumäärää [1],[2]
            if (cur == prev){
                n++;
            }else{
                //Jos nykyinen merkki on eri kuin aikaisempi ja lukumäärä isompi kuin 0 [1],[2]
                if (n > 0){
                    //Kirjoita lukumäärä talteen tavuna ja merkki merkkinä (char) [3]
                    fwrite(&n, sizeof(int), 1, stdout);
                    fwrite(&prev, sizeof(char), 1, stdout);
                }

                //Muuta aikaisempi merkki nykyiseen & lukumäärä takaisin 1 [1],[2]
                prev=cur;
                n=1;
            }
        }
        //Sulje tiedosto
        fclose(fp);
    }

    //Kompressoi vielä viimeinen numero ja sen lukumäärä [1],[2]
    if (n>0){
        //Kirjoita lukumäärä talteen tavuna ja merkki merkkinä (char) [3]
        fwrite(&n, sizeof(int),1,stdout);
        fwrite(&prev, sizeof(char),1,stdout);
    }
    exit(0);
}

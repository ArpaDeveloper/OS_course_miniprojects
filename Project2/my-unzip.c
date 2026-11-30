#include <stdio.h>
#include <stdlib.h>

//Aarni Viljanen
//LÄHTEET:
//[1] https://www.geeksforgeeks.org/c/fread-function-in-c/
//[2] https://dev.to/farhadrahimiklie/building-a-file-compressor-in-c-from-scratch-2n25

//Main funktio (hallitsee komentorivin käskyt)
int main(int argc, char *argv[]){
    //Muuttujat
    int n = 0; //Lukumäärä
    char c; //Merkki

    //Tarkista, että ainakin yksi tiedosto annetttin
    if(argc<2){
        printf("my-unzip: file1\n");
        exit(1);
    }

    //Käy läpi kaikki tiedostot
    for(int i=1; i<argc; i++){
        //Avataan tiedosto
        FILE *fp = fopen(argv[i], "rb");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fp == NULL){
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        //Luetaan niin kauan kuin dataa on
        while(1){
            //Hae lukumäärä, kuinka monta kertaa merkki pitää toistaa [1],[2]
            if (fread(&n, sizeof(int), 1, fp) != 1) {
                break;
            }

            //Hae merkki,joka pitää toistaa [1],[2]
            if (fread(&c, sizeof(char), 1, fp) != 1) {
                //Sulje tiedosto
                fclose(fp);
                return 1;
            }

            //Tulosta merkki X lukumäärä
            for (int j = 0; j < n; j++) {
                printf("%c", c);
            }
        }
        //Suljetaan tiedosto
        fclose(fp);
    }
    exit(0);
}

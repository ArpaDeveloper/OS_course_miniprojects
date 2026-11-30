#include <stdio.h>
#include <stdlib.h>

//Aarni Viljanen

//Main funktio (hallitsee komentorivin käskyt)
int main(int argc, char *argv[]){

    //For-looppi, jossa käydään läpi kaikki annetut argumentit (tiedostot)
    for(int i=1; i<argc; i++){
        //Avataan tiedosto lukutilassa
        FILE *fp = fopen(argv[i], "r");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fp == NULL){
            printf("my-cat: cannot open file\n");
            exit(1);
        }
        //Käytetään bufferia rivien säilyttämiseen (tehtävä ei vaatinut, että super pitkiä riviä pystyy ksäittelemään kerralla)
        char buffer[100];
        //Niin kauan kuin tiedostossa on rivejä, tulostetaan rivi syötteeseen
        while(fgets(buffer,100,fp)!=NULL){
            printf("%s",buffer);
        }
        //Suljetaan tiedosto
        fclose(fp);
    }
    exit(0);
}

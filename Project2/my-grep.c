#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Aarni Viljanen
//LÄHTEET:
//[1] https://c-for-dummies.com/blog/?p=1112
//[2] https://www.geeksforgeeks.org/c/string-functions-in-c/

//Main funktio (hallitsee komentorivin käskyt)
int main(int argc, char *argv[]){

    //Jos komentorivin käskyjä on alle 2 (eli ei haku termiä) tehdään virhe tulostus
    if(argc<2){
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    //Määritellään muuttujat
    char *search_term=argv[1]; //Hakutermi, sijaitsee ./my-grep [hakutermi] [tiedosto1] [tiedosto2..]
    char *buffer=NULL; //Buffer, säilyttää rivin
    size_t len=0; //Koko, tarvitaan getline()

    //Jos argumenttina on vain hakutemi luetaan standardi syötettä
    if(argc==2){
        //Luetaan rivi, niin kauan kuin niitä on [1]
        while(getline(&buffer, &len, stdin)!=-1){
            //Tarkastetaan löytyykö hakutermi riviltä, jos löytyy tulostetaan rivi syötteeseen [2]
            if(strstr(buffer,search_term)!=NULL){
                printf("%s",buffer);
            }
        }
    }

    //Jos argumentteissa on myös tiedosto etsitään hakutermiä tiedostosta
    for(int i=2; i<argc; i++){
        //Avataan tiedosto lukutilassa
        FILE *fp = fopen(argv[i], "r");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fp == NULL){
            printf("my-grep: cannot open file\n");
            //Vapautetaan bufferin varaama muisti
            free(buffer);
            exit(1);
        }

        //Luetaan rivi, niin kauan kuin niitä on [1]
        while(getline(&buffer,&len,fp)!=-1){
            //Tarkastetaan löytyykö hakutermi riviltä, jos löytyy tulostetaan rivi syötteeseen [2]
            if(strstr(buffer,search_term)!=NULL){
                printf("%s",buffer);
            }    
        }
        //Suljetaan tiedosto
        fclose(fp);
    }
    //Vapautetaan bufferin varaama muisti
    free(buffer);
    exit(0);
}

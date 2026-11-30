#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Aarni Viljanen
//LÄHTEET:
//[1] https://github.com/ArpaDeveloper/C-Dump/blob/main/Data%20Structures/linkedlist.c
//[2] https://www.w3schools.com/c/c_files_write.php
//[3] https://stackoverflow.com/questions/2693776/removing-trailing-newline-character-from-fgets-input/28462221

//Struct Nodelle (Käytetään linkitetyssä listassa) [1]
typedef struct Node{
    char *line;
    struct Node *next;
} Node; 

//Erillinen funktio tiedoston kääntämiselle [1]
void reverse_file(FILE *input_file, FILE *output_file){

    //Määritellään Node, rivi ja koko
    Node *head=NULL;
    char *line=NULL;
    size_t len=0;

    //Luetaan rivi, niin kauan kuin niitä tiedostossa on
    while(getline(&line, &len, input_file)!=-1){
        //Poistetaan newline ja windows (carriage) merkit, jotta tulostus on siistimpi [3]
        line[strcspn(line, "\r\n")]='\0';
        
        //Allokoidaan tilaa uudelle nodelle
        Node *new_node=malloc(sizeof(Node));
        //Virheen tarkistus, jos allokointi epäonnistuu
        if(new_node==NULL){
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        //Kopioidaan rivi uuden noden line kenttään
        new_node->line=strdup(line);
        //Virheen tarkistus, jos allokointi epäonnistuu (strdup, käyttää malloc)
        if(new_node->line==NULL){
            free(new_node);
            fprintf(stderr, "malloc failed\n");
            exit(1);
        }

        //Asetetaan nykyinen pää seuraavaksi ja uusi node uudeksi pääksi
        new_node->next=head;
        head=new_node;
    }
    //Vapautetaan rivin varaama muisti
    free(line);

    //Mennään linkitetty lista läpi, niin kauan kunnes tullaan listan päähän (tai siis siitä seuraavaan tyhjään)
    while(head!=NULL){
        //Tehdään väliaikainen node, ja asetetaan sen arvoksi pää
        Node *temp=head;
        //Tulostetaan nykyisen pään line kenttä -> output_file (tämä voi myös olla stdout)
        fprintf(output_file, "%s\n", head->line);
        //Siirrytään listassa eteenpäin
        head=head->next;
        //Vapautetaan muisti
        free(temp->line);
        free(temp);
    }
}

//Main funktio (hallitsee komentorivin käskyt) [2]
int main(int argc, char *argv[]){
    //Luodaan input_file ja output_file ensin standardi syötteeseen, tulosteeseen
    FILE *input_file=stdin;
    FILE *output_file=stdout;

    //Ei tehdä muutoksia, jos komentorivillä vain ./reverse
    if (argc==1) {
        //Tämä sen takia, koska input_file ja output_file ovat jo standardi syöte ja tuloste
    }
    //Jos komentorivillä on ./reverse input.txt asetetaan input.txt -> input_file 
    else if(argc==2){
        //Avataan käyttäjän asettama tiedosto "r" lukutilassa
        input_file=fopen(argv[1], "r");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (input_file==NULL){
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }
    //Jos komentorivillä on ./reverse input.txt output.txt asetetaan input.txt -> input_file ja output.txt -> output_file
    else if(argc==3){
        //Virheen tarkistus ovatko tiedostot samat
        if(strcmp(argv[1],argv[2])==0){
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        //Avataan käyttäjän asettama tiedosto "r" lukutilassa
        input_file=fopen(argv[1], "r");
        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if(input_file == NULL){
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }

        //Avataan käyttäjän asettama tiedosto "w" kirjoitustilassa
        output_file=fopen(argv[2], "w");
        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (output_file==NULL){
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            exit(1);
        }
    }
    //Virheen tarkistus komentorivillä väärä määrä komentoja
    else{
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    //Kutsutaan tiedoston kääntäminen
    reverse_file(input_file,output_file);

    //Suljetaan tiedostot, jos ne eivät ole standardi tuloste ja syöte
    if(input_file!=stdin){
        fclose(input_file);
    }
    if(output_file!=stdout){
        fclose(output_file);
    }
    return 0;
}
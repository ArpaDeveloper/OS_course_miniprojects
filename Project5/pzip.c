#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/sysinfo.h>

//Aarni Viljanen
//TEKOÄLY
//[AI] ChatGPT-5.6 Luna
//LÄHTEET:
//[1] https://www.geeksforgeeks.org/c/multithreading-in-c/
//[2] https://www.geeksforgeeks.org/c/fwrite-in-c/
//[3] https://dev.to/farhadrahimiklie/building-a-file-compressor-in-c-from-scratch-2n25
//[4] https://stackoverflow.com/questions/20176338/rle-compression-algorithm-c

//Säikeen data rakenne [AI]
typedef struct {
    char *data; //Pointteri tiedoston sisältöön
    size_t start; //Kohta, josta säie aloittaa lukemisen
    size_t end; //Kohta, johon säie lopettaa lukemisen
    int *counts; //Säilyttää toistettujen merkkien lukumäärät
    unsigned char *chars; //Säilyttää merkit
    int runs; //Kuinka monta eri merkkiä oli kokonaisuudessaan
} ThreadData;

//Funktio, joka tiivistää tiedoston
void *compress(void *arg) {

    //Luodaan säie, käyttäen rakennetta [AI]
    ThreadData *t = (ThreadData *)arg;

    //Muuttujat (INT, koska fgetc palauttaa arvot tavuina)
    int n = 0; //Lukumäärä
    int prev = EOF; //Aikaisempi merkki
    t->runs = 0; //Eri merkkien määrä (alkuun 0)

    //Käydään tiedostoa läpi aloitus pisteestä lopetuspisteeseen
    for (size_t i=t->start; i<t->end; i++){
        //Luetaan merkki kerrallaan [AI]
        int cur = (unsigned char)t->data[i];
        //Jos tämän hetkinen merkki on sama kuin aikaisempi kasvata lukumäärää [3],[4]
        if (cur == prev){
            n++;
        }else{
             //Jos nykyinen merkki on eri kuin aikaisempi ja lukumäärä isompi kuin 0 [3],[4]
            if (n > 0){
                //Kirjoita lukumäärä talteen ja merkki merkkinä, sekä lisää eri merkkien määrää
                t->counts[t->runs]=n;
                t->chars[t->runs]=prev;
                t->runs++;
            }
            //Muuta aikaisempi merkki nykyiseen & lukumäärä takaisin 1 [3],[4]
            prev=cur;
            n=1;
        }
    }
    //Kompressoi vielä viimeinen numero ja sen lukumäärä, sekä eri merkkien määrä [3],[4]
    if (n > 0) {
        t->counts[t->runs]=n;
        t->chars[t->runs]=prev;
        t->runs++;
    }
    //Älä palauta mitään
    return NULL;
}

//Main funktio (hallitsee komentorivin käskyt)
int main(int argc, char *argv[]) {

    //Tarkista, että ainakin yksi tiedosto annettiin
    if(argc<2){
        fprintf(stderr,"pzip: file1 [file2 ...]\n");
        exit(1);
    }

    //Käytettävissä olevien ytimien määrä [AI]
    int num_threads = get_nprocs();

    //Muuttujat, joiden avulla säikeet toimivat yhdessä
    int n=0; //Peräkkäisten merkkien määrä
    int prev=EOF; //Aikaisempi merkki

    //Käy läpi kaikki tiedostot
    for (int k=1; k<argc; k++){

        //Avataan tiedosto lukutilassa
        FILE *fp = fopen(argv[k], "r");

        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fp == NULL){
            fprintf(stderr,"pzip: cannot open file\n");
            exit(1);
        }
        //Avataan filedescriptorina fstat() ja mmap() tarvitsee int [AI]
        int fd = fileno(fp);

        //Bufferi, johon tallennetaan tiedoston tietoja, kuten koko [AI]
        struct stat buffer;
        //Virheen tarkistus onnistuiko tiedoston avaaminen
        if (fstat(fd, &buffer)<0){
            fprintf(stderr,"pzip: cannot open file\n");
            fclose(fp);
            exit(1);
        }

        //Tiedoston koko
        size_t size=buffer.st_size;

        //Jos tiedosto on tyhjä jatketaan eteenpäin
        if (size==0){
            fclose(fp);
            continue;
        }

        //Tallennetaan tiedosto muistiin [AI]
        char *data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);

        //Virheen tarkistus onnistuiko tiedoston tallentaminen muistiin [AI]
        if (data==MAP_FAILED) {
            fclose(fp);
            exit(1);
        }

        //Säikeiden määrä
        size_t threads=(size_t)num_threads;

        //Säikeitä ei saa luoda enemmän, kuin tavuja tiedostossa
        if (threads>size){
            threads=size;
        }

        //Säikeiden taulukot [1]
        pthread_t tid[threads];
        ThreadData tdata[threads];

        //Säikeen käsiteltäväksi annettu osa
        size_t chunk=size/threads;

        //Jaetaan tiedosto osiin säikeiden käsiteltäväksi
        for (size_t i=0; i<threads; i++) {
            //Tiedoston osoite muistissa ja mistä kohtaa säie aloittaa
            tdata[i].data=data;
            tdata[i].start=i*chunk;

            //Säikeen lopetus kohta
            if (i==threads-1){
                tdata[i].end = size;
            }else{
                tdata[i].end = (i+1)*chunk;
            }
                
            //Säikeen osan pituus [AI]
            size_t length = tdata[i].end-tdata[i].start;
            //Varataan muisti merkkeille ja lukumäärille
            tdata[i].counts=malloc(length*sizeof(int));
            tdata[i].chars=malloc(length*sizeof(unsigned char));

            //Virheen tarkistus onnistuiko muistin varaus
            if (tdata[i].counts==NULL || tdata[i].chars==NULL){
                fprintf(stderr,"pzip: malloc failed\n");
                exit(1);
            }
            //Luodaan uusi säie [1]
            if (pthread_create(&tid[i], NULL, compress, &tdata[i])!=0){
                fprintf(stderr,"pzip: thread creation failed\n");
                exit(1);
            }
        }

        //Odotetaan kaikkien säikeiden valmistuvan
        for (size_t i=0; i<threads; i++){
            //Virheen tarkistus onnistuiko säikeet [1]
            if (pthread_join(tid[i],NULL)!=0){
                fprintf(stderr,"pzip: thread join failed\n");
                exit(1);
            }
        }

        //Yhdistetään kaikkien säikeiden tulokset yhteen käymällä kaikki säikeet läpi
        for (size_t i=0; i<threads; i++){
            //Käydään säikeen kaikki data läpi
            for (int j=0; j<tdata[i].runs; j++){
                //Nykyinen merkki [AI]
                int cur=(unsigned char)tdata[i].chars[j];
                //Jos tämän hetkinen merkki on sama kuin aikaisempi, jos on yhdistä merkki ryhmät [3],[4]
                if (cur==prev) {
                    n+=tdata[i].counts[j];
                }else{
                    //Jos nykyinen merkki on eri kuin aikaisempi ja lukumäärä isompi kuin 0 [3],[4]
                    if (n>0){
                        //Tulosta merkit standardi syötteeseen [2], [AI]
                        fwrite(&n, sizeof(int),1,stdout);
                        unsigned char output_char = (unsigned char)prev;
                        fwrite(&output_char, sizeof(unsigned char),1,stdout);
                    }
                    //Muuta aikaisempi merkki nykyiseen & lukumääräksi ryhmän alkuperäinen määrä [3],[4]
                    prev=cur;
                    n=tdata[i].counts[j];
                }
            }
            //Vapauta muisti
            free(tdata[i].counts);
            free(tdata[i].chars);
        }
        //Sulje tiedosto [AI]
        munmap(data, size);
        fclose(fp);
    }

    //Kompressoi vielä viimeinen numero ja sen lukumäärä [2], [AI]
    if (n>0){
        fwrite(&n, sizeof(int),1,stdout);
        unsigned char output_char = (unsigned char)prev;
        fwrite(&output_char, sizeof(unsigned char),1,stdout);
    }
    exit(0);
}

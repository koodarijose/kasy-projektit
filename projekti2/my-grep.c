// my-grep.c Tulostaa rivei, joilla hakusana esiintyy 
#include <stdio.h>
#include <stdlib.h>


int contains(char *pLinee, char *pTerm) // palauttaa 1 jos haettava sana löytyy riviltä ja muuten se palauttaaa 0
{
    // Koklaa rivin jokasta kohtaa aloituskohtana
    for (int iStartting = 0; pLinee[iStartting] != '\0'; iStartting++) {
        int iSameletter = 0;

        while (pTerm[iSameletter] != '\0' && pLinee[iStartting + iSameletter] == pTerm[iSameletter]) {
            iSameletter++;
        } // Laskee et monta peräkkäistä kirjainta on samoja

        if (pTerm[iSameletter] == '\0') {
            return 1;

        }// Hakusana löyty
    }
    return 0;
}

void search(FILE *pFile, char *pTerm) // Lukee tiedostoo rivi kerrallaan ja tulostaa rivit, joilla hakusana on
{
    char *pLinee = NULL;
    size_t size = 0;

    while (getline(&pLinee, &size, pFile) != -1) { 
        if (contains(pLinee, pTerm)) {



            printf("%s", pLinee);
        } // Rivi voi olla minkä pituinen tahansa ja getline kasvattaa puskurii kun tarvii
    }

    free(pLinee);
}

int main(int iArgumentscount, char *aArguments[])
{

    if (iArgumentscount < 2) {
        printf("my-grep: searchterm [file ...]\n"); // Hakusana on pakollinen
        exit(1);
    }

    // Tässä iedostoja ei annettu, joten katsotaan käyttäjän syötettä
    if (iArgumentscount == 2) {
        search(stdin, aArguments[1]);
        return 0;
     }






    // aArguments[1] = hakusana täten tiedostot alkaa indeksistä 2
    for (int iNumber = 2; iNumber < iArgumentscount; iNumber++) {
        FILE *pFile = fopen(aArguments[iNumber], "r");
        if (pFile == NULL) {
            printf("my-grep: cannot open file\n");

            exit(1);  // Tiedostoa ei voitu avaa
        }

        search(pFile, aArguments[1]);
        fclose(pFile);
    }

    return 0;
}

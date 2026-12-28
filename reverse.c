/* Käyttöjärjestelmät ja systeemiohjelmointi */
/* Jose Näkki & Aaron Mäkinen */
/* 20.12.2026 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

/* Linkitetyn listan solmu, johon tallennetaan yksi luettu rivi */
typedef struct Solmu
{
    char *aRivi;              /* Rivin merkkijono omassa puskurissa */
    struct Solmu *pSeuraava;  /* Osoitin seuraavaan (aiemmin luettuun) solmuun */
} SOLMU;

/* Vapauttaa koko linkitetyn listan ja sen rivipuskurit */
static void TyhjennaLista(SOLMU *pAlku)
{
    SOLMU *pTemp = NULL;

    while (pAlku != NULL)
    {
        pTemp = pAlku;
        pAlku = pAlku->pSeuraava;

        free(pTemp->aRivi);
        free(pTemp);
    }
}

/* Sulkee tiedostot, jos ne eivät ole stdin/stdout */
static void SuljeTiedostot(FILE *pSisaan, FILE *pUlos)
{
    if (pSisaan != NULL && pSisaan != stdin)
    {
        fclose(pSisaan);
    }
    if (pUlos != NULL && pUlos != stdout)
    {
        fclose(pUlos);
    }
}

int main(int argc, char *argv[])
{
    FILE *pSisaan = stdin;    /* Oletuksena luetaan standardisyötteestä */
    FILE *pUlos = stdout;     /* Oletuksena tulostetaan standarditulosteeseen */

    SOLMU *pAlku = NULL;      /* LIFO-listan kärki (viimeisin rivi) */
    SOLMU *pUusi = NULL;
    SOLMU *pNykyinen = NULL;

    char *aRivi = NULL;       /* getline-puskuri */
    size_t iKoko = 0;         /* Puskurin varattu koko */
    ssize_t iLuetut = 0;      /* Viimeksi luetun rivin pituus */

    /* Tarkistetaan komentoriviargumenttien määrä */
    if (argc > 3)
    {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return 1;
    }

    /* Avataan syötetiedosto, jos sellainen annettiin */
    if (argc >= 2)
    {
        pSisaan = fopen(argv[1], "r");
        if (pSisaan == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }
    }

    /* Jos sekä syöte- että tulostustiedosto on annettu, estetään ylikirjoitus */
    if (argc == 3)
    {
        struct stat TiedostoIn;
        struct stat TiedostoOut;

        if (stat(argv[1], &TiedostoIn) == 0 && stat(argv[2], &TiedostoOut) == 0)
        {
            if (TiedostoIn.st_ino == TiedostoOut.st_ino &&
                TiedostoIn.st_dev == TiedostoOut.st_dev)
            {
                fprintf(stderr, "Input and output file must differ\n");
                SuljeTiedostot(pSisaan, pUlos);
                return 1;
            }
        }

        pUlos = fopen(argv[2], "w");
        if (pUlos == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            SuljeTiedostot(pSisaan, pUlos);
            return 1;
        }
    }

    /* Luetaan tiedosto rivi kerrallaan ja lisätään solmut listan alkuun */
    while ((iLuetut = getline(&aRivi, &iKoko, pSisaan)) != -1)
    {
        pUusi = (SOLMU *)malloc(sizeof(SOLMU));
        if (pUusi == NULL)
        {
            fprintf(stderr, "malloc failed\n");
            free(aRivi);
            TyhjennaLista(pAlku);
            SuljeTiedostot(pSisaan, pUlos);
            return 1;
        }

        /* Varataan erillinen tila riville, jotta getline voi käyttää omaa puskuriaan */
        pUusi->aRivi = (char *)malloc((size_t)iLuetut + 1);
        if (pUusi->aRivi == NULL)
        {
            fprintf(stderr, "malloc failed\n");
            free(pUusi);
            free(aRivi);
            TyhjennaLista(pAlku);
            SuljeTiedostot(pSisaan, pUlos);
            return 1;
        }

        memcpy(pUusi->aRivi, aRivi, (size_t)iLuetut + 1);

        /* Päivitetään kärki osoittamaan uuteen solmuun */
        pUusi->pSeuraava = pAlku;
        pAlku = pUusi;
    }

    /* Varmistetaan, ettei silmukka katkennut varsinaiseen lukuvirheeseen */
    if (ferror(pSisaan))
    {
        fprintf(stderr, "error: reading input failed\n");
        free(aRivi);
        TyhjennaLista(pAlku);
        SuljeTiedostot(pSisaan, pUlos);
        return 1;
    }

    /* getline-puskuria ei enää tarvita */
    free(aRivi);

    /* Tulostetaan rivit käänteisessä järjestyksessä */
    pNykyinen = pAlku;
    while (pNykyinen != NULL)
    {
        fprintf(pUlos, "%s", pNykyinen->aRivi);
        pNykyinen = pNykyinen->pSeuraava;
    }

    /* Siivotaan muisti ja tiedostokahvat */
    TyhjennaLista(pAlku);
    SuljeTiedostot(pSisaan, pUlos);

    return 0;
}
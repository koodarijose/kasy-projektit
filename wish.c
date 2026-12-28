/*
    Käyttöjärjestelmät ja systeemiohjelmointi
    Jose Näkki & Aaron Mäkinen
    28.12.2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void TulostaVirhe(void)
{
    char aViesti[] = "An error has occurred\n";
    ssize_t iKirjoitettu = write(STDERR_FILENO, aViesti, strlen(aViesti));
    (void)iKirjoitettu;
}

int main(int argc, char *argv[])
{
    FILE *pSyote = stdin;
    char *aRivi = NULL;
    size_t iKoko = 0;
    ssize_t iLuetut;
    int iBatchTila = 0;

    if (argc > 2)
    {
        TulostaVirhe();
        exit(1);
    }

    if (argc == 2)
    {
        pSyote = fopen(argv[1], "r");

        if (pSyote == NULL)
        {
            TulostaVirhe();
            exit(1);
        }

        iBatchTila = 1;
    }

    while (1)
    {
        if (iBatchTila == 0)
        {
            printf("wish> ");
            fflush(stdout);
        }

        iLuetut = getline(&aRivi, &iKoko, pSyote);

        if (iLuetut == -1)
        {
            break;
        }

        /* Poistetaan lopun rivinvaihto */
        if (iLuetut > 0 && aRivi[iLuetut - 1] == '\n')
        {
            aRivi[iLuetut - 1] = '\0';
        }

        /* Ohitetaan tyhjat tai pelkkaa valilyontia sisaltavat rivit */
        char *pSiivottu = aRivi;
        while (*pSiivottu == ' ' || *pSiivottu == '\t')
        {
            pSiivottu++;
        }

        if (*pSiivottu == '\0')
        {
            continue;
        }

        /* Alustava exit-tarkistus */
        if (strcmp(pSiivottu, "exit") == 0)
        {
            break;
        }

        TulostaVirhe();
    }

    free(aRivi);

    if (pSyote != stdin)
    {
        fclose(pSyote);
    }

    exit(0);
}
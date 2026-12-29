/*
    Käyttöjärjestelmät ja systeemiohjelmointi
    Jose Näkki & Aaron Mäkinen
    29.12.2026

    Unix Shell (wish)

 */

#define _POSIX_C_SOURCE 200809L

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGIT 128               /* Enimmäismäärä argumentteja per komento */
#define MAX_TAUSTAPROSESSIT 128     /* Enimmäismäärä rinnakkaisia lapsiprosesseja */

/* Tulostaa virheilmoituksen */ 
static void TulostaVirhe(void)
{
    char aViesti[] = "An error has occurred\n";
    ssize_t iKirjoitettu = write(STDERR_FILENO, aViesti, strlen(aViesti));
    (void)iKirjoitettu;
}

/* Vapauttaa polkujen muistin */
static void VapautaPolut(char **paPolut, int iPolkuMaara)
{
    int i;

    if (paPolut == NULL)
    {
        return;
    }

    for (i = 0; i < iPolkuMaara; i++)
    {
        free(paPolut[i]);
    }

    free(paPolut);
}

/* Alustaa oletushakupoluksi /bin-hakemiston */
/* Palauttaa taulukon osoittimen ja asettaa polkujen määrän *piPolkuMaara-muuttujaan */
static char **AlustaOletusPolku(int *piPolkuMaara)
{
    char **paPolut = malloc(sizeof(char *));

    if (paPolut == NULL)
    {
        *piPolkuMaara = 0;
        return(NULL);
    }

    paPolut[0] = strdup("/bin");

    if (paPolut[0] == NULL)
    {
        free(paPolut);
        *piPolkuMaara = 0;
        return(NULL);
    }

    *piPolkuMaara = 1;
    return(paPolut);
}

/* Pilkkoo välilyönneillä ja tabulaattoreilla erotetun merkkijonon argv-taulukoksi */
/* Palauttaa löydettyjen argumenttien määrän */
static int PilkoArgumentit(char *aRivi, char *aArgv[], int iMaxArg)
{
    int iMaara = 0;
    char *pTallenne = NULL;
    char *pOsa = strtok_r(aRivi, " \t", &pTallenne);

    while (pOsa != NULL && iMaara < iMaxArg - 1)
    {
        aArgv[iMaara] = pOsa;
        iMaara++;
        pOsa = strtok_r(NULL, " \t", &pTallenne);
    }

    aArgv[iMaara] = NULL;
    return(iMaara);
}

/* Jakaa komennon ja mahdollisen '>' -uudelleenohjauksen kohdetiedoston */
/* Palauttaa 0 onnistuessa ja -1 jos uudelleenohjausmerkkejä on useampia */
static int JaaUudelleenohjaus(char *aKomento, char **ppKomentoOsa, char **ppTiedostoOsa)
{
    char *pMerkki = strchr(aKomento, '>');

    if (pMerkki == NULL)
    {
        *ppKomentoOsa = aKomento;
        *ppTiedostoOsa = NULL;
        return(0);
    }

    /* Useampi '>' ei ole sallittu */
    if (strchr(pMerkki + 1, '>') != NULL)
    {
        return(-1);
    }

    *pMerkki = '\0';
    *ppKomentoOsa = aKomento;
    *ppTiedostoOsa = pMerkki + 1;
    return(0);
}

/* Etsii suoritettavan binäärin hakupolusta X_OK-käyttöoikeudella */
/* Palauttaa dynaamisesti varatun polun tai NULL, jos ohjelmaa ei löydy */
static char *EtsiSuoritettava(const char *pKomento, char **paPolut, int iPolkuMaara)
{
    int i;

    if (iPolkuMaara == 0 || paPolut == NULL)
    {
        return(NULL);
    }

    for (i = 0; i < iPolkuMaara; i++)
    {
        size_t iPituus = strlen(paPolut[i]) + 1 + strlen(pKomento) + 1;
        char *aKokoPolku = malloc(iPituus);

        if (aKokoPolku == NULL)
        {
            return(NULL);
        }

        snprintf(aKokoPolku, iPituus, "%s/%s", paPolut[i], pKomento);

        if (access(aKokoPolku, X_OK) == 0)
        {
            return(aKokoPolku);
        }

        free(aKokoPolku);
    }

    return(NULL);
}

/* Käynnistää ulkoisen komennon lapsiprosessissa execv-kutsulla */
/* Jos pKohdeTiedosto on annettu, ohjaa sekä stdoutin että stderrin tiedostoon */
/* Palauttaa lapsiprosessin PID:n tai -1 virhetilanteessa */
static pid_t AjaUlkoinenKomento(char *aArgv[], const char *pKohdeTiedosto, char **paPolut, int iPolkuMaara)
{
    char *pPolku = EtsiSuoritettava(aArgv[0], paPolut, iPolkuMaara);
    
    if (pPolku == NULL)
    {
        TulostaVirhe();
        return(-1);
    }

    pid_t iPid = fork();

    if (iPid < 0)
    {
        TulostaVirhe();
        free(pPolku);
        return(-1);
    }

    if (iPid == 0)
    {
        /* Uudelleenohjaus katkaisee olemassa olevan tiedoston ja korvaa molemmat virrat */
        if (pKohdeTiedosto != NULL)
        {
            int iFd = open(pKohdeTiedosto, O_WRONLY | O_CREAT | O_TRUNC, 0666);

            if (iFd < 0)
            {
                TulostaVirhe();
                _exit(1);
            }

            if (dup2(iFd, STDOUT_FILENO) < 0 || dup2(iFd, STDERR_FILENO) < 0)
            {
                close(iFd);
                TulostaVirhe();
                _exit(1);
            }

            close(iFd);
        }

        execv(pPolku, aArgv);
        TulostaVirhe();
        _exit(1);
    }

    free(pPolku);
    return(iPid);
}

int main(int argc, char *argv[])
{
    FILE *pSyote = stdin;
    char *aRivi = NULL;
    size_t iKoko = 0;
    ssize_t iLuetut;
    int iBatchTila = 0;
    int iPolkuMaara = 0;
    char **paPolut = NULL;

    /* Hyväksytään vain vuorovaikutteinen tila (0 arg) tai eräajo (1 arg) */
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

    paPolut = AlustaOletusPolku(&iPolkuMaara);

    if (paPolut == NULL)
    {
        TulostaVirhe();

        if (pSyote != stdin)
        {
            fclose(pSyote);
        }

        exit(1);
    }

    while (1)
    {
        pid_t aLapset[MAX_TAUSTAPROSESSIT];
        int iLapsiMaara = 0;
        int iLopetaShell = 0;
        char *pTallenneRivi = NULL;
        char *pSegmentti = NULL;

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

        /* Pilkotaan rivi '&'-merkillä rinnakkaisiksi komento-segmenteiksi */
        pSegmentti = strtok_r(aRivi, "&", &pTallenneRivi);

        while (pSegmentti != NULL)
        {
            char *aArgv[MAX_ARGIT];
            char *aTiedostoArgv[MAX_ARGIT];
            char *pKomentoOsa = NULL;
            char *pTiedostoOsa = NULL;
            const char *pKohdeTiedosto = NULL;
            int iArgMaara;
            int iTiedostoArgMaara;

            if (JaaUudelleenohjaus(pSegmentti, &pKomentoOsa, &pTiedostoOsa) != 0)
            {
                TulostaVirhe();
                pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                continue;
            }

            iArgMaara = PilkoArgumentit(pKomentoOsa, aArgv, MAX_ARGIT);

            /* Validoidaan uudelleenohjauksen molemmat puolet */
            if (pTiedostoOsa != NULL)
            {
                iTiedostoArgMaara = PilkoArgumentit(pTiedostoOsa, aTiedostoArgv, MAX_ARGIT);

                if (iArgMaara == 0 || iTiedostoArgMaara != 1)
                {
                    TulostaVirhe();
                    pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                    continue;
                }

                pKohdeTiedosto = aTiedostoArgv[0];
            }
            else if (iArgMaara == 0)
            {
                pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                continue;
            }

            /* Sisäinen komento exit */
            if (strcmp(aArgv[0], "exit") == 0)
            {
                if (iArgMaara != 1)
                {
                    TulostaVirhe();
                }
                else
                {
                    iLopetaShell = 1;
                    break;
                }

                pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                continue;
            }

            /* Sisäinen komento cd */
            if (strcmp(aArgv[0], "cd") == 0)
            {
                if (iArgMaara != 2 || chdir(aArgv[1]) != 0)
                {
                    TulostaVirhe();
                }

                pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                continue;
            }

            /* Sisäinen komento path */
            if (strcmp(aArgv[0], "path") == 0)
            {
                VapautaPolut(paPolut, iPolkuMaara);
                paPolut = NULL;
                iPolkuMaara = 0;

                if (iArgMaara > 1)
                {
                    int i;
                    paPolut = malloc(sizeof(char *) * (size_t)(iArgMaara - 1));

                    if (paPolut == NULL)
                    {
                        TulostaVirhe();
                        pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                        continue;
                    }

                    for (i = 1; i < iArgMaara; i++)
                    {
                        paPolut[i - 1] = strdup(aArgv[i]);

                        if (paPolut[i - 1] == NULL)
                        {
                            VapautaPolut(paPolut, i - 1);
                            paPolut = NULL;
                            iPolkuMaara = 0;
                            TulostaVirhe();
                            break;
                        }

                        iPolkuMaara++;
                    }
                }

                pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
                continue;
            }

            /* Ulkoiset komennot käynnistetään rinnan ja kerätään odotettaviksi */
            if (iLapsiMaara < MAX_TAUSTAPROSESSIT)
            {
                pid_t iPid = AjaUlkoinenKomento(aArgv, pKohdeTiedosto, paPolut, iPolkuMaara);

                if (iPid > 0)
                {
                    aLapset[iLapsiMaara] = iPid;
                    iLapsiMaara++;
                }
            }
            else
            {
                TulostaVirhe();
            }

            pSegmentti = strtok_r(NULL, "&", &pTallenneRivi);
        }

        /* Odotetaan kaikki käynnistetyt rinnakkaiset lapsiprosessit ennen uutta kehotetta */
        for (int i = 0; i < iLapsiMaara; i++)
        {
            int iTila = 0;
            waitpid(aLapset[i], &iTila, 0);
        }

        if (iLopetaShell != 0)
        {
            break;
        }
    }

    free(aRivi);
    VapautaPolut(paPolut, iPolkuMaara);

    if (pSyote != stdin)
    {
        fclose(pSyote);
    }

    exit(0);
}
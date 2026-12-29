//pakka tiedostoja run length koodauksella
#include <stdio.h>
#include <stdlib.h>


void writelettericountti(int iCountti, char cLetteri) // Kirjottaa lukumäärän 4 tavuna ja sitten kirjain 1 tavu
{
    if (iCountti > 0) {


        fwrite(&iCountti, sizeof(int), 1, stdout); // int vie 4 tavua
        fwrite(&cLetteri, sizeof(char), 1, stdout);
    }
}

int main(int iArgumentscount, char *aArguments[])
{
    
    if (iArgumentscount < 2) {

        printf("my-zip: file1 [file2 ...]\n");
        exit(1); // vähintään yks tiedosto on pakollinen
    }

    // Silmukan ulkopuolel jotta sama jakso psytyy jatkua seuraavassa tiedostossa
    int iCountti = 0;
    char cPrevious = '\0';


    for (int iNumbers = 1; iNumbers < iArgumentscount; iNumbers++) {
        FILE *pFile = fopen(aArguments[iNumbers], "r");
        if (pFile == NULL) {

            printf("my-zip: cannot open file\n");
            exit(1);
        }

        
        char cLetteri;  // Lukee kirjaimen kerrallaan ja loppuu kun tiedosto loppuu

        while (fread(&cLetteri, sizeof(char), 1, pFile) == 1) {
            if (cLetteri == cPrevious) {


                iCountti++;
            } else {
               
                writelettericountti(iCountti, cPrevious);
                cPrevious = cLetteri;

                iCountti = 1;
		// kirjain vaihtui joten edellinen jakso on valmis
            }
        }

        fclose(pFile);
    }

    
    writelettericountti(iCountti, cPrevious);  // Viimein jakso on vielä kirjoittamatta

    return 0;
}

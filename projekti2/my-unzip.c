// my-unzip pystyy purkaamaa my-zip ohjelmalla pakatut tiedostot
#include <stdio.h> 

#include <stdlib.h>

int main(int iArgumentscount, char *aArguments[])
{
    
    if (iArgumentscount < 2) {


        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int iNumbers = 1; iNumbers < iArgumentscount; iNumbers++) {
        FILE *pFile = fopen(aArguments[iNumbers], "r");

        if (pFile == NULL) {

            printf("my-unzip: cannot open file\n");
            exit(1);

        }


        int iCountti;
        char cLetteri;

        // Lukee 4 tavun lukumäärän ja sitten 1 tavun kirjaimen
        while (fread(&iCountti, sizeof(int), 1, pFile) == 1 && fread(&cLetteri, sizeof(char), 1, pFile) == 1) {
          
            for (int i = 0; i < iCountti; i++) {

                printf("%c", cLetteri); // Tulostaa kirjaime niin monta kertaa kuin lukumäärä  on
            }
        }

        fclose(pFile);
    }

    return 0;
}

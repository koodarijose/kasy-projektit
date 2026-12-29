//tulostaa tiedostojen sisällön
#include <stdio.h>
#include <stdlib.h>

int main(int iArgumentscount, char *aArguments[])
{
    char aBuffer[4096];

    // aArguments[0] ohjelman nimi ja tiedostot alkaa ykkösestä
    for (int iNumber = 1; iNumber < iArgumentscount; iNumber++) {
        FILE *pFile = fopen(aArguments[iNumber], "r");
        if (pFile == NULL) {
            
	printf("my-cat: cannot open file\n");
            exit(1);
        }



        // Lukee rivii kerrallaa kunnes tiedosto loppuu
        while (fgets(aBuffer, sizeof(aBuffer), pFile) != NULL) {
            printf("%s", aBuffer);
        }

        fclose(pFile);
    }

    return 0;
}


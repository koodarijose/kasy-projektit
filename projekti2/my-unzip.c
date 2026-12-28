// my unzip will open files that was compressed with my zip
#include <stdio.h> 

#include <stdlib.h>

int main(int argumentscount, char *arguments[])
{
    
    if (argumentscount < 2) {


        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int numbers = 1; numbers < argumentscount; numbers++) {
        FILE *file = fopen(arguments[numbers], "r");

        if (file == NULL) {

            printf("my-unzip: cannot open file\n");
            exit(1);

        }


        int countti;
        char letteri;

        // will read the 4 byte count and then it will read 1 byte letter
        while (fread(&countti, sizeof(int), 1, file) == 1 && fread(&letteri, sizeof(char), 1, file) == 1) {
          
            for (int i = 0; i < countti; i++) {

                printf("%c", letteri); //prints the letter as many times as count value is
            }
        }

        fclose(file);
    }

    return 0;
}

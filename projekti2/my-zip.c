// my-zip compresses files with run legnt compressing
#include <stdio.h>
#include <stdlib.h>


void writelettericountti(int countti, char letteri) //this writes count as 4 bytes and then leter as 1
{
    if (countti > 0) {


        fwrite(&countti, sizeof(int), 1, stdout); //int takes 4 nytesd
        fwrite(&letteri, sizeof(char), 1, stdout);
    }
}

int main(int argumentscountti, char *arguments[])
{
    
    if (argumentscountti < 2) {

        printf("my-zip: file1 [file2 ...]\n");
        exit(1); //file required
    }

    // here outside the loop so that the run can continue the next file
    int countti = 0;
    char previous = '\0';


    for (int numbers = 1; numbers < argumentscountti; numbers++) {
        FILE *file = fopen(arguments[numbers], "r");
        if (file == NULL) {

            printf("my-zip: cannot open file\n");
            exit(1);
        }

        
        char letteri;  //will read one letter every time until the file will end

        while (fread(&letteri, sizeof(char), 1, file) == 1) {
            if (letteri == previous) {


                countti++;
            } else {
               
                writelettericountti(countti, previous);
                previous = letteri;

                countti = 1;
		// the letter changes so the old run is now finished
            }
        }

        fclose(file);
    }

    
    writelettericountti(countti, previous);  // waits for last run to be writtren

    return 0;
}

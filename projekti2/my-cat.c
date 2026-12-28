// my-cat prints whats inside the file
#include <stdio.h>
#include <stdlib.h>

int main(int argumentscount, char *arguments[])
{
    char buffer[4096];

    //arguments[0] is the name of the  program so the files starts from 1
    for (int number = 1; number < argumentscount; number++) {
        FILE *file = fopen(arguments[number], "r");
        if (file == NULL) {
            
	printf("my-cat: cannot open file\n");
            exit(1);
        }



        //reads one line when it is its turn until the file ends
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }

        fclose(file);
    }

    return 0;
}


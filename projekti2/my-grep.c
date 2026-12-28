// file prints lines that has contains the search term
#include <stdio.h>
#include <stdlib.h>


int contains(char *linee, char *term) //returns 1 if the term is somewhere and otherwise it give 0 back
{
    // tries every position of the line as the starting point
    for (int startting = 0; linee[startting] != '\0'; startting++) {
        int sameletter = 0;

        while (term[sameletter] != '\0' && linee[startting + sameletter] == term[sameletter]) {
            sameletter++;
        } //how many letter in row  is the same

        if (term[sameletter] == '\0') {
            return 1;
        }//it was found
    }
    return 0;
}

void search(FILE *file, char *term) //reads line by line the file and then prints the matching lines there
{
    char *linee = NULL;
    size_t size = 0;

    while (getline(&linee, &size, file) != -1) { 
        if (contains(linee, term)) {



            printf("%s", linee);
        } //lines can be any lenght, get line makes bigger line when it is needed
    }

    free(linee);
}

int main(int argumentscount, char *arguments[])
{

    if (argumentscount < 2) {
        printf("my-grep: searchterm [file ...]\n"); //searchterm required
        exit(1);
    }

    // no files given, so read what the user types or pipes in
    if (argumentscount == 2) {
        search(stdin, arguments[1]);
        return 0;
     }






    // arguments[1] is the search term, so the files start from 2
    for (int number = 2; number < argumentscount; number++) {
        FILE *file = fopen(arguments[number], "r");
        if (file == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);  //arguents are
        }

        search(file, arguments[1]);
        fclose(file);
    }

    return 0;
}

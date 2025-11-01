#include <stdio.h>
#include <string.h>
#include <stdlib.h>

FILE *infile;
FILE *outfile;

char* encoding_string = "0";
int sign = 0;
int indx = 0;
int encoding_string_length = 0;

char encode(char c){

    int hex_value = encoding_string[indx] - '0';

    if ('0' <= c && c <= '9'){
        c = '0' + ((c - '0' + sign * hex_value + 10) % 10); 
    
    }
    else if ('a' <= c && c <= 'z') {
        c = 'a' + ((c - 'a' + sign * hex_value + 26) % 26); 
    }
    else if ('A' <= c && c <= 'Z') {
        c = 'A' + ((c - 'A' + sign * hex_value + 26) % 26); 
    }

    indx++;

    if (indx == encoding_string_length){
        indx = 0;
    }

    return c;
}

int main(int argc, char **argv) {
    infile = stdin;
    outfile = stdout;

    int debug = 1;
    for (int i = 1; i <argc; i++) {

        if (strncmp(argv[i], "+E", 2) == 0) {
            char *str = argv[i];
            encoding_string = str + 2;
            sign = 1;
        }

        else if (strncmp(argv[i], "-E", 2) == 0) {
            char *str = argv[i];
            encoding_string = str + 2;
            sign = -1;
        }

        else if (strcmp(argv[i], "-D") == 0) {
            debug = 0; 

        }
        else if (strcmp(argv[i], "+D") == 0) {
            debug = 1;

        } 

        else if (strncmp(argv[i], "-i", 2) == 0) {
            infile = fopen(argv[i] + 2, "r");
            if (infile == NULL) {
                fprintf(stderr, "Error opening input file: %s\n", argv[i] + 2);
                exit(1);
            }
        }

        else if (strncmp(argv[i], "-o", 2) == 0) {
            outfile = fopen(argv[i] + 2, "w");
            if (outfile == NULL) {
                fprintf(stderr, "Error opening output file: %s\n", argv[i] + 2);
                exit(1);
            }
        }

        else if (debug == 1) {
            fprintf(stderr, "%s\n", argv[i]);
        } 
    }
    encoding_string_length = 0;
    while (encoding_string[encoding_string_length] != '\0') {
        encoding_string_length++;
    }

    char c;
    while (1) {
        c = getc(infile);
        if (feof(infile)){
            break;
        }
        fputc(encode(c), outfile);    
    }

    if (infile != stdin) {
        fclose(infile);
    }
    if (outfile != stdout) {
        fclose(outfile);
    }
    
    return 0;
}



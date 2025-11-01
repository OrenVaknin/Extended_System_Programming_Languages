#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>


typedef struct virus {
    unsigned short SigSize;
    char virusName[16];
    unsigned char* sig;
} virus;

typedef struct link {
    struct link* nextVirus;
    virus* vir;
} link;

int bigEndian = -1; //establishing this as a global variable so i won't need to add an argument to readVirus. It is an error value by default as it's to be read from the file before calling readVirus.

int magicNumber(FILE* infile) {
    char magic[4];
    fread(magic, sizeof(char), 4, infile);
    if (strncmp(magic, "VIRL", 4) == 0) { //used strncmp so i won't have to null terminate or anything of the sort.
        return 0;
    }
    if (strncmp(magic, "VIRB", 4) == 0) {
        return 1;
    }
    return -1; //error, as the magic number does not fit anything.
}

virus* readVirus(FILE* file) {
    char buffer[2];
    if (fread(buffer, sizeof(char), 2, file) != 2) {
        return NULL;
    }

    virus* curVirus = malloc(sizeof(virus));

    if (bigEndian) {
        curVirus->SigSize = (buffer[0] << 8 | (buffer[1])); 
    }
    else { //little endian
        curVirus->SigSize = (buffer[1] << 8 | (buffer[0]));
    }

    if (fread(curVirus->virusName, 1, 16, file) != 16) { //failed to read the entire name
        free(curVirus);
        return NULL;
    }
    
    curVirus->sig = malloc(curVirus->SigSize);
    if(fread(curVirus->sig, 1, curVirus->SigSize, file) != curVirus->SigSize) {
        free(curVirus->sig);
        free(curVirus);
        return NULL;
    }
    return curVirus;
}

void printVirus(virus* virus, FILE* output) {
    fprintf(output, "Virus Name: %s \n", virus->virusName);
    fprintf(output, "Virus Size: %d \n", virus->SigSize);
    fprintf(output, "Signature:");
    for (int i = 0; i < virus->SigSize; i++) {
        fprintf(output, " %02X", virus->sig[i]);
    }
    fprintf(output, "\n");
}

void list_print(link* virus_list, FILE* outfile) {
    link* curVirus = virus_list; //if we work directly with virus_list we won't be able to recover the viruses we've went past.
    while (curVirus != NULL) {
        printVirus(curVirus->vir, outfile);
        fprintf(outfile,"\n");
        curVirus = curVirus->nextVirus;
    }
}

link* list_append(link* virus_list, virus* data) {
    link* newLink = (link*)malloc(sizeof(link)); //i allocate new pointers to all three members of virus because i want to free the data argument after adding it to the linked list.
    if (newLink == NULL) {
        fprintf(stderr, "Memory allocation for a new link has failed.");
        return NULL;
    }
    newLink->vir = data;
    newLink->nextVirus = virus_list; //whether or not virus_list is a NULL is irrelevant, since we append newLink to the beginning - at most, its nextVirus member will be NULL.
    return newLink;
}

void list_free(link* virus_list) {
    while (virus_list != NULL) {
        link* next = virus_list->nextVirus;
        if (virus_list->vir != NULL) { //we do not check if the virus is NULL in list_append, so we should check it here.
            free(virus_list->vir->sig);
            free(virus_list->vir);
        }
        free(virus_list);
        virus_list = next;
    }
}

link* loadSignatures(char* filename) {
    FILE* infile;
    if ((infile = fopen(filename, "r")) == NULL) {
        fprintf(stderr, "Signature file could not be opened.\n");
        return NULL;
    }
    else {
        bigEndian = magicNumber(infile);
        if (bigEndian == -1) {
            fprintf(stderr, "No proper encoding has been read from the file.\n");
            return NULL;
        }
        link* virusList;
        virus* vir;
        while ((vir = readVirus(infile)) != NULL) {
            virusList = list_append(virusList, vir);
        }
        if (virusList == NULL) {
            fprintf(stderr, "Could not read any viruses from the signature file. \n");
        }
        fclose(infile);
        return virusList;
    }
}

void detect_virus (char* buffer, unsigned int size, link* virus_list) {
    link* cur = virus_list;
    int flag = 1;
    while (cur != NULL) {
        for (int i = 0; i <= size - cur->vir->SigSize; i++) {
            if (memcmp(buffer + i, cur->vir->sig, cur->vir->SigSize) == 0) {
                printf("Starting byte of the virus (Hexadecimal): %02X\nVirus name: %s\nSize of virus signature: %hu\n\n", i, cur->vir->virusName, cur->vir->SigSize);
                flag = 0;
            }
        }
        cur = cur->nextVirus;
    }
    if (flag) {
        printf("No viruses were detected.\n");
    }
}

void neutralize_virus(char* filename, int signatureOffset) {
    FILE* infectedFile = fopen(filename, "rb+");
    if (infectedFile == NULL) {
        fprintf(stderr, "File cannot be opened.");
    }
    unsigned char nearRET = 0xC3; //single byte, in line with our hexedit change.

    if (fseek(infectedFile, signatureOffset, SEEK_SET) != 0) {
        fprintf(stderr, "Could not find the offset - error unrelated to user input, should not occur.");
    }
    else {
        fwrite(&nearRET, 1, 1, infectedFile);
        printf("Virus at starting byte: %02X has been neutralized.\n", signatureOffset);
    }
    fclose(infectedFile);
}


int main (int argc, char** argv) {
    char userInput[256];
    link* virusList = NULL;
    
    while(1) {
        printf("Options:\n1) Load Signatures\n2) Print Signatures\n3) Detect Viruses\n4) Fix file\n5) Quit\n");
        fgets(userInput, 256, stdin);
        int option;
        int length;
        // for detecting and fixing viruses:
        char susFile[256];
        int size;
        char buffer[10000];
        sscanf(userInput, "%d", &option);
        printf("\n");
        switch(option) {
            case 1: //loading signatures
                printf("Enter the signature file name:\n");
                fgets(userInput, sizeof(userInput), stdin);
                length = strcspn(userInput, "\n"); //got the idea to use strcspn from a friend
                userInput[length] = '\0';
                list_free(virusList); //handles the NULL case
                virusList = loadSignatures(userInput);
                printf("Loading successful.\n\n");
                break;
            case 2:
                list_print(virusList, stdout);
                break;
            case 3:
                printf("Enter the suspected file:\n");
                fgets(susFile, sizeof(susFile), stdin);
                length = strcspn(susFile, "\n");
                susFile[length] = '\0';
                FILE* susFile_stream =  fopen(susFile, "r");
                int size = fread(buffer, 1, sizeof(buffer), susFile_stream);
                detect_virus(buffer, size, virusList);
                fclose(susFile_stream);
                break;
            case 4: //I'll admit that the arguments for neutralize_virus are throwing me off, i think i could've done it more efficiently with different arguments
                if (susFile != NULL) {
                    link* cur = virusList;
                    while (cur != NULL) {
                        for (int i = 0; i <= size - cur->vir->SigSize; i++) {
                            if (memcmp(buffer + i, cur->vir->sig, cur->vir->SigSize) == 0) {
                                neutralize_virus(susFile, i);
                            }
                        }
                        cur = cur->nextVirus;
                    }
                }
                break;
            case 5:
                return 0; //exits the program.
            default:
                printf("Invalid choice, please try again.");
                break;
        }
    }
}




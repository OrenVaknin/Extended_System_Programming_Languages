#include <stdio.h>
#include <stdlib.h>
#include <string.h>



char* map(char *array, int array_length, char (*f) (char)){
  char* mapped_array = (char*)(malloc(array_length*sizeof(char)));
  /* TODO: Complete during task 2.a */
  //me
  for(int i = 0; i < array_length; i++){
    mapped_array[i] = f(array[i]);
  }
  return mapped_array;
}
char plus_one(char c){
    return c+1;
}

//me
/* Ignores c, reads and returns a character from stdin using fgetc. */
char my_get(char c){
  int res = fgetc(stdin);
  return res;
}

char cprt(char c);
/* If c is a number between 0x20 and 0x7E, cprt prints the character of ASCII value
 c followed by a new line. Otherwise, cprt prints the dot ('.') character. After printing, cprt returns the value of c unchanged. */
char cprt(char c){
  if(c >= 0x20 && c <= 0x7E){
    printf("%c \n",c);
  }
  else{
    printf(". \n");
  }
  return c;
}

char encrypt(char c){
/* Gets a char c and returns its encrypted form by adding 1 to its value. If c is not between 0x1F and 0x7E it is returned unchanged */
  if(c >= 0x1F && c <= 0x7E){
    c = c+1;
  }
  return c;
}

char decrypt(char c){
/* Gets a char c and returns its decrypted form by reducing 1 from its value. If c is not between 0x21 and 0x7F it is returned unchanged */
   if(c >= 0x21 && c <= 0x7F){
    c = c-1;
  }
  return c;
}


char xprt(char c){
/* xprt prints the value of c in a hexadecimal representation followed by a new line, and returns c unchanged. */
//chatgpt for formatting
  printf("%x\n",c);
  return c;
}

char dprt(char c){
/* dprt prints the value of c in a decimal representation followed by a new line, and returns c unchanged. */
  printf("%d\n",c);
  return c;
}
//me
int main(int argc, char **argv){
    char carr[5] ="";
    char *carray = carr;
    //task instructions
    struct fun_desc {
    char *name;
    char (*fun)(char);
    };
    //me
    struct fun_desc menu[] = {
        {"Get String", my_get},
        {"Print",cprt},
        {"Print Decimal", dprt},
        {"Print Hex", xprt},
        {"encrypt", encrypt},
        {"decrypt", decrypt},
        {NULL,NULL}
    };



    int free = 0;
    while(1){
        //me
        char input[5];
        int bound = sizeof(menu)/sizeof(menu[0]) -1;
        printf("Select operation from the following menu: \n");
        for(int i = 0; menu[i].name != NULL; i++){
            printf("%d) %s\n", i, menu[i].name);
        }
        printf("Option: ");
        
        //chatgpt
        if(fgets(input,10,stdin) == NULL){
            printf("EOF\n");
            break;
        }
        //me
        int sel = input[0] - '0';
        if(sel >= 0 && sel <= bound){
            printf("%d Within bounds\n", sel);
            carray = map(carray, 5, menu[sel].fun);
            free = 1;
        }
        else
        {
            printf("Not within bounds\n");
            break;
        }
    }
    if(free == 1)
    {
        free(carray);
    }
    return 0;
}
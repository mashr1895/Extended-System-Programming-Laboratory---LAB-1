#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct fun_desc {
    char *name;
    char index;
    char (*fun)(char);
};
 
char* map(char *array, int array_length, char (*f) (char)){
  char* mapped_array = (char*)(malloc(array_length*sizeof(char)));
  /* TODO: Complete during task 2.a */
  for (int i = 0 ; i < array_length ; i++) {
    mapped_array[i] = f(array[i]);
  }
  return mapped_array;
}

char dprt(char c) {
    printf("%d\n",(c));
    return c;
}

char my_get(char c) {
    int x = fgetc(stdin);
     if (x == EOF)
        return (char)0;
    return (char)x;
}

char encrypt(char c) {
    if (c == 0x7F)
        return 0x20;
    if (c >= 0x20 && c <= 0x7E)
        return c + 1;
    return c;
}

char decrypt(char c) {
    if (c == 0x20)
        return 0x7F;
    if (c >= 0x21 && c <= 0x7E)
        return c - 1;
    return c;
}

char cxprt(char c) {
    if (c >= 0x20 && c <= 0x7E) {
        printf("%c %x\n", c,c );
        return c;
    } else {
        printf(". %x\n" , c);
        return c;
    } 
}

char *carray;

struct fun_desc menu[] = {
    { "Get String",       'g', my_get   },
    { "Print Decimal",    'd', dprt     },
    { "Print Char & Hex", 'c', cxprt    },
    { "Encrypt",          'e', encrypt  },
    { "Decrypt",          'x', decrypt  },
    { NULL, 0, NULL }
};

int main(int argc, char **argv) {
    carray = (char*)malloc(5 * sizeof(char));
    memset(carray, 0, 5);
    
    char buffer[100];

    while (1) {
        printf("Select operation from the following menu:\n");
        
        for (int i = 0; menu[i].name != NULL; i++) {
            printf("%c: %s\n", menu[i].index, menu[i].name);
        }
        printf("Choose an operation by its index letter: ");

        if (fgets(buffer, 100, stdin) == NULL) {
            
            free(carray);
            exit(0);
        }

        char choice = buffer[0];
        int found = 0;

        for (int i = 0; menu[i].name != NULL; i++) {
            if (menu[i].index == choice) {
                found = 1;
                char *new_array = map(carray, 5, menu[i].fun);
                free(carray);
                carray = new_array;

                if (menu[i].fun == my_get) {
                    int ch;
                    while ((ch = fgetc(stdin)) != '\n' && ch != EOF)
                        ;
                }
                break;
            }
        }

        if (!found) {
            printf("function not supported\n");
        }
    }
}

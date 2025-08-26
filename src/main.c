#include <stdio.h>
#include <stdlib.h>
#include <string.h>





int main(int argc, char** argv) {
    if (argc < 2) {
        // TODO
        printf("HELP MENU\n");
        return 0;
    }
    if (argv[2] == NULL) {
        printf("Couldn't take in the arguments\n");
    }
    
    printf("%s", argv[2]);

    return 0;
}

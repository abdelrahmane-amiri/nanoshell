#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    char line[100];

    while(1) {
        printf("nanoshell >");

        fgets(line, sizeof(line), stdin);

        if (strlen(line) == 1){
            continue;
        }

        printf("Tu as tape : %s\n", line);
    }


}
#include "main.h"
extern char **environ;

int env() {
    for (int i = 0; environ[i] != NULL; i++) {
        printf("%s\n", environ[i]);
    }
    return 1;
}

int pwd() {
    char cwd[1024];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("pwd");
    }
}

int cd(char **arg) {
    if (arg[1] == NULL) {
        if (chdir(getenv("HOME")) != 0) {
            perror("cd");
        }
    } else {
        if (chdir(arg[1]) != 0) {
            perror("cd");
        }
    }
    return 1;
}

int main() {

    char line[100];
    char *cut;
    char *arg[10];


    while(1) {
        printf("nanoshell > ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nBye!\n");
            break;
        }

        line[strcspn(line, "\n")] = 0;

        if (strlen(line) == 1){
            continue;
        }

        printf("Tu as tape : %s\n", line);

        cut = strtok(line," ");

        printf("Le premier mot est : %s\n", cut);

        int i = 0;
        while (cut != NULL) {
            arg[i++] = cut;
            cut = strtok(NULL, " ");
        }

        //printf("%s, %s, %s", arg[0], arg[1], arg[2]);
        arg[i] = NULL;

        if (strcmp(arg[0], "cd") == 0) {
            cd(arg);
            continue;
        }

        if (strcmp(arg[0], "pwd") == 0) {
            pwd();
            continue;
        }

        if (strcmp(arg[0], "env") == 0) {
            env();
            continue;
        }

        if (strcmp(arg[0], "exit") == 0) {
            printf("Aurevoir\n");
            break;
        }

        pid_t pid = fork();

        printf("Pere: %d\nFils: %d\n", getpid(), getppid());

        if (pid == 0) {
            execvp(arg[0], arg);
            fprintf(stderr, "nanoshell: commande introuvable : %s\n", arg[0]);
            exit(1);
        }
        else if (pid > 0) {
            waitpid(pid,NULL,0);
        }
        else {
            perror("fork");
        }
    }
}

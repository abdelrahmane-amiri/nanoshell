#ifndef NANOSHELL_H
#define NANOSHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

/* Prototypes des fonctions */
int pwd(void);
int cd(char **arg);

#endif

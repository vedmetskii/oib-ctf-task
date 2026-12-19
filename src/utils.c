#include "utils.h"

#include "stdio.h"
int print_err(char* msg) { return fprintf(stderr, "%s\n", msg); }

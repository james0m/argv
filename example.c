#include <stdio.h>
#include "argv.h"

void
usage() {
    fprintf(stderr, "usage: test_argv [OPTIONS] [--] <mystring>|<myinteger>|<myfloat>|<mydub> \n");
}

int main(int argc, char **argv) {

    argv_context_t c;
    argv_init(&c);

    char** mystring  = argv_string(&c, "mystring", "a string value for example", NULL, "-a", "--mystring");
    int*   myinteger = argv_integer(&c, "myinteger", "an integer value for example", 0, "-i", "--myinteger");
    float* myfloat   = argv_float(&c, "myfloat", "a float32 value for example", 0.0f, "-f", "--myfloat");
    double* mydub   = argv_double(&c, "mydub", "a dub-precision value for example", 0.0f, "-d", "--mydub");

    int* mybool = argv_boolean(&c, "mybool", "its either on or off and always set", 0, "-b", "--mybool");

    if (!argv_parse(&c, argc, argv)) {
        usage();
        return -1;
    }

    fprintf(stdout, "mybool: %s\n", *mybool ? "true" : "false");

    if (*mystring) {
        fprintf(stdout, "mystring: %s\n", *mystring);
    }

    if (*myinteger) {
        fprintf(stdout, "myinteger: %d\n", *myinteger);
    }

    if (*myfloat) {
        fprintf(stdout, "myfloat: %f\n", *myfloat);
    }

    if (*mydub) {
        fprintf(stdout, "mydub: %f\n", *mydub);
    }
    return 0;
}

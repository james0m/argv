#include <stdio.h>
#include "argv.h"

void
usage(const char* message) {
    if (message)
        fprintf(stderr, "%s\n", message);
    fprintf(stderr, "usage: test_argv [OPTIONS]\n");
    fprintf(stderr, "options: \n");
    fprintf(stderr, "-a | --mystring  : Set a string value\n");
    fprintf(stderr, "-i | --myinteger : Set a 32 bit integer\n");
    fprintf(stderr, "-f | --myfloat   : Set a 32 bit float\n");
    fprintf(stderr, "-d | --mydub     : Set a double-precision float\n");
    fprintf(stderr, "-b | --mybool    : Set a bool; unset by default\n");
    fprintf(stderr, "     --<i|u><n>  : Set an n-bit integer. (s)igned or (u)nsigned (8,16,32,64)\n");
    fprintf(stderr, "-h | --help      : Show help info and exit\n ");
}


void
print_argv(int argc, char **argv) {
    printf("[");
    for (int i=0; i<argc; ++i) {
        printf("%s", argv[i]);
        if (i < (argc-1)) {
            printf(", ");
        }
    }
    printf("]\n");
}


int main(int argc, char **argv) {

    argv_context_t c;
    argv_init(&c);

    const char** mystring = argv_string(&c,  "mystring",  "a string value for example",          NULL, "-a", "--mystring");
    int*   myinteger      = argv_integer(&c, "myinteger", "an integer value for example",        0,    "-i", "--myinteger");
    float* myfloat        = argv_float(&c,   "myfloat",   "a float32 value for example",         0.0f, "-f", "--myfloat");
    double* mydub         = argv_double(&c,  "mydub",     "a dub-precision value for example",   0.0f, "-d", "--mydub");
    int* mybool           = argv_boolean(&c, "mybool",    "its either on or off and always set", 0,    "-b", "--mybool");

    int64_t* myi64        = argv_i64(&c,     "myi64",     "a 64-bit signed int",                 0,   NULL, "--i64");
    int32_t* myi32        = argv_i32(&c,     "myi32",     "a 32-bit signed int",                 0,   NULL, "--i32");
    int16_t* myi16        = argv_i16(&c,     "myi16",     "a 16-bit signed int",                 0,   NULL, "--i16");
    int8_t* myi8          = argv_i8(&c,      "myi8",     "an 8-bit signed int",                  0,   NULL, "--i8");

    uint64_t* myu64       = argv_u64(&c,     "myu32",     "a 32-bit unsigned int",               0,   NULL, "--u64");
    uint32_t* myu32       = argv_u32(&c,     "myu32",     "a 32-bit unsigned int",               0,   NULL, "--u32");
    uint16_t* myu16       = argv_u16(&c,     "myu16",     "a 16-bit unsigned int",               0,   NULL, "--u16");
    uint8_t* myu8         = argv_u8(&c,      "myu8",     "an 8-bit unsigned int",                0,   NULL, "--u8");

    int* show_help        = argv_boolean(&c, "show_help", "show usage info",                     0,    "-h", "--help");

    if (!argv_parse(&c, argc, argv)) {
        usage(argv_get_error(&c));
        return -1;
    }

    if (*show_help) {
        usage(NULL);
        return 0;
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

    if (*myi64) {
        fprintf(stdout, "myi64: %ld\n", *myi64);
    }

    if (*myi32) {
        fprintf(stdout, "myi32: %d\n", *myi32);
    }

    if (*myi16) {
        fprintf(stdout, "myi16: %d\n", *myi16);
    }

    if (*myi8) {
        fprintf(stdout, "myi8: %d\n", *myi8);
    }

    if (*myu64) {
        fprintf(stdout, "myu64: %lu", *myu64);
    }
    if (*myu32) {
        fprintf(stdout, "myu32: %d\n", *myu32);
    }

    if (*myu16) {
        fprintf(stdout, "myu16: %d\n", *myu16);
    }

    if (*myu8) {
        fprintf(stdout, "myu8: %d\n", *myu8);
    }

    int pos_N = 0;
    char** pos_argv = NULL;
    argv_remaining(&c, &pos_N, &pos_argv);


    printf("remaining arguments: ");
    print_argv(pos_N, pos_argv);

    printf("all arguments:" );
    print_argv(argc, argv);
    return 0;
}

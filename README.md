# ARGV!!!!

A simple command line argument parser for C and C++.


# Usage
Basic workflow is:

1. Compile argv.h and argv.c along with your program.
2. Intialize an ```argv_context_t``` instance using ```argv_init()```
3. Declare arguments using ```argv_string()```, ```argv_integer()```, etc.
4. Call ```argv_parse()``` and make sure it returns true
5. Check for any errors
6. Extract the obtained values from the pointers you created during argument declaration


Argv does not allocate memory, so you don't need to free anything. All the values are read from the shell argument list (ie. (int argc, char** argv)).
Once ```argv_parse()``` is run successfully, the pointers you declared will refer to user's input values, or the defaults specified during declaration.

One important note: Strings, that is const char*, referenced from argv_string arguments will be raw string pointers directly from the shell,
so these should be treated strictly as read-only in most cases. Copy them if you intend on mutating them.


# Error handling
If errors occur, the first one will stop any further processing. A short explanatory message and an error code will be stored on the argv context,
which you can access using ```argv_get_error()``` and ```argv_get_error_code()```, respectively.


# Example
```
#include <stdio.h>
#include <stdlib.h>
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

int main(int argc, char **argv) {

    argv_context_t c;
    argv_init(&c);

    char** mystring  = argv_string(&c,  "mystring",  "a string value for example",          NULL, "-a", "--mystring");
    int*   myinteger = argv_integer(&c, "myinteger", "an integer value for example",        0,    "-i", "--myinteger");
    float* myfloat   = argv_float(&c,   "myfloat",   "a float32 value for example",         0.0f, "-f", "--myfloat");
    double* mydub    = argv_double(&c,  "mydub",     "a dub-precision value for example",   0.0f, "-d", "--mydub");
    int* mybool      = argv_boolean(&c, "mybool",    "its either on or off and always set", 0,    "-b", "--mybool");

    if (!argv_parse(&c, argc, argv)) {
        usage(c.error_message);
        return -1;
    }

    if (*show_help) {
        usage(NULL);
        exit(0);
    }

    fprintf(stdout, "mybool: %s\n", *mybool ? "true" : "false");

    if (*mystring) {
        fprintf(stdout, "mystring: %s\n", *mystring);
    }
    //... and so on
    return 0;
}

```

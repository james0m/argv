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

# Argument data types
Argv supports most of the standard C primitive types, plus the bit-width specific datatypes found in stdint.h.
Parsed values will be validated according to the specified data type, so a ```uint32_t``` requires a numeric value within the range of ```[0:UINT_MAX]```,
```int32_t``` must be in ```[-INT_MIN:INT_MAX]```, and so on.


Strings are the least constrained, and merely require a non-null value.

Any validations that fail will be considered an error, and further parsing will be stopped.

# Error handling
If errors occur, the first one will stop any further processing. A short explanatory message and an error code will be stored on the argv context,
which you can access using ```argv_get_error()``` and ```argv_get_error_code()```, respectively. You can also just grab them out of the context
directly, but this is not guaranteed to remain the case.


# Example
```
#include <stdio.h>
#include <stdlib.h>
#include "argv.h"

void
usage(const char* message);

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
        usage(argv_get_error(&args));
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

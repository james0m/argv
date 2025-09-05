# ARGV!

Command line argument parser + validator for C and C++. Provides a nice syntax for argument declaration and retrieval,
similar to Go's flag and python's argparse module.

- Simple workflow: declare arguments, call argv_parse(), check for error, retrieve the values.
- Supports most of the standard C primitive types, plus the fixed-width specific integer datatypes found in stdint.h.
- Does not allocate memory, so you don't need to free anything. All the values are read from the shell argument list (ie. (int argc, char** argv)).
- Unexpected values or positional arguments are partitioned to the end of the argv array. These can be accessed like so:
```
int rargc;
char** rargv;
argv_remaining(&rargc, &rargv);
```

## Example
```
void
usage(const char* message);

int main(int argc, char **argv) {

    const char** mystring = argv_string ("mystring",  "a string value for example",   NULL, "-a", "--mystring");
    int*   myinteger      = argv_integer("myinteger", "an integer value for example", 0,    "-i", "--myinteger");
    float* myfloat        = argv_float  ("myfloat",   "a float32 value for example",  0.0f, "-f", "--myfloat");
    int* show_help        = argv_boolean("show_help", "show usage info",              0,    "-h", "--help");

    if (!argv_parse(argc, argv)) {
        usage(argv_get_error());
        return -1;
    }

    if (*show_help) {
        usage(NULL);
        exit(0);
    }

    if (*mystring) {
        fprintf(stdout, "mystring: %s\n", *mystring);
    }


    return 0;
}

```
See also example.c in the repo.


## Caveat
This is a fun experiment that ended up being useful for my own projects. I work on it when something comes up that I need or when I feel like it.

## Known issues
- Does not interpret '--' specially. So, it may cause problems for programs that use this to delimit different sets of options
- Due to using the stdint.h/cstdint headers for fixed-width integers, argv requires C99 or C++11 at a minimum.

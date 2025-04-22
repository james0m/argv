#pragma once

#include <stddef.h>
#include <stdint.h>


#define ARGV_MAX_ARGUMENTS 256


typedef enum argv_argtype {
    ARGV_BOOL,
    ARGV_FLOAT,
    ARGV_DOUBLE,
    ARGV_INTEGER,
    ARGV_STRING,
    ARGV_TYPE_COUNT
} argv_argtype_t;


union argv_value_t {
    int    as_boolean;
    float  as_float;
    double as_double;
    int    as_integer;
    char*  as_string;
};


typedef struct argv_arg_t argv_arg_t;
struct argv_arg_t {
    argv_argtype_t kind;
    const char*    name;
    const char*    description;
    const char*    short_flag;
    const char*    long_flag;

    union argv_value_t default_value;
    union argv_value_t value;
};


typedef struct argv_arg_parms_t argv_arg_parms_t;
struct argv_arg_parms_t {
    argv_argtype_t kind;
    const char* name;
    const char* description;
    //const char* default_value;
    union argv_value_t default_value;
};



typedef struct argv_context_t argv_context_t;
struct argv_context_t {
    const char* program_name;
    int arg_count;
    argv_arg_t arguments[ARGV_MAX_ARGUMENTS];
    int last_error;
    char error_message[1024];
};


int
argv_init(argv_context_t* c);


char**
argv_string(argv_context_t* c, const char* name, const char* description, const char* default_value, const char* short_flag, const char* long_flag);


int*
argv_integer(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


float*
argv_float(argv_context_t* c, const char* name, const char* description, float default_value, const char* short_flag, const char* long_flag);


double*
argv_double(argv_context_t* c, const char* name, const char* description, double default_value, const char* short_flag, const char* long_flag);


int*
argv_boolean(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


int
argv_parse(argv_context_t* c, int argc, char **argv);

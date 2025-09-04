#ifndef ARGV_H_INCLUDED_
#define ARGV_H_INCLUDED_

#ifdef __cplusplus
#define ARGV_LANG_CXX 1
#define ARGV_C_API extern "C" {
#define ARGV_C_API_END }

#else
#define ARGV_LANG_C 1
#define ARGV_C_API
#define ARGV_C_API_END
#endif

#if ARGV_LANG_CXX
#include <cstddef>
#include <cstdint>

#else
#include <stddef.h>
#include <stdint.h>

#endif


#define ARGV_MAX_ARGUMENTS 256

ARGV_C_API

typedef enum argv_argtype {
    ARGV_BOOL,
    ARGV_FLOAT,
    ARGV_DOUBLE,
    ARGV_INTEGER,
    ARGV_I64,
    ARGV_I32,
    ARGV_I16,
    ARGV_I8,
    ARGV_U64,
    ARGV_U32,
    ARGV_U16,
    ARGV_U8,
    ARGV_STRING,

    ARGV_TYPE_COUNT
} argv_argtype_t;


union argv_value_t {
    int      as_boolean;
    float    as_float;
    double   as_double;
    int64_t  as_i64;
    int32_t  as_i32;
    int16_t  as_i16;
    int8_t   as_i8;
    uint64_t as_u64;
    uint32_t as_u32;
    uint16_t as_u16;
    uint8_t  as_u8;
    char*    as_string;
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
    char** args;
    int    argc;
    int arg_count;
    argv_arg_t arguments[ARGV_MAX_ARGUMENTS];
    int positional_start;
    int positional_count;
    int last_error;
    char error_message[1024];
};


int
argv_init(argv_context_t* c);


const char**
argv_string(argv_context_t* c, const char* name, const char* description, const char* default_value, const char* short_flag, const char* long_flag);


int*
argv_integer(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


int64_t*
argv_i64(argv_context_t* c, const char* name, const char* description, int64_t default_value, const char* short_flag, const char* long_flag);


int32_t*
argv_i32(argv_context_t* c, const char* name, const char* description, int32_t default_value, const char* short_flag, const char* long_flag);


int16_t*
argv_i16(argv_context_t* c, const char* name, const char* description, int16_t default_value, const char* short_flag, const char* long_flag);


int8_t*
argv_i8(argv_context_t* c, const char* name, const char* description, int8_t default_value, const char* short_flag, const char* long_flag);


uint64_t*
argv_u64(argv_context_t* c, const char* name, const char* description, uint64_t default_value, const char* short_flag, const char* long_flag);


uint32_t*
argv_u32(argv_context_t* c, const char* name, const char* description, uint32_t default_value, const char* short_flag, const char* long_flag);


uint16_t*
argv_u16(argv_context_t* c, const char* name, const char* description, uint16_t default_value, const char* short_flag, const char* long_flag);


uint8_t*
argv_u8(argv_context_t* c, const char* name, const char* description, uint8_t default_value, const char* short_flag, const char* long_flag);


float*
argv_float(argv_context_t* c, const char* name, const char* description, float default_value, const char* short_flag, const char* long_flag);


double*
argv_double(argv_context_t* c, const char* name, const char* description, double default_value, const char* short_flag, const char* long_flag);


int*
argv_boolean(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


int
argv_parse(argv_context_t* c, int argc, char **argv);


int
argv_has_error(const argv_context_t* args);

const char*
argv_get_error(const argv_context_t* args);

int
argv_get_error_code(const argv_context_t* args);


int
argv_has_positional_arguments(argv_context_t* c);


char**
argv_get_positional_arguments(argv_context_t* c);


ARGV_C_API_END

#endif // #ifndef ARGV_H_INCLUDED_

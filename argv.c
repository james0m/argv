#include "argv.h"

#if ARGV_LANG_CXX

#include <cassert>
#include <cerrno>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <climits>

#else //ARGV_LANG_C

#include <assert.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#endif



#define argv_unused(v) (void)((v))
#define argv_clamp(v, lo, hi) (((v) < (lo)) ? (lo) : ((v) > (hi)) ? (hi) : (v))
#define argv_inrange(v, lo, hi) (((lo) <= (v)) && ((v) <= (hi)))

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
    union argv_value_t default_value;
};


typedef struct argv_context_t argv_context_t;
struct argv_context_t {
    const char* program_name;
    char** args;
    int    argc;
    int arg_count;
    argv_arg_t arguments[ARGV_MAX_ARGUMENTS];
    int remaining_start;
    int remaining_count;
    int last_error;
    char error_message[1024];
};


static int initialized = 0;
static argv_context_t ctx;


static
int
argv_init(argv_context_t* c) {
    memset(c, 0, sizeof(argv_context_t));
    initialized = 1;
    return 0;
}


static
argv_arg_t*
argv_add_argument(argv_context_t* c) {
    if (!initialized) {
        argv_init(c);
    }
    assert((c->arg_count < ARGV_MAX_ARGUMENTS) && "[argv_add_argument] Maximum number of arguments reached");
    if (c->arg_count >= (ARGV_MAX_ARGUMENTS)) {
        fprintf(stderr, "[argv_add_argument] Maximum number of arguments reached\n");
        abort();
    }
    return &c->arguments[c->arg_count++];
}


static
argv_arg_t*
argv_add_argument_ex(argv_context_t* c, argv_argtype_t kind, const char* name, const char* description, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    assert(arg);

    arg->kind = kind;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;

    return arg;
}


const char**
argv_string(const char* name, const char* description, const char* default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_STRING, name, description, short_flag, long_flag);
    arg->default_value.as_string = (char*)default_value;
    arg->value.as_string = arg->default_value.as_string;
    return (const char**) &arg->value.as_string;
}


int*
argv_integer(const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag) {
    return argv_i32(name, description, default_value, short_flag, long_flag);
}


int64_t*
argv_i64(const char* name, const char* description, int64_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_I64, name, description, short_flag, long_flag);
    arg->default_value.as_i64 = default_value;
    arg->value.as_i64 = default_value;
    return &(arg->value.as_i64);
}


int32_t*
argv_i32(const char* name, const char* description, int32_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_I32, name, description, short_flag, long_flag);
    arg->default_value.as_i32 = default_value;
    arg->value.as_i32 = default_value;
    return &(arg->value.as_i32);
}


int16_t*
argv_i16(const char* name, const char* description, int16_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_I16, name, description, short_flag, long_flag);
    arg->default_value.as_i16 = default_value;
    arg->value.as_i16 = default_value;
    return &(arg->value.as_i16);
}


int8_t*
argv_i8(const char* name, const char* description, int8_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_I8, name, description, short_flag, long_flag);
    arg->default_value.as_i8 = default_value;
    arg->value.as_i8 = default_value;
    return &(arg->value.as_i8);
}


uint64_t*
argv_u64(const char* name, const char* description, uint64_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_U64, name, description, short_flag, long_flag);
    arg->default_value.as_u64 = default_value;
    arg->value.as_u64 = default_value;
    return &(arg->value.as_u64);
}


uint32_t*
argv_u32(const char* name, const char* description, uint32_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_U32, name, description, short_flag, long_flag);
    arg->default_value.as_u32 = default_value;
    arg->value.as_u32 = default_value;
    return &(arg->value.as_u32);
}


uint16_t*
argv_u16(const char* name, const char* description, uint16_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_U16, name, description, short_flag, long_flag);
    arg->default_value.as_u16 = default_value;
    arg->value.as_u16 = default_value;
    return &(arg->value.as_u16);
}


uint8_t*
argv_u8(const char* name, const char* description, uint8_t default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_U8, name, description, short_flag, long_flag);
    arg->default_value.as_u8 = default_value;
    arg->value.as_u8 = default_value;
    return &(arg->value.as_u8);
}


float*
argv_float(const char* name, const char* description, float default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_FLOAT, name, description, short_flag, long_flag);
    arg->default_value.as_float = default_value;
    arg->value.as_float = default_value;
    return &(arg->value.as_float);
}


double*
argv_double(const char* name, const char* description, double default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_DOUBLE, name, description, short_flag, long_flag);
    arg->default_value.as_double = default_value;
    arg->value.as_double = default_value;
    return &(arg->value.as_double);
}


int*
argv_boolean(const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument_ex(&ctx, ARGV_BOOL, name, description, short_flag, long_flag);
    arg->default_value.as_boolean = argv_clamp(default_value, 0, 1);
    arg->value.as_boolean = default_value;

    return &(arg->value.as_boolean);
}


static
int
argv_handle_string(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_string] value is NULL\n");
        c->last_error = EINVAL;
        return 0;
    }

    arg->value.as_string = (char*)value;
    return 1;
}


static
int
argv_handle_integer(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_integer] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    int v = strtoll(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_integer] error parsing integer value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (*endptr != '\0') {
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_integer] Invalid integer value: '%s'\n", value);
        c->last_error = EINVAL;
    }

    arg->value.as_i32 = v;
    return 1;
}




static
int
argv_handle_i64(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_i64] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    int64_t v = strtoll(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i64] error parsing i64 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i64] error parsing i64 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
    }

    arg->value.as_i64 = v;
    return 1;
}


static
int
argv_handle_i32(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_i32] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    long long v = strtoll(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i32] error parsing i32 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i32] error parsing i32 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }

    if (!(argv_inrange(v, INT_MIN, INT_MAX))) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i32] error parsing i32 value '%s': Out of range\n", value);
        return 0;
    }
    arg->value.as_i32 = v;
    return 1;
}


static
int
argv_handle_i16(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_i16] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    long long v = strtoll(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i16] error parsing i16 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i16] error parsing i16 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }


    if (!(argv_inrange(v, SHRT_MIN, SHRT_MAX))) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i16] error parsing i16 value '%s': Out of range\n", value);
        return 0;
    }

    arg->value.as_i16 = (int16_t)v;
    return 1;
}


static
int
argv_handle_i8(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_i8] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    long long v = strtoll(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i8] error parsing i8 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i8] error parsing i8 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }

    if (!(argv_inrange(v, CHAR_MIN, CHAR_MAX))) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_i8] error parsing i8 value '%s': Out of range\n", value);
        return 0;
    }
    arg->value.as_i16 = (int8_t)v;
    return 1;
}


static
int
argv_handle_u64(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_u64] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    unsigned long long v = strtoull(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u64] error parsing u64 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u64] error parsing u64 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }

    arg->value.as_u64 = (uint64_t)v;
    return 1;
}


static
int
argv_handle_u32(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_u32] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    unsigned long long v = strtoull(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u32] error parsing u32 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u32] error parsing u32 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }

    if (v > UINT_MAX) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u32] error parsing u32 value '%s': Out of range\n", value);
        return 0;
    }

    arg->value.as_u32 = (uint32_t)v;
    return 1;
}


static
int
argv_handle_u16(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_u16] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    unsigned long long v = strtoull(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u16] error parsing u16 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u16] error parsing u16 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }

    if (v > USHRT_MAX) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u16] error parsing u16 value '%s': Out of range\n", value);
        return 0;
    }

    arg->value.as_u16 = (uint32_t)v;
    return 1;
}


static
int
argv_handle_u8(argv_context_t* c, argv_arg_t* arg, const char* value) {
    if (!value) {
        fprintf(stderr, "[argv_handle_u8] value is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    unsigned long v = strtoul(value, &endptr, 10);
    if (errno) {
        c->last_error = errno;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u8] error parsing u8 value '%s': %s(%d)\n", value, strerror(errno), errno);
        return 0;
    }

    if (endptr && *endptr != 0) {
        c->last_error = EINVAL;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u8] error parsing u8 value '%s': %s(%d)\n", value, strerror(EINVAL), EINVAL);
        return 0;
    }


    if (v > UCHAR_MAX) {
        c->last_error = ERANGE;
        snprintf(c->error_message, sizeof(c->error_message), "[argv_handle_u8] error parsing u8 value '%s': Out of range\n", value);
        return 0;
    }

    arg->value.as_u8 = (uint8_t)v;
    return 1;
}




static
int
argv_handle_float(argv_context_t* c, argv_arg_t* arg, const char* value) {
    assert(c);
    assert(arg);
    assert(value);

    if (!value) {
        fprintf(stderr, "[argv_handle_float] value is NULL\n");
        return 0;
    }

    if (!arg) {
        fprintf(stderr, "[argv_handle_float] arg is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    float v = strtof(value, &endptr);
    if (errno) {
        fprintf(stderr, "[argv_handle_float] error parsing float value '%s': %s(%d)\n", value, strerror(errno), errno);
        c->last_error = errno;
        return 0;
    }

    if (*endptr != '\0') {
        // it would be weird if errno wasn't set, but the endptr wasn't at the end of the value string...
        fprintf(stderr, "[argv_handle_integer] error parsing float value '%s' - ERRNO not set but endptr is not at end of string\n", value);
        c->last_error = EINVAL;
    }

    arg->value.as_float = v;
    return 1;
}


static
int
argv_handle_double(argv_context_t* c, argv_arg_t* arg, const char* value) {
    assert(c);
    assert(arg);
    assert(value);

    if (!value) {
        fprintf(stderr, "[argv_handle_double] value is NULL\n");
        return 0;
    }

    if (!arg) {
        fprintf(stderr, "[argv_handle_double] arg is NULL\n");
        return 0;
    }

    errno = 0;
    char* endptr = NULL;
    double v = strtod(value, &endptr);
    if (errno) {
        fprintf(stderr, "[argv_handle_double] error parsing double value '%s': %s(%d)\n", value, strerror(errno), errno);
        c->last_error = errno;
        return 0;
    }

    if (*endptr != '\0') {
        // it would be weird if errno wasn't set, but the endptr wasn't at the end of the value string...
        fprintf(stderr, "[argv_handle_integer] error parsing double value '%s' - ERRNO not set but endptr is not at end of string\n", value);
        c->last_error = EINVAL;
    }

    arg->value.as_double = v;
    return 1;
}


int
argv_handle_boolean(argv_context_t* c, argv_arg_t* arg) {
    assert(c);
    assert(arg);


    if (!arg) {
        fprintf(stderr, "[argv_handle_boolean] arg is NULL\n");
        return 0;
    }

    arg->value.as_boolean = !arg->default_value.as_boolean;
    return 1;
}


static
int
argv_arg_match_short_flag(const argv_arg_t* arg, const char* value) {
    return (value && arg->short_flag) ? strcmp(arg->short_flag, value) == 0 : 0;
}


static
int
argv_arg_match_long_flag(const argv_arg_t* arg, const char* value) {
    return (value && arg->long_flag) ? strcmp(arg->long_flag, value) == 0 : 0;
}


static
int
argv_arg_match_flags(const argv_arg_t* arg, const char* value){
    return argv_arg_match_short_flag(arg, value) || argv_arg_match_long_flag(arg, value);
}


int
argv_has_error(void) {
    return ctx.last_error != EXIT_SUCCESS;
}


const char*
argv_get_error(void) {
    return ctx.error_message;
}


int
argv_get_error_code(void) {
    return ctx.last_error;
}


static
void
argv_shift_to_end(int argc, char** argv, int index) {
    // take a temporary ref to the argument at index
    // copy all the following arguments forward one slot
    // insert the ref back in at the end;
    char* tmp = argv[index];
    void* res = memmove((void*)(argv + index), (void*)(argv + (index+1)), (argc - index) * sizeof(char*));
    assert(res == (void*)(argv + index));
    argv[argc-1] = tmp;
}


int
argv_remaining(int* rargc, char*** rargv) {
    *rargc = 0;
    *rargv = NULL;
    if (ctx.remaining_count) {
        *rargc = ctx.remaining_count;
        *rargv = ctx.args + ctx.remaining_start;
    }
    return ctx.remaining_count;
}


#if 0
void
print_argv_list(int N, char** argv) {
    printf("[");
    for (int i=0; i<N; ++i) {
        printf("%s", argv[i]);
        if (i < (N-1)) {
            printf(", ");
        }
    }
    printf("]\n");
}
#endif

int
argv_parse(int argc, char** argv) {
    argv_context_t* c = &ctx;
    if (!argc) {
        fprintf(stderr, "[argv_parse] ERROR: argc is zero\n");
        return EINVAL;
    }
    c->args = argv;
    c->argc = argc;
    c->program_name = argv[0];
    if (!c->arg_count) {
        fprintf(stderr, "[argv_parse] no arguments are registered\n");
        return 0;
    }

    argv_arg_t* user_argument;
    char* input_argument;

    int n = argc;
    for (int index=1; index<n; ++index) {
        user_argument = NULL;
        input_argument = NULL;

        // find an argument that matches
        for (int arg=0; arg < c->arg_count; arg++) {
            if (argv_arg_match_flags(&c->arguments[arg], argv[index])) {
                user_argument = &c->arguments[arg];
                break;
            }
        }

        // If we did not find an option, treat this as a positional argument and shift it to the end of args
        if (!user_argument) {
            argv_shift_to_end(argc, argv, index);
            if (c->remaining_count == 0) {
                c->remaining_start = argc-1;
            } else {
                c->remaining_start -= 1;
            }
            c->remaining_count++;

            // index + 1 is now at this index, so our i<N range is one-fewer, but this index needs to be parsed again
            index--;
            n--;
            continue;
        }

        input_argument = NULL;
        if (user_argument->kind != ARGV_BOOL) {
            // this is an option that requires an argument, so check if we can look ahead and grab it
            if (index >= (argc - 1)) {
                fprintf(stderr, "[argv_parse] flag requires an argument, but at the end of the argument list\n");
                return 0;
            }

            input_argument = argv[++index];
        }

        int rc = 1;
        switch(user_argument->kind) {
            case ARGV_BOOL: {
                rc = argv_handle_boolean(c, user_argument);
                break;
            }

            case ARGV_INTEGER: {
                rc = argv_handle_integer(c, user_argument, input_argument);
                break;
            }

            case ARGV_I64: {
                argv_handle_i64(c, user_argument, input_argument);
                break;
            }
            case ARGV_I32: {
                rc = argv_handle_i32(c, user_argument, input_argument);
                break;
            }
            case ARGV_I16: {
                rc = argv_handle_i16(c, user_argument, input_argument);
                break;
            }
            case ARGV_I8: {
                rc = argv_handle_i8(c, user_argument, input_argument);
                break;
            }

            case ARGV_U64: {
                rc = argv_handle_u64(c, user_argument, input_argument);
                break;
            }
            case ARGV_U32: {
                rc = argv_handle_u32(c, user_argument, input_argument);
                break;
            }
            case ARGV_U16: {
                rc = argv_handle_u16(c, user_argument, input_argument);
                break;
            }
            case ARGV_U8: {
                rc = argv_handle_u8(c, user_argument, input_argument);
                break;
            }


            case ARGV_STRING: {
                rc = argv_handle_string(c, user_argument, input_argument);
                break;
            }
            case ARGV_FLOAT: {
                rc = argv_handle_float(c, user_argument, input_argument);
                break;
            }
            case ARGV_DOUBLE: {
                rc = argv_handle_double(c, user_argument, input_argument);
                break;
            }

            case ARGV_TYPE_COUNT:
            default: {
                break;
            }
        }

        if (!rc)  {
            return 0;
        }

    }

    return 1;
}


ARGV_C_API_END

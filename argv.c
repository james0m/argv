#include <assert.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "argv.h"


#define argv_unused(v) (void)((v))
#define argv_clamp(v, lo, hi) (((v) < (lo)) ? (lo) : ((v) > (hi)) ? (hi) : (v))


int
argv_init(argv_context_t* c) {
    memset(c, 0, sizeof(argv_context_t));
    return 0;
}

static
argv_arg_t*
argv_add_argument(argv_context_t* c) {
    assert((c->arg_count < ARGV_MAX_ARGUMENTS) && "[argv_add_argument] Maximum number of arguments reached");
    if (c->arg_count >= (ARGV_MAX_ARGUMENTS)) {
        fprintf(stderr, "[argv_add_argument] Maximum number of arguments reached\n");
        abort();
    }
    return &c->arguments[c->arg_count++];
}


char**
argv_string(argv_context_t* c, const char* name, const char* description, const char* default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    arg->kind = ARGV_STRING;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;
    arg->default_value.as_string = (char*)default_value;
    arg->value.as_string = arg->default_value.as_string;

    return &arg->value.as_string;
}


int*
argv_integer(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    arg->kind = ARGV_INTEGER;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;
    arg->default_value.as_integer = default_value;

    arg->value.as_integer = default_value;
    return &(arg->value.as_integer);
}


float*
argv_float(argv_context_t* c, const char* name, const char* description, float default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    arg->kind = ARGV_FLOAT;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;
    arg->default_value.as_float = default_value;

    arg->value.as_float = default_value;
    return &(arg->value.as_float);
}


double*
argv_double(argv_context_t* c, const char* name, const char* description, double default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    arg->kind = ARGV_DOUBLE;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;
    arg->default_value.as_double = default_value;

    arg->value.as_double = default_value;
    return &(arg->value.as_double);
}


int*
argv_boolean(argv_context_t* c, const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag) {
    argv_arg_t* arg = argv_add_argument(c);
    arg->kind = ARGV_BOOL;
    arg->name = name;
    arg->description = description;
    arg->short_flag = short_flag;
    arg->long_flag = long_flag;

    arg->default_value.as_boolean = argv_clamp(default_value, 0, 1);
    arg->value.as_double = default_value;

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

    arg->value.as_integer = v;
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


int*
argv_handle_boolean(argv_context_t* c, argv_arg_t* arg) {
    assert(c);
    assert(arg);


    if (!arg) {
        fprintf(stderr, "[argv_handle_boolean] arg is NULL\n");
        return 0;
    }

    arg->value.as_boolean = !arg->default_value.as_boolean;
    return &arg->value.as_boolean;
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
argv_parse(argv_context_t* c, int argc, char** argv) {

    if (!argc) {
        fprintf(stderr, "[argv_parse] ERROR: argc is zero\n");
        return EINVAL;
    }

    c->program_name = argv[0];
    if (!c->arg_count) {
        fprintf(stderr, "[argv_parse] no arguments are registered\n");
        return 0;
    }

    for (int index=1; index<argc; ++index) {
        const char* input = argv[index];

        for (int arg=0; arg < c->arg_count; arg++) {
            argv_arg_t* user_argument = &c->arguments[arg];

            if (argv_arg_match_flags(user_argument, input)) {
                switch(user_argument->kind) {
                    case ARGV_BOOL: {
                        argv_handle_boolean(c, user_argument);
                        break;
                    }
                    case ARGV_INTEGER: {
                        assert(index < (argc - 1) && "[argv_parse] flag requires an argument, but at the end of the argument list");
                        char* input_argument = argv[++index];

                        argv_handle_integer(c, user_argument, input_argument);
                        break;
                    }
                    case ARGV_STRING: {
                        assert(index < (argc - 1) && "[argv_parse] flag requires an argument, but at the end of the argument list");
                        char* input_argument = argv[++index];
                        argv_handle_string(c, user_argument, input_argument);
                        break;
                    }
                    case ARGV_FLOAT: {
                        assert(index < (argc - 1) && "[argv_parse] flag requires an argument, but at the end of the argument list");
                        char* input_argument = argv[++index];
                        argv_handle_float(c, user_argument, input_argument);
                        break;
                    }
                    case ARGV_DOUBLE: {
                        assert(index < (argc - 1) && "[argv_parse] flag requires an argument, but at the end of the argument list");
                        char* input_argument = argv[++index];
                        argv_handle_double(c, user_argument, input_argument);
                        break;
                    }
                    case ARGV_TYPE_COUNT:
                    default: {
                        break;
                    }
                }
            }
        }
    }

    return 1;
}

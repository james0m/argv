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

#define ARGV_FIXED_WIDTH_INTEGERS
#if ARGV_LANG_CXX
#include <cstddef>
#include <cstdint>

#else
#include <stddef.h>
#include <stdint.h>

#endif


#define ARGV_MAX_ARGUMENTS 256

ARGV_C_API



const char**
argv_string(const char* name, const char* description, const char* default_value, const char* short_flag, const char* long_flag);


int*
argv_integer(const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


float*
argv_float(const char* name, const char* description, float default_value, const char* short_flag, const char* long_flag);


double*
argv_double(const char* name, const char* description, double default_value, const char* short_flag, const char* long_flag);


int*
argv_boolean(const char* name, const char* description, int default_value, const char* short_flag, const char* long_flag);


int64_t*
argv_i64(const char* name, const char* description, int64_t default_value, const char* short_flag, const char* long_flag);


int32_t*
argv_i32(const char* name, const char* description, int32_t default_value, const char* short_flag, const char* long_flag);


int16_t*
argv_i16(const char* name, const char* description, int16_t default_value, const char* short_flag, const char* long_flag);


int8_t*
argv_i8(const char* name, const char* description, int8_t default_value, const char* short_flag, const char* long_flag);


uint64_t*
argv_u64(const char* name, const char* description, uint64_t default_value, const char* short_flag, const char* long_flag);


uint32_t*
argv_u32(const char* name, const char* description, uint32_t default_value, const char* short_flag, const char* long_flag);


uint16_t*
argv_u16(const char* name, const char* description, uint16_t default_value, const char* short_flag, const char* long_flag);


uint8_t*
argv_u8(const char* name, const char* description, uint8_t default_value, const char* short_flag, const char* long_flag);


int
argv_parse(int argc, char **argv);


int
argv_has_error(void);


const char*
argv_get_error(void);


int
argv_get_error_code(void);


int
argv_remaining(int* argc, char*** argv);


ARGV_C_API_END

#endif // #ifndef ARGV_H_INCLUDED_

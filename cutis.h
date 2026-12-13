#ifndef _CUTIS_H
#define _CUTIS_H

#ifndef CUTIS_DEF_SI
#define CUTIS_DEF_SI static inline
#endif // CUTIS_DEF_SI

#ifndef CUTIS_FREE
#include <stdlib.h>
#define CUTIS_FREE free
#endif // CUTIS_FREE

#ifndef CUTIS_MALLOC
#include <stdlib.h>
#define CUTIS_MALLOC malloc
#endif // CUTIS_MALLOC

#ifndef CUTIS_CALLOC
#include <stdlib.h>
#define CUTIS_CALLOC calloc
#endif // CUTIS_CALLOC

#ifndef CUTIS_ASSERT
#include <assert.h>
#define CUTIS_ASSERT assert
#endif // CUTIS_ASSERT

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Types */
typedef float cutis_f32;
typedef double cutis_f64;
typedef int8_t cutis_i8;
typedef int16_t cutis_i16;
typedef int32_t cutis_i32;
typedef int64_t cutis_i64;
typedef uint8_t cutis_u8;
typedef uint16_t cutis_u16;
typedef uint32_t cutis_u32;
typedef uint64_t cutis_u64;
typedef size_t cutis_size;
typedef char cutis_char;
typedef const char cutis_cchar;

/* Helpers */
#define cutis_max(a, b) (((a) > (b)) ? (a) : (b))
#define cutis_min(a, b) (((a) < (b)) ? (a) : (b))
#define cutis_clamp(a, low, up) (cutis_max(cutis_min((a), (up)), (low)))

// TODO add veridadic args so can sprintf the message
#define cutis_assert(cond, message) CUTIS_ASSERT((cond) && (message))

/* Dealing with Errors */
typedef enum {
    CUTIS_OK = 0,
    CUTIS_ERR_INVALID_ARG,
    CUTIS_ERR_ALLOC_ERROR,
} cutis_result_t;
// TODO make a result struct of following style
// typedef struct {
// cutis_result_t code;
// generic res;
// }

#define cutis_return_on_err(status)      \
    do {                                 \
        res = (status);                  \
        if (res != CUTIS_OK) goto defer; \
    } while (0)

/* Dynamic Arrays (da) */

/* String Views (strv) */
typedef struct {
    cutis_cchar *data;
    cutis_size count;
} cutis_strv_t;

CUTIS_DEF_SI cutis_strv_t cutis_strv_cstr(cutis_cchar *cstr)
{
    return (cutis_strv_t){
        .data = cstr,
        .count = strlen(cstr),
    };
}

#define cutis_strv_fmt "%.*s"
#define cutis_strv_arg(s) (int)(s).count, (s).data

CUTIS_DEF_SI void cutis_strv_chop_left(cutis_strv_t *strv, cutis_size n)
{
    if (n > strv->count) n = strv->count;
    strv->count -= n;
    strv->data += n;
}

CUTIS_DEF_SI void cutis_strv_chop_right(cutis_strv_t *strv, cutis_size n)
{
    if (n > strv->count) n = strv->count;
    strv->count -= n;
}

CUTIS_DEF_SI void cutis_strv_trim_left(cutis_strv_t *strv)
{
    cutis_size count = 0;
    while (count < strv->count && isspace(strv->data[count])) {
        count++;
    }
    cutis_strv_chop_left(strv, count);
}

CUTIS_DEF_SI void cutis_strv_trim_right(cutis_strv_t *strv)
{
    cutis_size count = 0;
    while (count < strv->count && isspace(strv->data[strv->count - (count + 1)])) {
        count++;
    }
    cutis_strv_chop_right(strv, count);
}

CUTIS_DEF_SI void cutis_strv_trim(cutis_strv_t *strv)
{
    cutis_strv_trim_left(strv);
    cutis_strv_trim_right(strv);
}

CUTIS_DEF_SI cutis_strv_t cutis_strv_chop_by_delim(cutis_strv_t *strv, cutis_char delim)
{
    cutis_size i = 0;
    while (i < strv->count && strv->data[i] != delim) {
        i++;
    }

    cutis_strv_t res_strv;
    if (i < strv->count) {
        res_strv = (cutis_strv_t){
            .data = strv->data,
            .count = i,
        };
        cutis_strv_chop_left(strv, i + 1);
        return res_strv;
    }

    res_strv = *strv;
    cutis_strv_chop_left(strv, strv->count);
    return res_strv;
}

#define cutis_strv_empty(strv) (strv.count == 0)
#define cutis_strvlen(strv) strv.count
// TODO make a function and check if idx larger than strv->count
#define cutis_strv_char_at(strv, idx) (strv).data[cutis_min((strv).count - 1, (idx))]

CUTIS_DEF_SI cutis_strv_t cutis_read_file_strv(cutis_cchar *filepath, cutis_size capacity)
{
    FILE *f = fopen(filepath, "rb");
    cutis_char *buffer = malloc(capacity);
    cutis_size size = fread(buffer, 1, capacity, f);

    cutis_strv_t s = {
        .data = buffer,
        .count = size,
    };

    fclose(f);
    return s;
}

CUTIS_DEF_SI cutis_i32 cutis_strv_atoi(cutis_strv_t *strv)
{
    // TODO deal with negatives
    // TODO deal with leading spaces, non-destructive triming?
    cutis_i32 res = 0;
    cutis_i8 neg = 1;
    for (cutis_size i = 0; i < strv->count; i++) {
        cutis_char el = strv->data[i];
        if (el == '-') {
            neg = -1;
            continue;
        } else if (el < '0' || el > '9') {
            break;
        }
        res = (res * 10) + (el - '0');
    }

    return res * neg;
}

// TODO some kind of for section in strv chopped with delims

/* Math */
#ifdef CUTIS_MATH
#include <math.h>

// TODO figure out do I do one function for each type (too many) and then do generic
// macro or just single macro that takes in type?
CUTIS_DEF_SI cutis_f64 cutis_rand(cutis_f64 lower, cutis_f64 upper)
{
    return lower + (((cutis_f64)rand() / (cutis_f64)RAND_MAX) * (upper - lower));
}
CUTIS_DEF_SI cutis_f32 cutis_randf(cutis_f32 lower, cutis_f64 upper)
{
    return lower + (((cutis_f32)rand() / (cutis_f32)RAND_MAX) * (upper - lower));
}

CUTIS_DEF_SI cutis_f64 cutis_sigmoid(cutis_f64 n) { return 1 / (1 + exp(-n)); }
CUTIS_DEF_SI cutis_f32 cutis_sigmoidf(cutis_f32 n) { return 1 / (1 + expf(-n)); }
#endif // CUTIS_MATH

#endif // _CUTIS_H

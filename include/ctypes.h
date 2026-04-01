#ifndef CTYPES_H_
#define CTYPES_H_

#if (defined(__has_include) && __has_include(<inttypes.h>)) ||  \
    defined(INCLUDE_INTTYPES_H)
#include <inttypes.h>
#endif /*  (defined(__has_include) && __has_include(<inttypes.h>)) ||          \
          defined(INCLUDE_INTTYPES_H) */

/**
 * Making sure we have stdint even
 * in pre VisualC 6.0 cause ain't
 * nobody care about VC 5.0
 */
#if defined(_MSC_VER)
#if _MSC_VER < 1300
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
#else
typedef signed __int8 int8_t;
typedef unsigned __int8 uint8_t;
typedef signed __int16 int16_t;
typedef unsigned __int16 uint16_t;
typedef signed __int32 int32_t;
typedef unsigned __int32 uint32_t;
#endif
typedef signed __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifndef _UINTPTR_T_DEFINED
#ifdef _WIN64
typedef unsigned __int64 uintptr_t;
#else
typedef unsigned int uintptr_t;
#endif /* !_WIN64 */
#endif /* !_UINTPTR_T_DEFINED */
#else
#include <stdint.h>
#endif

/*=================*
 * size types      *
 *=================*/

#ifndef ssize_t
typedef intptr_t ssize_t;
#define CMAX_SSIZE INTPTR_MAX
#define CMIN_SSIZE INTPTR_MIN
#endif /* !ssize_t */

#ifdef SIZE_MAX
#define CMAX_SIZE SIZE_MAX
#else
#define CMAX_SIZE ((size_t)-1)
#endif /* SIZE_MAX */

/*=================*
 * unsigned types  *
 *=================*/

typedef uint8_t uint8;
#define CMIN_UINT8 ((uint8)0)
#define CMAX_UINT8 ((uint8)~0)
cstatic_assert(sizeof(uint8) == 1, sizeof_uint8);

typedef uint16_t uint16;
#define CMIN_UINT16 ((uint16)0)
#define CMAX_UINT16 ((uint16)~0)
cstatic_assert(sizeof(uint16) == 2, sizeof_uint16);

typedef uint32_t uint32;
#define CMIN_UINT32 ((uint32)0)
#define CMAX_UINT32 ((uint32)~0)
cstatic_assert(sizeof(uint32) == 4, sizeof_uint32);

typedef uint64_t uint64;
#define CMIN_UINT64 ((uint64)0)
#define CMAX_UINT64 ((uint64)~0)
cstatic_assert(sizeof(uint64) == 8, sizeof_uint64);

/*=================*
 * unsigned types  *
 *=================*/

typedef int8_t int8;
#define CMAX_INT8 ((int8)(CMAX_UINT8 >> 1))
#define CMIN_INT8 ((int8)(-CMAX_UINT8 - 1))
cstatic_assert(sizeof(int8) == 1, sizeof_int8);

typedef int16_t int16;
#define CMAX_INT16 ((int16)(CMAX_UINT16 >> 1))
#define CMIN_INT16 ((int16)(-CMAX_UINT16 - 1))
cstatic_assert(sizeof(int16) == 2, sizeof_int16);

typedef int32_t int32;
#define CMAX_INT32 ((int32)(CMAX_UINT32 >> 1))
#define CMIN_INT32 ((int32)(-CMAX_INT32 - 1))
cstatic_assert(sizeof(int32) == 4, sizeof_int32);

typedef int64_t int64;
#define CMAX_INT64 ((int64)(CMAX_UINT64 >> 1))
#define CMIN_INT64 ((int64)(-CMAX_INT64 - 1))
cstatic_assert(sizeof(int64) == 8, sizeof_int64);

typedef intptr_t ctime_t;
#define CMAX_TIME ((ctime_t)INTPTR_MAX)
#define CMIN_TIME ((ctime_t)INTPTR_MIN)

/*=================*
 * floating-point  *
 *=================*/

#ifndef CFLT_EPSILON
#ifdef FLT_EPSILON
#define CFLT_EPSILON FLT_EPSILON
#else
#define CFLT_EPSILON 1.192092896e-07f
#endif /* FLT_EPSILON */
#endif /* !CFLT_EPSILON */

/*=================*
 * Helpers         *
 *=================*/

/* PRIxN helpers */
#ifndef CPRId64
#ifdef PRId64
#define CPRId64 PRId64
#elif defined(CPLATFORM_WINDOWS)
#define CPRId64 "I64d"
#elif defined(__LP64__) && !defined(CPLATFORM_APPLE)                           \
    && !defined(CPLATFORM_EMSCRIPTEN)
#define CPRId64 "ld"
#else
#define CPRId64 "lld"
#endif /* PRId64 */
#endif /* !CPRId64 */

#ifndef CPRIu64
#ifdef PRIu64
#define CPRIu64 PRIu64
#elif defined(CPLATFORM_WINDOWS)
#define CPRIu64 "I64u"
#elif defined(__LP64__) && !defined(CPLATFORM_APPLE)                           \
    && !defined(CPLATFORM_EMSCRIPTEN)
#define CPRIu64 "lu"
#else
#define CPRIu64 "llu"
#endif /* PRIu64 */
#endif /* !CPRIu64 */

#ifndef CPRIx64
#ifdef PRIx64
#define CPRIx64 PRIx64
#elif defined(CPLATFORM_WINDOWS)
#define CPRIx64 "I64x"
#elif defined(__LP64__) && !defined(CPLATFORM_APPLE)                           \
    && !defined(CPLATFORM_EMSCRIPTEN)
#define CPRIx64 "lx"
#else
#define CPRIx64 "llx"
#endif /* PRIx64 */
#endif /* !CPRIx64 */

#ifndef CPRIX64
#ifdef PRIX64
#define CPRIX64 PRIX64
#elif defined(CPLATFORM_WINDOWS)
#define CPRIX64 "I64X"
#elif defined(__LP64__) && !defined(CPLATFORM_APPLE)                           \
    && !defined(CPLATFORM_EMSCRIPTEN)
#define CPRIX64 "lX"
#else
#define CPRIX64 "llX"
#endif /* PRIX64 */
#endif /* !CPRIX64 */

#ifndef CPRId32
#ifdef PRId32
#define CPRId32 PRId32
#elif defined(CPLATFORM_WINDOWS)
#define CPRId32 "I32d"
#else
#define CPRId32 "d"
#endif /* PRId32 */
#endif /* !CPRId32 */

#ifndef CPRIu32
#ifdef PRIu32
#define CPRIu32 PRIu32
#elif defined(CPLATFORM_WINDOWS)
#define CPRIu32 "I32u"
#else
#define CPRIu32 "u"
#endif /* PRIu32 */
#endif /* !CPRIu32 */

#ifndef CPRIx32
#ifdef PRIx32
#define CPRIx32 PRIx32
#elif defined(CPLATFORM_WINDOWS)
#define CPRIx32 "I32x"
#else
#define CPRIx32 "x"
#endif /* PRIx32 */
#endif /* !CPRIx32 */

#ifndef CPRIX32
#ifdef PRIX32
#define CPRIX32 PRIX32
#elif defined(CPLATFORM_WINDOWS)
#define CPRIX32 "I32X"
#else
#define CPRIX32 "X"
#endif /* PRIX32 */
#endif /* !CPRIX32 */

/* 64-bit integer suffix */
#ifndef CUINT64_C
#ifdef UINT64_C
#define CUINT64_C(c) UINT64_C(c)
#elif defined(_WIN32)
#define CUINT64_C(c) c##ui64
#elif defined(__LP64__) || defined(_LP64)
#define CUINT64_C(c) c##UL
#else
#define CUINT64_C(c) c##ULL
#endif /* UINT64_C */
#endif /* !CUINT64_C */

#ifndef CINT64_C
#ifdef INT64_C
#define CINT64_C(c) INT64_C(c)
#elif defined(_WIN32)
#define CINT64_C(c) c##i64
#elif defined(__LP64__) || defined(_LP64)
#define CINT64_C(c) c##L
#else
#define CINT64_C(c) c##LL
#endif /* INT64_C */
#endif /* !CINT64_C */

#endif /* !CTYPES_H_ */

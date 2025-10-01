#ifndef BASE_H
#define BASE_H

////////////////////////////
// ~geb: foriegn includes

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

////////////////////////////
// ~geb: context cracking

#ifndef DEBUG_BUILD
#define DEBUG_BUILD 1
#endif

//-----------
// Compiler
#if defined(__clang__)
# define COMPILER_CLANG 1
#else
# define COMPILER_CLANG 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
# define COMPILER_GCC 1
#else
# define COMPILER_GCC 0
#endif

#if defined(_MSC_VER)
# define COMPILER_CL 1
#else
# define COMPILER_CL 0
#endif

#if !COMPILER_CLANG && !COMPILER_GCC && !COMPILER_CL
# error "Unsupported compiler"
#endif

//-----------
// OS
#if defined(_WIN32) || defined(_WIN64)
# define OS_WINDOWS 1
# define OS_STRING  "Windows"
#else
# define OS_WINDOWS 0
#endif

#if defined(__APPLE__) && defined(__MACH__)
# define OS_MAC 1
# define OS_STRING  "MacOS"
#else
# define OS_MAC 0
#endif

#if defined(__linux__)
# define OS_LINUX 1
# define OS_STRING  "Linux"
#else
# define OS_LINUX 0
#endif

#if defined(__unix__) && !OS_MAC && !OS_LINUX
# define OS_UNIX 1
# define OS_STRING  "Unix"
#else
# define OS_UNIX 0
#endif

#if !OS_WINDOWS && !OS_MAC && !OS_LINUX && !OS_UNIX
# error "OS not detected"
#endif

//-----------
// Architecture
#if defined(__x86_64__) || defined(_M_X64)
# define ARCH_X64 1
# define ARCH_STRING  "x64"
#else
# define ARCH_X64 0
#endif

#if defined(__i386__) || defined(_M_IX86)
# define ARCH_X86 1
# define ARCH_STRING  "x86"
#else
# define ARCH_X86 0
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
# define ARCH_ARM64 1
# define ARCH_STRING  "arm64"
#else
# define ARCH_ARM64 0
#endif


#if defined(__arm__) || defined(_M_ARM)
# define ARCH_ARM32 1
# define ARCH_STRING  "arm32"
#else
# define ARCH_ARM32 0
#endif

#if !ARCH_X64 && !ARCH_X86 && !ARCH_ARM64 && !ARCH_ARM32
# error "Failed to detect ARCH"
#endif


#if ARCH_X64 || ARCH_ARM64 
# define ARCH_64BIT 1
# define ARCH_32BIT 0
# define WORD_SIZE  8
#elif ARCH_X86 || ARCH_ARM32
# define ARCH_64BIT 0
# define ARCH_32BIT 1
# define WORD_SIZE  4
#endif


////////////////////////////
// ~geb: macro defines

#define STATIC_ASSERT _Static_assert
#define ALIGN_UP(x, align) ( ((x) + ((align) - 1)) & ~((align) - 1) )

#define internal      static
#define global        static
#define local_persist static

#define MIN(x, y) (x < y ? x : y)
#define MAX(x, y) (x > y ? x : y)
#define ABS(x) ( x > 0 ? x : -x)

#define CLAMP(x, min, max) MIN(max, MAX(min, x))
#define LERP(a, b, t)       (a + t * (b - a))

#if COMPILER_CLANG || COMPILER_GCC
# define force_inline inline __attribute__((always_inline))
#elif COMPILER_CL
# define force_inline __forceinline
#else
# define force_inline inline
#endif

////////////////////////////
// ~geb: type shorthands

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

typedef float    f32;
typedef double   f64;

typedef uint8_t  bool;

#define true   ((bool)1)
#define false  ((bool)0)

#if ARCH_64BIT 
typedef u64   usize;
#elif ARCH_32BIT
typedef u32   usize;
#endif

STATIC_ASSERT(sizeof(f32) == 4, "float32 size missmatch");
STATIC_ASSERT(sizeof(f64) == 8, "float64 size missmatch");

/////////////////////////////////
// ~geb: Arena allocator

#define ARENA_ZERO_MEM 1

#define KB(x) (x     * 1024)
#define MB(x) (KB(x) * 1024)
#define GB(x) (MB(x) * 1024)

typedef struct Arena Arena;
struct Arena {
  u8    *base;
  usize  used;
  usize  capacity;
  bool   has_parent;
};

typedef struct {
  usize pos;
} Mem_Bookmark;

internal Arena arena_new(usize capacity);
internal Arena arena_new_scratch(Arena *parent, usize capacity);
internal void  arena_delete(Arena *arena);
internal void *arena_alloc(Arena *arena, usize size);
internal void *arena_alloc_aligned(Arena *arena, usize size, usize alignment);
internal void  arena_reset(Arena *arena);
internal void  arena_reset_to(Arena *arena, const Mem_Bookmark bookmark);
internal void  print_arena_stats(Arena *arena, const char *label);
internal Mem_Bookmark arena_pos(Arena *arena);

#define arena_push_struct(arena, type) \
  ((type*)arena_alloc_aligned((arena), sizeof(type), _Alignof(type)))
#define arena_push_array(arena, type, count) \
  ((type*)arena_alloc_aligned((arena), sizeof(type) * (count), _Alignof(type)))

////////////////////////////
// ~geb: String

typedef struct String8 String8;
struct String8 {
  u8 *str;
  usize len;
};

internal String8 str8(u8 *str, usize size);
internal String8 str8_slice(u8 *first, u8 *one_past_last);
internal String8 str8_zero(void);
internal String8 str8_cpy(Arena *arena, String8 src);
internal bool    char_isspace(char c);

#define str8_lit(S) str8((u8*)(S), sizeof(S)-1)
#define str8_fmt(str8) (i32)str8.len, str8.str

////////////////////////////
// ~geb: logging

#if DEBUG_BUILD
# define LOG_BASE(stream, level, fmt, ...)                       \
  do {                                                           \
    fprintf(stream, "[%s] %s:%d (%s): " fmt "\n",                \
            level, __FILE__, __LINE__, __func__, ##__VA_ARGS__); \
  } while (0)

# define LOG_ERROR(fmt, ...)   LOG_BASE(stderr, "ERROR", fmt, ##__VA_ARGS__)
# define LOG_WARN(fmt,  ...)    LOG_BASE(stderr, "WARN ", fmt, ##__VA_ARGS__)
# define LOG_INFO(fmt,  ...)    LOG_BASE(stdout, "INFO ", fmt, ##__VA_ARGS__)
# define LOG_DEBUG(fmt, ...)   LOG_BASE(stdout, "DEBUG", fmt, ##__VA_ARGS__)
#else
# define LOG_ERROR(fmt, ...)   ((void)0)
# define LOG_WARN(fmt, ...)    ((void)0)
# define LOG_INFO(fmt, ...)    ((void)0)
# define LOG_DEBUG(fmt, ...)   ((void)0)
#endif



force_inline f64 
random_f64() {
  return (f64)rand() / (f64)RAND_MAX; // [0,1]
}

force_inline f64 
random_range_f64(f64 min, f64 max) {
  return min + (max - min) * random_f64();
}

#endif

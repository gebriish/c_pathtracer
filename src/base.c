#include "base.h"

///////////////////////////////
// ~geb: Arena

internal Arena 
arena_new(usize capacity)
{
  Arena result = {
    .used = 0,
    .capacity = capacity,
    .base = malloc(capacity),
    .has_parent = false,
  };

  if (!result.base) {
    LOG_ERROR("Failed to allocate Arena backing memory");
    return (Arena){0}; 
  }

#if ARENA_ZERO_MEM
  memset(result.base, 0, capacity);
#endif

  return result;
}


internal Arena 
arena_new_scratch(Arena *parent, usize capacity)
{
  Arena result = {
    .used = 0,
    .capacity = capacity,
    .base = arena_alloc(parent, capacity),
    .has_parent = true
  };

  if (!result.base) {
    LOG_ERROR("Failed to allocate Arena backing memory");
    return (Arena){0}; 
  }

  return result;
}

internal void 
arena_delete(Arena *arena) 
{
  if (!arena) return;

  if (!arena->has_parent && arena->base) {
    free(arena->base);
  }

#if ARENA_ZERO_MEM
  *arena = (Arena){0};
#endif
}

internal void *
arena_alloc(Arena *arena, usize size)
{
  return arena_alloc_aligned(arena, size, WORD_SIZE);
}

internal void *
arena_alloc_aligned(Arena *arena, usize size, usize alignment)
{
  if (!arena || !arena->base) return NULL;
  LOG_INFO("Alloc request %zu bytes", size);

  usize prev_used = arena->used;
  usize current_pos  = ALIGN_UP(prev_used, alignment);
  usize size_aligned = ALIGN_UP(size, alignment);

  if (current_pos + size_aligned > arena->capacity) {
    LOG_ERROR("Arena ran out of space");
    return NULL;
  }


  void *result = (void *)(arena->base + current_pos);
  arena->used = current_pos + size_aligned;

  LOG_INFO("|\tbump incremented :  %zu bytes", arena->used - prev_used);
  LOG_INFO("|\tarena used       :  %zu bytes", arena->used);
  return result;
}

internal void  
arena_reset(Arena *arena)
{
  if (!arena) return;

  arena->used = 0;

#if ARENA_ZERO_MEM
  memset(arena->base, 0, arena->capacity);
#endif
  LOG_INFO("Arena cleared");
}

internal void 
arena_reset_to(Arena *arena, const Mem_Bookmark bookmark)
{
  if (!arena || bookmark.pos > arena->used) return;

#if ARENA_ZERO_MEM
  memset(arena->base + bookmark.pos, 0, arena->used - bookmark.pos);
#endif
  LOG_INFO("Arena reset to %zu bytes", bookmark.pos);

  arena->used = bookmark.pos;
}

internal Mem_Bookmark 
arena_pos(Arena *arena)
{
  if (!arena) 
    return (Mem_Bookmark) {0};

  return (Mem_Bookmark) { arena->used };
}

internal void
print_arena_stats(Arena *arena, const char *label)
{
  if (!arena) {
    LOG_INFO("%s: NULL arena", label ? label : "Arena");
    return;
  }

  LOG_INFO("%s: %zu/%zu bytes used (%.1f%%)", 
           label ? label : "Arena",
           arena->used, 
           arena->capacity,
           arena->capacity > 0 ? (double)arena->used / arena->capacity * 100.0 : 0.0);
}

////////////////////////////
// ~geb: String

internal String8 
str8(u8 *str, usize size)
{
  String8 result = {str, size};
  return result;
}

internal String8 
str8_slice(u8 *first, u8 *one_past_last)
{
  String8 result = {first, (usize)(one_past_last - first)};
  return result;
}

internal String8 str8_zero(void)
{
  String8 result = {0};
  return result;
}

internal String8 
str8_cpy(Arena *arena, String8 src)
{
  String8 string = {NULL, src.len};
  string.str = arena_alloc(arena, src.len * sizeof(u8));
  if (!string.str) { 
    LOG_ERROR("str8_copy Alloc failed");
    return (String8) {0};
  }

  memcpy(string.str, src.str, src.len);

  return string;
}


internal bool 
char_isspace(char c) {
  return (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\f' || c == '\v');
}


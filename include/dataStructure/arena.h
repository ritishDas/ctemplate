#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>

typedef struct arena {
  void *buffer;
  size_t bufferSize;
  size_t index;
  struct arena *next;
  struct arena *tail;
} Arena;

Arena *arenaInit(size_t byte);

void *getMem(Arena *a, size_t byte);

void freeArena(Arena *a);

void arenaReset(Arena *a);

#endif

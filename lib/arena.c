#include "dataStructure/arena.h"
#include "log.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

Arena *arenaInit(size_t byte) {
  if (byte == 0) {
    log_error("arenaInit: size must be greater than 0");
    return nullptr;
  }

  Arena *newArena = malloc(sizeof(Arena));
  if (!newArena) {
    log_error("arenaInit: failed to allocate Arena struct (%zu bytes)",
              sizeof(Arena));
    return nullptr;
  }

  newArena->buffer = malloc(byte);
  if (!newArena->buffer) {
    log_error("arenaInit: failed to allocate buffer (%zu bytes)", byte);
    free(newArena);
    return nullptr;
  }

  newArena->bufferSize = byte;
  newArena->index = 0;
  newArena->next = nullptr;
  newArena->tail = newArena;
  return newArena;
}

void *getMem(Arena *a, size_t byte) {
  if (!a) {
    log_error("getMem: arena is null");
    return nullptr;
  }
  if (byte == 0) {
    log_warn("getMem: requested 0 bytes");
    return nullptr;
  }

  Arena *curr = a->tail;
  size_t alignment = alignof(max_align_t);
  size_t padding =
      (alignment - (curr->index & (alignment - 1))) & (alignment - 1);
  size_t remaining = curr->bufferSize - curr->index;

  if (padding > remaining || byte > remaining - padding) {
    padding = 0;
    size_t doubled = curr->bufferSize <= SIZE_MAX / 2 ? curr->bufferSize * 2
                                                      : curr->bufferSize;
    size_t newSize = doubled > byte ? doubled : byte;

    curr->next = arenaInit(newSize);
    if (!curr->next) {
      log_error("getMem: failed to expand arena (requested %zu bytes)",
                newSize);
      return nullptr;
    }

    curr = curr->next;
    a->tail = curr;
  }

  curr->index += padding;
  void *ptr = (uint8_t *)curr->buffer + curr->index;
  curr->index += byte;
  return ptr;
}

void freeArena(Arena *a) {
  while (a) {
    Arena *next = a->next;
    free(a->buffer);
    free(a);
    a = next;
  }
}

void arenaReset(Arena *a) {
  if (!a) {
    log_warn("arenaReset: arena is null");
    return;
  }

  freeArena(a->next);
  a->next = nullptr;
  a->tail = a;
  a->index = 0;
}

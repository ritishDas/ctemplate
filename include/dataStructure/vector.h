#ifndef VECTOR_H
#define VECTOR_H

#include "log.h"
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define Vector(type)                                                           \
  struct {                                                                     \
    type *data;                                                                \
    size_t size;                                                               \
    size_t capacity;                                                           \
  }

#define VECTOR_INIT(v)                                                         \
  do {                                                                         \
    typeof(v) _vec = (v);                                                      \
    if (!_vec) {                                                               \
      log_error("VECTOR_INIT: vector is null");                                \
      break;                                                                   \
    }                                                                          \
    _vec->data = nullptr;                                                      \
    _vec->size = 0;                                                            \
    _vec->capacity = 0;                                                        \
  } while (0)

#define VECTOR_PUSH(v, val)                                                    \
  do {                                                                         \
    typeof(v) _vec = (v);                                                      \
    if (!_vec) {                                                               \
      log_error("VECTOR_PUSH: vector is null");                                \
      break;                                                                   \
    }                                                                          \
    if (_vec->size >= _vec->capacity) {                                        \
      if (_vec->capacity > SIZE_MAX / 2) {                                     \
        log_fatal("VECTOR_PUSH: capacity overflow (capacity=%zu)",             \
                  _vec->capacity);                                             \
        exit(EXIT_FAILURE);                                                    \
      }                                                                        \
      size_t _new_cap = _vec->capacity ? _vec->capacity * 2 : 4;               \
      if (_new_cap > SIZE_MAX / sizeof(*_vec->data)) {                         \
        log_fatal("VECTOR_PUSH: allocation size overflow (capacity=%zu)",      \
                  _new_cap);                                                   \
        exit(EXIT_FAILURE);                                                    \
      }                                                                        \
      void *_ptr = realloc(_vec->data, _new_cap * sizeof(*_vec->data));        \
      if (!_ptr) {                                                             \
        log_fatal("VECTOR_PUSH: reallocation failed (%zu bytes): %s",          \
                  _new_cap * sizeof(*_vec->data), strerror(errno));            \
        exit(EXIT_FAILURE);                                                    \
      }                                                                        \
      _vec->data = _ptr;                                                       \
      _vec->capacity = _new_cap;                                               \
    }                                                                          \
    _vec->data[_vec->size++] = (val);                                          \
  } while (0)

#define VECTOR_POP(v)                                                          \
  do {                                                                         \
    typeof(v) _vec = (v);                                                      \
    if (!_vec) {                                                               \
      log_error("VECTOR_POP: vector is null");                                 \
      break;                                                                   \
    }                                                                          \
    if (_vec->size == 0) {                                                     \
      log_warn("VECTOR_POP: vector is already empty");                         \
      break;                                                                   \
    }                                                                          \
    _vec->size--;                                                              \
  } while (0)

#define VECTOR_FREE(v)                                                         \
  do {                                                                         \
    typeof(v) _vec = (v);                                                      \
    if (!_vec) {                                                               \
      log_warn("VECTOR_FREE: vector is null");                                 \
      break;                                                                   \
    }                                                                          \
    free(_vec->data);                                                          \
    _vec->data = nullptr;                                                      \
    _vec->size = 0;                                                            \
    _vec->capacity = 0;                                                        \
  } while (0)

#endif

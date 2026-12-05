# nanoweb2

A minimal C23 (`-std=c2x`) starter template featuring a debug/release `Makefile` with AddressSanitizer and UndefinedBehaviorSanitizer enabled by default, structured logging, and foundational data structures.

## Project Structure

```text
.
├── Makefile
├── include/
│   ├── log.h                     # rxi/log.c header (v0.1.0)
│   └── dataStructure/
│       ├── arena.h               # Linked-block bump arena allocator
│       ├── khash.h               # Attractive Chaos klib hash table (0.2.8)
│       ├── list.h                # Generic slice/list struct macro
│       └── vector.h              # Type-generic dynamic array macros
├── lib/
│   ├── arena.c                   # Arena allocator implementation
│   └── log.c                     # Logger implementation
└── src/
    └── main.c                    # Application entry point
```

Build outputs (`bin/`, `obj/`), editor/LSP metadata (`compile_commands.json`, `.cache/`), `.env`, and `log.txt` are excluded via `.gitignore`.

## Requirements

- `gcc` with C23 (`-std=c2x`) and `typeof` / `nullptr` support
- GNU `make`
- `libasan` / `libubsan` (required by the default `debug` target)

## Building and Running

```sh
# Build the debug binary (bin/app) with -Og -g3 -fsanitize=address,undefined
make
# or explicitly:
make debug

# Build and run the debug binary
make run

# Build the release binary (bin/app-release) with -O2 -DNDEBUG
make release
# or:
make build

# Remove obj/ and bin/
make clean
```

All `.c` files under `src/` and `lib/` are discovered automatically, with header dependency tracking enabled via `-MMD -MP`. Compiler flags enforce `-std=c2x -Wall -Wextra -Werror`.

## Included Modules

### Arena Allocator (`include/dataStructure/arena.h`, `lib/arena.c`)

A bump allocator that aligns allocations to `alignof(max_align_t)` and chains new blocks when capacity is exceeded (doubling the current block size, or sizing to the requested allocation if larger).

- `Arena *arenaInit(size_t byte)` — Allocates an arena with an initial buffer of `byte` bytes.
- `void *getMem(Arena *a, size_t byte)` — Allocates `byte` aligned bytes from the arena, expanding if needed.
- `void arenaReset(Arena *a)` — Frees chained expansion blocks and resets the primary block's offset to `0`.
- `void freeArena(Arena *a)` — Frees the entire arena chain.

### Dynamic Vector (`include/dataStructure/vector.h`)

A macro-based generic dynamic array using C23 `typeof`.

- `Vector(type)` — Declares an anonymous struct with `data`, `size`, and `capacity`.
- `VECTOR_INIT(v)` — Initializes a vector pointer to empty (`nullptr`, `0`, `0`).
- `VECTOR_PUSH(v, val)` — Appends `val`, growing capacity from `4` by powers of two. Logs a fatal error and calls `exit(EXIT_FAILURE)` on overflow or `realloc` failure.
- `VECTOR_POP(v)` — Decrements `size` if non-empty.
- `VECTOR_FREE(v)` — Frees `data` and resets fields.

### List (`include/dataStructure/list.h`)

- `List(type)` — Minimal generic struct holding `type *data` and `size_t size`.

### Hash Table (`include/dataStructure/khash.h`)

Vendored copy of [`khash.h`](include/dataStructure/khash.h) (v0.2.8, MIT License) providing macro-generated open-addressing hash maps and sets.

### Logger (`include/log.h`, `lib/log.c`)

Vendored copy of [`rxi/log.c`](lib/log.c) (v0.1.0, MIT License), compiled with `-DLOG_USE_COLOR`.

- Logging macros: `log_trace`, `log_debug`, `log_info`, `log_warn`, `log_error`, `log_fatal`
- Configuration: `log_set_level`, `log_set_quiet`, `log_set_lock`, `log_add_fp`, `log_add_callback`, `log_level_string`

## Third-Party Licenses

- `include/log.h` and `lib/log.c`: Copyright (c) 2020 rxi, MIT License.
- `include/dataStructure/khash.h`: Copyright (c) 2008, 2009, 2011 Attractive Chaos, MIT License.

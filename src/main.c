#include "dataStructure/arena.h"
#include "log.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  printf("Hello World\n");

  FILE *fp = fopen("log.txt", "w");
  if (log_add_fp(fp, LOG_TRACE) < 0) {
    perror("Couldn't register log file exiting ...");
    exit(1);
  }

  Arena *arr = arenaInit(50);

  log_error("arenaInit: failed to allocate Arena struct");
  freeArena(arr);

  return EXIT_SUCCESS;
}

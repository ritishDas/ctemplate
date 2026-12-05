#include "dataStructure/arena.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  printf("Hello World\n");

  Arena *arr = arenaInit(50);

  freeArena(arr);

  return EXIT_SUCCESS;
}

#include <stdio.h> 
#include "hashmap.h"

int main() {
  HashMap *map = new_hashmap();

  Entry e = {"pedro", 2};
  hashmap_push(map, e);

  int val = hashmap_get(map, "pedro");

  printf("%d\n", val);
  return 0;
}


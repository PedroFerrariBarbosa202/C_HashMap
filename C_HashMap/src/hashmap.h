#ifndef HASHMAP
#define HASHMAP

typedef struct Entry{
  char* key;
  int val;
  struct Entry *next;
} Entry;

typedef struct {
  Entry *entries;
  int size;
} HashMap;

HashMap *new_hashmap();
int hashmap_get(HashMap *map, const char* key);
void hashmap_push(HashMap *map, Entry entry);

#endif

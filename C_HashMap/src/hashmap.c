#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define HASHMAP_SIZE 1024

typedef struct Entry{
  char* key;
  int val;
  struct Entry *next;
} Entry;

typedef struct {
  Entry *entries;
  int size;
} HashMap;

HashMap *new_hashmap(){
  HashMap *map = malloc(sizeof(HashMap));
  map->size = HASHMAP_SIZE;
  map->entries = calloc(map->size, sizeof(Entry));
  return map;
}

unsigned int get_hash(const char *key){
  unsigned int hash = 0;

  for(int i = 0; key[i] != '\0'; i++){
    hash = hash * 31 + key[i];
  }

  return hash;
}

int hashmap_get(HashMap *map, const char* key){
  unsigned int hash = get_hash(key);
  unsigned int index = hash % map->size;
  if(map->entries[index].key == NULL) return 0;

  // do a linked list search for the key
  Entry *node = &map->entries[index];
  while(node != NULL && node->key != NULL){
    if(strcmp(node->key, key) == 0){
      return node->val;
    }
    node = node->next;
  }

  return 0;
}

void hashmap_push(HashMap *map, Entry entry){
  unsigned int hash = get_hash(entry.key);
  unsigned int index = hash % map->size;
  
  if(map->entries[index].key == NULL){
    entry.next = NULL;
    map->entries[index] = entry; 
  }else{
    Entry *node = &map->entries[index];

    while(node->next != NULL){
      node = node->next;
    }
    
    Entry *new_entry = malloc(sizeof(Entry));
    *new_entry = entry;
    new_entry->next = NULL;

    node->next = new_entry;
  }
}


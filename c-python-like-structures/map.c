#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

typedef struct Entry {
    char* key;
    void* value;
    struct Entry* next;
} Entry;

typedef struct {
    Entry** buckets;
    int size;
} Map;

Map* map_new() {
    Map* m = malloc(sizeof(Map));
    m->buckets = calloc(TABLE_SIZE, sizeof(Entry*));
    m->size = 0;
    return m;
}

int hash(char* key) {
    int hash = 0;
    for (int i = 0; key[i]; i++) {
        hash = (hash + key[i]) % TABLE_SIZE;
    }
    return hash;
}

void map_set(Map* m, char* key, void* value) {
    int index = hash(key);
    Entry* current = m->buckets[index];
    
    while (current) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    Entry* new_entry = malloc(sizeof(Entry));
    new_entry->key = strdup(key);
    new_entry->value = value;
    new_entry->next = m->buckets[index];
    m->buckets[index] = new_entry;
    m->size++;
}

void* map_get(Map* m, char* key) {
    int index = hash(key);
    Entry* current = m->buckets[index];
    
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

int map_has(Map* m, char* key) {
    int index = hash(key);
    Entry* current = m->buckets[index];
    
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void map_free(Map* m) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry* current = m->buckets[i];
        while (current) {
            Entry* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    free(m->buckets);
    free(m);
}

int main() {
    Map* m = map_new();
    
    int a = 42;
    int b = 84;
    int c = 126;
    
    map_set(m, "answer", &a);
    map_set(m, "double", &b);
    map_set(m, "triple", &c);
    
    printf("Map size: %d\n", m->size);
    printf("Has 'answer': %d\n", map_has(m, "answer"));
    printf("Has 'nothing': %d\n", map_has(m, "nothing"));
    printf("answer: %d\n", *(int*)map_get(m, "answer"));
    printf("double: %d\n", *(int*)map_get(m, "double"));
    printf("triple: %d\n", *(int*)map_get(m, "triple"));
    
    int d = 999;
    map_set(m, "answer", &d);
    printf("After update - answer: %d\n", *(int*)map_get(m, "answer"));
    
    map_free(m);
    
    return 0;
}
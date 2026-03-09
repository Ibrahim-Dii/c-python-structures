#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_SIZE 16
#define LOAD_FACTOR 0.75

typedef struct Node {
    char* key;
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node** buckets;
    int size;
    int capacity;
} HashMap;

HashMap* hashmap_new() {
    HashMap* hm = malloc(sizeof(HashMap));
    hm->capacity = INIT_SIZE;
    hm->size = 0;
    hm->buckets = calloc(hm->capacity, sizeof(Node*));
    return hm;
}

int hash_code(char* key, int capacity) {
    int h = 0;
    for (int i = 0; key[i]; i++) {
        h = (h * 31 + key[i]) % capacity;
    }
    return h;
}

void hashmap_resize(HashMap* hm) {
    int old_cap = hm->capacity;
    Node** old_buckets = hm->buckets;
    
    hm->capacity *= 2;
    hm->buckets = calloc(hm->capacity, sizeof(Node*));
    hm->size = 0;
    
    for (int i = 0; i < old_cap; i++) {
        Node* current = old_buckets[i];
        while (current) {
            int index = hash_code(current->key, hm->capacity);
            Node* temp = current;
            current = current->next;
            
            temp->next = hm->buckets[index];
            hm->buckets[index] = temp;
            hm->size++;
        }
    }
    free(old_buckets);
}

void hashmap_put(HashMap* hm, char* key, int value) {
    if ((float)hm->size / hm->capacity > LOAD_FACTOR) {
        hashmap_resize(hm);
    }
    
    int index = hash_code(key, hm->capacity);
    Node* current = hm->buckets[index];
    
    while (current) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    Node* new_node = malloc(sizeof(Node));
    new_node->key = strdup(key);
    new_node->value = value;
    new_node->next = hm->buckets[index];
    hm->buckets[index] = new_node;
    hm->size++;
}

int hashmap_get(HashMap* hm, char* key) {
    int index = hash_code(key, hm->capacity);
    Node* current = hm->buckets[index];
    
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return -1;
}

void hashmap_free(HashMap* hm) {
    for (int i = 0; i < hm->capacity; i++) {
        Node* current = hm->buckets[i];
        while (current) {
            Node* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    free(hm->buckets);
    free(hm);
}

int main() {
    HashMap* hm = hashmap_new();
    
    hashmap_put(hm, "one", 1);
    hashmap_put(hm, "two", 2);
    hashmap_put(hm, "three", 3);
    hashmap_put(hm, "four", 4);
    hashmap_put(hm, "five", 5);
    
    printf("one: %d\n", hashmap_get(hm, "one"));
    printf("two: %d\n", hashmap_get(hm, "two"));
    printf("three: %d\n", hashmap_get(hm, "three"));
    printf("four: %d\n", hashmap_get(hm, "four"));
    printf("five: %d\n", hashmap_get(hm, "five"));
    
    hashmap_put(hm, "three", 33);
    printf("After update - three: %d\n", hashmap_get(hm, "three"));
    
    printf("Size: %d, Capacity: %d\n", hm->size, hm->capacity);
    
    hashmap_free(hm);
    
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void** items;
    int size;
    int capacity;
} List;

List* list_new() {
    List* l = malloc(sizeof(List));
    l->capacity = 10;
    l->size = 0;
    l->items = malloc(sizeof(void*) * l->capacity);
    return l;
}

void list_append(List* l, void* item) {
    if (l->size >= l->capacity) {
        l->capacity *= 2;
        l->items = realloc(l->items, sizeof(void*) * l->capacity);
    }
    l->items[l->size] = item;
    l->size++;
}

void* list_get(List* l, int index) {
    if (index >= 0 && index < l->size) {
        return l->items[index];
    }
    return NULL;
}

void list_set(List* l, int index, void* item) {
    if (index >= 0 && index < l->size) {
        l->items[index] = item;
    }
}

int list_len(List* l) {
    return l->size;
}

void list_free(List* l) {
    free(l->items);
    free(l);
}

int main() {
    List* l = list_new();
    
    int a = 10;
    int b = 20;
    int c = 30;
    int d = 40;
    
    list_append(l, &a);
    list_append(l, &b);
    list_append(l, &c);
    list_append(l, &d);
    
    printf("List length: %d\n", list_len(l));
    printf("Item 0: %d\n", *(int*)list_get(l, 0));
    printf("Item 1: %d\n", *(int*)list_get(l, 1));
    printf("Item 2: %d\n", *(int*)list_get(l, 2));
    printf("Item 3: %d\n", *(int*)list_get(l, 3));
    
    int e = 99;
    list_set(l, 1, &e);
    printf("After set - Item 1: %d\n", *(int*)list_get(l, 1));
    
    list_free(l);
    
    return 0;
}
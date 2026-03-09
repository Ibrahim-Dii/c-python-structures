#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    char* key;
    void* value;
    struct Item* next;
} Item;

typedef struct {
    Item* head;
    Item* tail;
    int size;
} OrderedDict;

OrderedDict* dict_new() {
    OrderedDict* d = malloc(sizeof(OrderedDict));
    d->head = NULL;
    d->tail = NULL;
    d->size = 0;
    return d;
}

void dict_set(OrderedDict* d, char* key, void* value) {
    Item* current = d->head;
    while (current) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    Item* new_item = malloc(sizeof(Item));
    new_item->key = strdup(key);
    new_item->value = value;
    new_item->next = NULL;
    
    if (d->tail) {
        d->tail->next = new_item;
        d->tail = new_item;
    } else {
        d->head = new_item;
        d->tail = new_item;
    }
    d->size++;
}

void* dict_get(OrderedDict* d, char* key) {
    Item* current = d->head;
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

int dict_len(OrderedDict* d) {
    return d->size;
}

void dict_free(OrderedDict* d) {
    Item* current = d->head;
    while (current) {
        Item* temp = current;
        current = current->next;
        free(temp->key);
        free(temp);
    }
    free(d);
}

int main() {
    OrderedDict* d = dict_new();
    
    int a = 100;
    int b = 200;
    int c = 300;
    
    dict_set(d, "first", &a);
    dict_set(d, "second", &b);
    dict_set(d, "third", &c);
    
    printf("Dict size: %d\n", dict_len(d));
    printf("first: %d\n", *(int*)dict_get(d, "first"));
    printf("second: %d\n", *(int*)dict_get(d, "second"));
    printf("third: %d\n", *(int*)dict_get(d, "third"));
    
    int d_new = 999;
    dict_set(d, "second", &d_new);
    printf("After update - second: %d\n", *(int*)dict_get(d, "second"));
    
    dict_free(d);
    
    return 0;
}
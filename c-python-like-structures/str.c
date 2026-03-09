#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* data;
    int length;
} String;

String* str_new(char* s) {
    String* str = malloc(sizeof(String));
    str->length = strlen(s);
    str->data = malloc(str->length + 1);
    strcpy(str->data, s);
    return str;
}

void str_print(String* s) {
    printf("%s", s->data);
}

String* str_add(String* a, String* b) {
    char* temp = malloc(a->length + b->length + 1);
    strcpy(temp, a->data);
    strcat(temp, b->data);
    String* result = str_new(temp);
    free(temp);
    return result;
}

int str_len(String* s) {
    return s->length;
}

char str_get(String* s, int index) {
    if (index >= 0 && index < s->length) {
        return s->data[index];
    }
    return '\0';
}

void str_free(String* s) {
    free(s->data);
    free(s);
}

int main() {
    String* s1 = str_new("Hello ");
    String* s2 = str_new("World!");
    String* s3 = str_add(s1, s2);
    
    str_print(s3);
    printf("\n");
    printf("Length: %d\n", str_len(s3));
    printf("Char at 0: %c\n", str_get(s3, 0));
    printf("Char at 6: %c\n", str_get(s3, 6));
    
    str_free(s1);
    str_free(s2);
    str_free(s3);
    
    return 0;
}
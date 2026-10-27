#include <stdio.h>
#include <stdlib.h>

#define LEN_ARR 15

void dump(int* data, int* next);
void print_by_next(int* data, int* next);
void push_after(int key, int value, int* data, int* next);
int get_free(int* next);

int main() {

    int data[LEN_ARR] = {};
    int next[LEN_ARR] = {};

    for(int i = 0; i < 10; ++i) {
        data[i] = i*10;
    }

    int* tail = data + 1; // первый элемент зациклен
    int* head = data + 9;

    for(int i = 1; i < 9; ++i) {
        next[i] = i + 1;
    }
    for(int i = 10; i < LEN_ARR; ++i) {
        next[i] = -1;
    }

    int value = 35;

    push_after(30, value, data, next);
    value = 75;
    push_after(50, value, data, next);
    // printf("%d\n", get_free(next));

    dump(data, next);
    
    printf("------------\n");

    print_by_next(data, next);
    return 0;
}

void dump(int* data, int* next) {

    printf("   #:");
    for(int i = 0; i < LEN_ARR; ++i) {
        printf(" %3d", i);
    }
    putchar('\n');

    printf("data:");
    for(int i = 0; i < LEN_ARR; ++i) {
        printf(" %3d", data[i]);
    }
    putchar('\n');

    printf("next:");
    for(int i = 0; i < LEN_ARR; ++i) {
        printf(" %3d", next[i]);
    }
    putchar('\n');
}

void print_by_next(int* data, int* next) {
    int i = 1;
    while(i != 0) {
        printf("%d ", data[i]);
        i = next[i];
    }
    putchar('\n');
}

int get_free(int* next) { // TODO: сделать поиск свободного места более эффективным (см. последняя часть лекции - два списка в массиве)
    for(int i = 0; i < LEN_ARR; ++i) {
        if(next[i] == -1) {
            return i;
        }
    }
    return -1;
}

void push_after(int key, int value, int* data, int* next) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i] == key) {
            int place = get_free(next);
            next[place] = next[i];
            next[i] = place;
            data[place] = value;
            return;
        }
    }
    return;
}
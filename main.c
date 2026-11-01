#include <stdio.h>
#include <stdlib.h>

#define LEN_ARR 15
#define POISON 777

void dump(struct element* data);
void list_verify(struct element* data);
void print_by_next(struct element* data);
void push_after(int key, int value, int* data, int* next);
void push_indice(int indice, int value, int* data, int* next);
void del_after(int key, int* data, int* next);
void del_after_indice(int indice, int* data, int* next);
int get_free(int* next);

// TODO: struct (два числа: значение и индекс следующего), массив из этой struct. Новый dump.
// TODO: к struct добавить третье число - индекс предыдущего, сделать удаление с этим.
// TODO: list_verify()

struct element {
    int prev;
    int data;
    int next;
};

int main() {

    struct element data[LEN_ARR] = {};

    data[0].data = POISON;
    data[0].prev = 1;
    data[0].next = 1;

    for(int i = 1; i < LEN_ARR; ++i) {
        data[i].prev = -1;
    }

    for(int i = 1; i < 10; ++i) {
        data[i].data = 10 * i;
        data[i].prev = i - 1;
        data[i].next = i + 1;
    }
    data[9].next = 1;
    
    int value = 35;
    push_after(30, value, data);
    value = 75;
    push_after(50, value, data);
    value = 67;
    
    push_indice(7, value, data);
    /*
    value = 111;
    push_after(90, value, data, next);
    
    del_after(10, data, next);
    del_after_indice(3, data, next);
    */
    dump(data);
    
    printf("------------\n");

    print_by_next(data);
    return 0;
}

void dump(struct element* data) {
    printf("--- DUMP ---\nIndex    Prev  Data  Next\n");
    for(int i = 0; i < LEN_ARR; ++i) {
        printf(" %3d: %5d %5d %5d\n", i, data[i].prev, data[i].data, data[i].next);
    }
    putchar('\n');
}

void print_by_next(struct element* data) {
    int i = data[0].next;
    do {
        printf("%d ", data[i].data);
        i = data[i].next;
    } while(i != data[0].next);
    putchar('\n');
}

int get_free(struct element* data) { // TODO: сделать поиск свободного места более эффективным (см. последняя часть лекции - два списка в массиве)
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].prev == -1) {
            return i;
        }
    }
    printf("Array is full! No empty places. get_free function returning -1.\n");
    return -1;
}

void push_after(int key, int value, struct element* data) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i] == key) {
            int place = get_free(next);
            next[place] = next[i];
            next[i] = place;
            data[place] = value;
            return;
        }
    }
    printf("Key was not found in push_after function! Pushing was not made.\n");
    return;
}

void push_indice(int indice, int value, struct element* data) {
    int place = get_free(next);
    next[place] = next[indice - 1];
    next[indice - 1] = place;
    data[place] = value;
    return;
}

void del_after(int key, int* data, struct element* data) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i] == key) {
            int following = next[i];
            next[i] = next[following];
            next[following] = -1;
            data[following] = 0;
            return;
        }
    }
    printf("Key was not found in push_after function! Pushing was not made.\n");
    return;
}

void del_after_indice(int indice, int* data, struct element* data) {
    int following = next[indice];
    next[indice] = next[following];
    next[following] = -1;
    data[following] = 0;
    return;
}

void list_verify(struct element* data) {
    int fl1 = 0;
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].next == data[i].prev) {
            fl1 = 1;
            break;
        }
    }
    if(!fl1) {
        printf("Array does not have zero element!\n");
        dump(data);
    }
    int i = data[0].next;
    int fl = 0;
    for(i; i < LEN_ARR + 1; ) {
        printf("%d ", data[i].data);
        i = data[i].next;
        if(i == data[0].next) {
            fl = 1;
            break;
        }
    }
    if(!fl) {
        printf("Array does not cycled!\n");
        dump(data);
    }
}
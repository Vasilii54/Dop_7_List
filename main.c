#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define LEN_ARR 15
#define POISON 777

void dump(struct element* data);
void list_verify(struct element* data);

void print_by_next(struct element* data);
void print_by_prev(struct element* data);

void push_after(int key, int value, struct element* data);
void push_indice(int indice, int value, struct element* data);
// void push(int value, struct element* data)

void del_after(int key, struct element* data);
void del_after_indice(int indice, struct element* data);

int get_free(struct element* data);
void make_free_array(struct element* data);

// TODO: struct (два числа: значение и индекс следующего), массив из этой struct. Новый dump.
// TODO: к struct добавить третье число - индекс предыдущего, сделать удаление с этим.
// TODO: list_verify()
// TODO: list of free indices, first will be in data[0].prev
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

    data[9].next = 1; // закольцовка списка
    data[1].prev = 9;

    make_free_array(data);
    
    dump(data);
    
    int value = 35;
    push_after(30, value, data);
    value = 75;
    push_after(50, value, data);
    value = 67;
    
    // push_indice(7, value, data);
    
    // value = 111;
    // push_after(90, value, data);
    
    del_after(10, data);
    del_after_indice(4, data);
    
    dump(data);
    
    printf("------------\nPrinting by next: ");
    print_by_next(data);
    printf("------------\nPrinting by prev: ");
    print_by_prev(data);

    list_verify(data);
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

void print_by_prev(struct element* data) {
    int i = data[data[0].next].prev;
    do {
        printf("%d ", data[i].data);
        i = data[i].prev;
    } while(i != data[data[0].next].prev);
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

void make_free_array(struct element* data) {
    int first = get_free(data); // first - первый в физическом порядке свободный слот
    
    assert(first != -1);

    data[0].prev = first;

    int previous = first;
    for(int i = first + 1; i < LEN_ARR; ++i) {
        if(data[i].prev == -1) {
            data[previous].next = i;
            previous = i;
        }
    }
    data[previous].next = first; // закольцовываем массив свободных элементов
}

void push_after(int key, int value, struct element* data) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].data == key) {
            int place = get_free(data);

            data[place].prev = data[data[i].next].prev;
            data[data[i].next].prev = place;

            data[place].next = data[i].next;
            data[i].next = place;
            data[place].data = value;
            return;
        }
    }
    printf("Key <%d> was not found in push_after function! Pushing was not made.\n", key);
    return;
}

void push_indice(int indice, int value, struct element* data) {
    int place = get_free(data);

    data[place].prev = data[data[indice].next].prev;
    data[data[indice].next].prev = place;

    data[place].next = data[indice].next;
    data[indice].next = place;

    data[place].data = value;
    return;
}

void del_after(int key, struct element* data) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].data == key) {
            int following = data[i].next;

            data[i].next = data[following].next;
            data[data[following].next].prev = i;

            data[following].prev = -1;
            data[following].data = 0;
            return;
        }
    }
    printf("Key was not found in push_after function! Pushing was not made.\n");
    return;
}

void del_after_indice(int indice, struct element* data) {
    int following = data[indice].next;

    data[indice].next = data[following].next;
    data[data[following].next].prev = indice;

    data[following].prev = -1;
    data[following].data = 0;
    return;
}

void list_verify(struct element* data) {
    // int fl1 = 0;
    // for(int i = 0; i < LEN_ARR; ++i) {
    //     if(data[i].next == data[i].prev) {
    //         fl1 = 1;
    //         break;
    //     }
    // }
    // if(!fl1) {
    //     printf("Array does not have zero element!\n");
    //     dump(data);
    // }
    int i = data[0].next;
    int fl2 = 0;
    for(i; i < LEN_ARR + 1; ) {
        // printf("%d ", data[i].data);
        i = data[i].next;
        if(i == data[0].next) {
            fl2 = 1;
            break;
        }
    }
    if(!fl2) {
        printf("Array does not cycled by next!\n");
        dump(data);
    }
    int j = data[0].prev;
    int fl3 = 0;
    for(i; i < LEN_ARR + 1; ) {
        // printf("%d ", data[i].prev);
        i = data[i].prev;
        if(i == data[0].prev) {
            fl3 = 1;
            break;
        }
    }
    if(!fl3) {
        printf("Array does not cycled by prev!\n");
        dump(data);
    }
    // printf("List verifying has ended.\n");
}
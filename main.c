#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <time.h>

#define LEN_ARR 15
#define POISON 777

#define HEADER_FONT_SIZE 70
#define TITLE_FONT_SIZE 35

void dump(struct element* data);
void list_verify(struct element* data);

void print_by_next(struct element* data);
void print_by_prev(struct element* data);

void push_after(int key, int value, struct element* data);
void push_indice(int indice, int value, struct element* data);
void push(int value, struct element* data);

void del_after(int key, struct element* data);
void del_after_indice(int indice, struct element* data);
void del_elem(int value, struct element* data);

int get_free_first(struct element* data);
void make_free_array(struct element* data);
int get_free(struct element* data);

void write_list(FILE* list, struct element* data);
char* get_time();
void make_folder(char* ts);
FILE* get_dump_file(char* ts);
void add_picture(char* ts, struct element* data, FILE* Dump_file, const char* head);

// ABOUT: этот двусвязный список имеет только push в конец и удаление любого элемента, он не обрабатывает крайние случаи

// TODO: struct (два числа: значение и индекс следующего), массив из этой struct. Новый dump.
// TODO: к struct добавить третье число - индекс предыдущего, сделать удаление с этим.
// TODO: list_verify()
// TODO: list of free indices, first will be in data[0].prev
struct element {
    int prev;
    int data;
    int next;
};

// создать папку -> создать html -> создать картинку -> положить картинку -> закрыть html


// TODO !!!: потом рассмотреть крайние случаи: нет заполненных ячеек или нет свободных ячеек.

int main() {
    char* ts = get_time();
    make_folder(ts);
    FILE* Dump_file = get_dump_file(ts);

    struct element data[LEN_ARR] = {};
    
    add_picture(ts, data, Dump_file, "After initialisation");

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
    data[0].data = 9; // head

    data[9].next = 1; // закольцовка списка
    data[1].prev = 9;
    
    add_picture(ts, data, Dump_file, "After filling");

    make_free_array(data);
    
    add_picture(ts, data, Dump_file, "After making free array");   
    // dump(data);
    
    push(111, data);
    
    add_picture(ts, data, Dump_file, "After pushing 111");

    // push(222, data);
    // push(333, data);

    // add_picture(ts, data, Dump_file, "After pushing 222 and 333");

    // push(444, data);

    // add_picture(ts, data, Dump_file, "After pushing 444");

    // push(555, data);

    // add_picture(ts, data, Dump_file, "After pushing 555");

    // push(777, data);

    // add_picture(ts, data, Dump_file, "After pushing 777");

    // push(888, data);

    // add_picture(ts, data, Dump_file, "After pushing 888");

    // push(999, data);

    // add_picture(ts, data, Dump_file, "After pushing 999");

    // int value = 35;
    // push_after(30, value, data);
    // value = 75;
    // push_after(50, value, data);
    // value = 67; 
    // push_indice(7, value, data);
    // value = 111;
    // push_after(90, value, data);
    // del_after(10, data);
    // del_after_indice(4, data);
    
    // list_verify(data); // потом переделать   
    // dump(data);
    // printf("------------\nPrinting by next: ");
    // print_by_next(data);
    // printf("------------\nPrinting by prev: ");
    // print_by_prev(data);

    // del_elem(40, data);
    // add_picture(ts, data, Dump_file, "After deleting 40");
    del_elem(111, data);
    for(int i = 1; i < 10; ++i) {
        del_elem(i*10, data);
        add_picture(ts, data, Dump_file, "After deleting element");
    }
    for(int i = 1; i < 6; ++i) {
        del_elem(i*111, data);
        add_picture(ts, data, Dump_file, "After deleting element");
    }
    del_elem(1000, data);

    free(ts);
    fclose(Dump_file);
    return 0;
}

void write_list(FILE* list, struct element* data) {
    fprintf(list, "// Auto generated code\n");
    fprintf(list, "digraph G{\n");  

    // fprintf(list, "size=\"6.7,15\";\n"); // позволяет задать ширину картинке. Может быть полезно для печати, но урезает качество
    
    fprintf(list, "rankdir=LR;\n"); // задаёт ориенацию графа слева направо
    fprintf(list, "node[color=\"red\",fontsize=14];\n"); // задаёт вид вершин по умолчанию
    fprintf(list, "edge[color=\"darkgreen\",fontcolor=\"blue\",fontsize=12];\n\n"); // задаёт вид рёбер по умолчанию
    
    // нулевая вершина особенная, служебная. Покрасим её иначе:
    fprintf(list, "node_%d [shape=Mrecord, color=\"#ccd30b\", label=\"<prev> %d | <data> %d | <next> %d\"];\n", 0, data[0].prev, data[0].data, data[0].next);

    for(int i = 1; i < LEN_ARR; ++i) { // создание многосекционных узлов
        char color[8] = "";
        if(data[i].prev == -1) { // цвета вершин
            strcpy(color, "#ea0d0d");
        } else {
            strcpy(color, "#06b106");
        }
        fprintf(list, "node_%d [shape=Mrecord, color = \"%s\", label=\"<prev> %d | <data> %d | <next> %d\"];\n", i, color, data[i].prev, data[i].data, data[i].next);
    }

    // индексы списка
    fprintf(list, "{\nnode[shape=plaintext];\nedge[color=white];\n");
    for(int i = 0; i < LEN_ARR - 1; ++i) {
        fprintf(list, "%d -> %d [weight=777]\n", i, i + 1); // УВЕЛИЧЕНИЕ ВЕСА МЕЖДУ ПОСЛЕДОВАТЕЛЬНЫМИ НОМЕРАМИ
    }
    
    // for(int i = 0; i < LEN_ARR - 1; ++i) { // невидимые и очень тяжёлые связи между вершинами
    //     fprintf(list, "node_%d -> node_%d [weight=777]\n", i, i + 1);
    // }

    fprintf(list, "}\n");
    for(int i = 0; i < LEN_ARR; ++i) { // теперь каждая вершина будет под своим индексом
        fprintf(list, "{ rank = same; %d; node_%d; }\n", i, i);
    }

    // ВСЕ СВЯЗИ НИЖЕ НЕ ИМЕЮТ ВЕСА
    for(int i = 0; i < LEN_ARR; ++i) { // создание связей между узлами
        if(data[i].prev == -1 && data[i].next != -1) {
            fprintf(list, "node_%d:<next> -> node_%d:<next>[constraint=false, color=\"#e11c54\"];\n", i, data[i].next);
        } else if(data[i].prev != -1 && data[i].next != -1) {
            fprintf(list, "node_%d:<prev> -> node_%d:<prev>[constraint=false, style=\"dashed\",color=\"#1757d6\"];\n", i, data[i].prev); // constraint=false -> ребро не имеет веса
            fprintf(list, "node_%d:<next> -> node_%d:<next>[constraint=false, color=\"#0ac350\"];\n", i, data[i].next);    
        }
    }
    // head
    if(data[0].data != -1) fprintf(list, "node_0:<data> -> node_%d[style=\"bold\",color=\"#0cd7c6\"];\n", data[0].data); // связь от data[0].data к head

    fprintf(list, "}\n");
    fclose(list);
}

char* get_time() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    char* ts = (char*)calloc(64, 1);
    assert(ts != NULL);
    strftime(ts, 64, "%Y-%m-%d_%H-%M-%S", tm);
    return ts;
}

void make_folder(char* ts) {
    char* first_buff = (char*)calloc(150, 1);
    assert(first_buff != NULL);
    sprintf(first_buff, "mkdir \"C:/Users/erm-v/Documents/Programming_meow"
        "/First_semester/DOPY_DEDA/Dop_7_List/Dumps/Dump_%s\"", ts);
    system(first_buff);
    free(first_buff);
}

FILE* get_dump_file(char* ts) {
    char* relative_path = (char*)calloc(150, 1);
    assert(relative_path != NULL);
    sprintf(relative_path, "./Dumps/Dump_%s/Dump_%s.html", ts, ts);
    FILE* Dump_file = fopen(relative_path, "w");
    

    // fprintf(Dump_file, "<pre>\nГРАФИЧЕСКИЙ ДАМП ДВУСВЯЗНОГО СПИСКА\n");
    fprintf(Dump_file, "<pre>\n<p style=\"font-size: %dpx;\">ГРАФИЧЕСКИЙ ДАМП ДВУСВЯЗНОГО СПИСКА</p>\n", HEADER_FONT_SIZE);

    free(relative_path);
    return Dump_file;
}

void add_picture(char* ts, struct element* data, FILE* Dump_file, const char* head) {
    static int counter = 0;
    counter++;

    char name[] = "list.dot";
    FILE* list = fopen(name, "w");

    write_list(list, data);

    char* buff = (char*)calloc(300, 1);
    sprintf(buff, "dot -Tpng %s -o output_%s_%d.png && move ./output_%s_%d.png ./Dumps/Dump_%s/output_%s_%d.png >nul && del %s", 
                           name,     ts, counter,                   ts, counter,           ts,        ts, counter,        name);
    // вариант ниже не удаляет list.dot, нужен для отладки
    // sprintf(buff, "dot -Tpng %s -o output_%s_%d.png && move ./output_%s_%d.png ./Dumps/Dump_%s/output_%s_%d.png >nul", 
    //                     name,     ts, counter,                   ts, counter,           ts,        ts, counter);
    
    // printf("<%s>\n", buff);
    system(buff);
    fprintf(Dump_file, "<p style=\"font-size: %dpx;\">%s</p>", TITLE_FONT_SIZE, head);
    fprintf(Dump_file, "<img src = \"output_%s_%d.png\">\n\n<hr>\n\n", ts, counter);
    return;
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
    int i = data[0].data;
    do {
        printf("%d ", data[i].data);
        i = data[i].prev;
    } while(i != data[data[0].next].prev);
    putchar('\n');
}

int get_free_first(struct element* data) { 
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].prev == -1) {
            return i;
        }
    }
    printf("Array is full! No empty places. get_free function returning -1.\n");
    return -1;
}

void make_free_array(struct element* data) {
    int first = get_free_first(data); // first - первый в физическом порядке свободный слот
    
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

int get_free(struct element* data) {
    if(data[0].prev == -1) {
        printf("Space has ended! List is full, get_free func returned -1.\n");
        return -1;
    }
    // int res = data[0].prev;
    int res = data[data[0].prev].next;
    data[data[0].prev].next = data[res].next;
    return res;
}

void push_after(int key, int value, struct element* data) { // REMAKE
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

void push(int value, struct element* data) {
    int place = get_free(data);
    
    if(place == -1) {
        printf("Space has ended. Pushing of element %d was not made.\n", value);
        return;
    }
    if(place == data[0].prev) {
        data[0].prev = -1;
    }

    int i = data[0].data; // data[0].data == head
    data[0].data = place;

    data[data[0].next].prev = place;

    data[place].prev = i;
    data[place].next = data[0].next; // ... = tail
    
    data[i].next = place;
    data[place].data = value;
    
    return;
}

void push_in_free(int place, struct element* data) {
    data[place].next = data[data[0].prev].next;
    data[data[0].prev].next = place;
    return;
}

void push_indice(int indice, int value, struct element* data) { // REMAKE
    int place = get_free(data);

    data[place].prev = data[data[indice].next].prev;
    data[data[indice].next].prev = place;

    data[place].next = data[indice].next;
    data[indice].next = place;

    data[place].data = value;
    return;
}

void del_elem(int value, struct element* data) {
    for(int i = 0; i < LEN_ARR; ++i) {
        if(data[i].data == value) {
            if(i == data[0].next) {
                data[0].next = data[i].next;
            }
            if(i == data[0].data) {
                if(data[i].prev != i) {
                    data[0].data = data[i].prev;
                } else {
                    data[0].data = -1;
                    data[0].next = -1;
                }
            }

            data[data[i].prev].next = data[i].next;
            data[data[i].next].prev = data[i].prev;
            
            data[i].prev = -1; 
            data[i].data = 0;
            
            push_in_free(i, data);
            return;
        }
    }
    printf("Element %d was not found! Deleting was not made.\n", value);
}

void del_after(int key, struct element* data) { // REMAKE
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

void del_after_indice(int indice, struct element* data) { // REMAKE
    int following = data[indice].next;

    data[indice].next = data[following].next;
    data[data[following].next].prev = indice;

    data[following].prev = -1;
    data[following].data = 0;
    return;
}

void list_verify(struct element* data) { // REMAKE LATER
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

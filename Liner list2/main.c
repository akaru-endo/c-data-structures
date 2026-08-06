#include <stdio.h>
#include <stdlib.h>

typedef struct lst{
    char item;
    struct lst *next;

}List;

List* newnode(){
    List *p;
    p = (List *)malloc(sizeof(List));
    p->next = NULL;
    return p;
}

void add(List *p, char c){
    while(p->next != NULL){
        p = p->next;
    }
    p->item = c;
    p->next = newnode();
}

void show(List * p){
    while(p->next != NULL){
        printf("%c\n", p->item);
        p = p->next;
    }
}

int main(){
    List *pointer;
    pointer = newnode();
    add(pointer, 'a');
    add(pointer, 'b');
    add(pointer, 'c');
    show(pointer);

    return 0;
}
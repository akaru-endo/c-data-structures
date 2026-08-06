#include <stdio.h>
#include <stdlib.h>

typedef struct node *link;

struct node{
    int item;
    struct node *next;

};

void makeList(link top, int n);
void printList(char *msg, link top);

int main(int argc, char *argv[]){
    link top0 = malloc(sizeof(struct node));
    link top1, top2;

    if(top0 == NULL){
        return 1;
    }
    top0->item = 1;
    top0->next = NULL;

    makeList(top0, 4);
    printList("(2)", top0);
}

void makeList(link top, int n){
    link x = top;
    int s = 2;

    while(s <= n){
        link p = malloc(sizeof(struct node));
        p->item = s;
        p->next = NULL;
        x->next = p;
        x = p;
        s++;
    }
}

void printList(char *msg, link top){
    link p = top;
    while(p != NULL){
       printf("%d\n",p->item);
       p = p->next; 
    }
}
#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node *next;
};

struct node* create_node(int data){
    struct node* new_node = malloc(sizeof(struct node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void append(struct node** head_ref, int data){
    struct node* new_node = create_node(data);
    struct node* current = *head_ref;

    if(current == NULL){
        *head_ref = new_node;
        return;
    }

    while(current->next != NULL){
        current = current->next;
    }

    current->next = new_node;
}

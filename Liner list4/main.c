#include <stdio.h>
#include <stdlib.h>

typedef struct node{
     int value;
     struct node *next;

}Node;

static Node *create_node(int value){
    Node *node = malloc(sizeof *node);

    if(node == NULL){
        return NULL;
    }

    node->value = value;
    node->next = NULL;

    return node;
}

Node *push_front(Node *head, int value){
    Node *new = create_node(value);

    if(new == NULL){
        return head;
    }

    new->next = head;
    return new;
}

void print_list(const Node *head){
    const Node *p = head;

    while(p != NULL){
        printf("%d\n", p->value);
        p = p->next;
    }
}

int main(int argc, char *argv[]){
    
    Node *head = NULL;

    head = push_front(head, 5);
    head = push_front(head, 6);

    print_list(head);

    while(head != NULL){
        Node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
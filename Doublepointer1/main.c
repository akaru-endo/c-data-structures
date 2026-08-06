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

int push_front(Node **head, int value){
    Node *new = create_node(value);

    if(new == NULL){
        return 0;
    }

    new->next = *head;
    *head = new;

    return 1;
}

void print_list(const Node *head){
    const Node *p = head;

    while(p != NULL){
        printf("%d\n", p->value);
        p = p->next;
    }
}

int insert_sorted(Node **head, int value){
    Node **link = head;

    while(*link != NULL && (*link)->value < value){
        link = &(*link)->next;
    }

    Node *node = create_node(value);

    if(node == NULL){
        return 0;
    }

    node->next = *link;
    *link = node;

    return 1;
}

int remove_value(Node **head, int value){
    Node **link = head;

    while(*link != NULL && (*link)->value != value){
        link = &(*link)->next;
    }

    if(*link == NULL){
        return 0;
    }

    Node *target = *link;
    *link = target->next;
    free(target);

    return 1;
}

int main(int argc, char *argv[]) {
    // 1. リストの先頭ポインタを初期化
    Node *head = NULL;

    printf("--- 1. push_front で先頭に追加 ---\n");
    push_front(&head, 10);
    push_front(&head, 30);
    print_list(head); // 30, 10 の順に表示

    printf("\n--- 2. insert_sorted で昇順になるように挿入 ---\n");
    insert_sorted(&head, 20); // 10 と 30 の間に入る
    insert_sorted(&head, 5);  // 先頭 (10の前) に入る
    insert_sorted(&head, 40); // 末尾 (30の後) に入る
    print_list(head); // 5, 30, 20, 10, 40 の順（※元の30, 10の並びの間に挿入されます）

    printf("\n--- 3. remove_value で 20 を削除 ---\n");
    if (remove_value(&head, 20)) {
        printf("20 を削除しました。\n");
    } else {
        printf("20 は見つかりませんでした。\n");
    }
    print_list(head);

    printf("\n--- 4. 存在しない値 99 の削除テスト ---\n");
    if (remove_value(&head, 99)) {
        printf("99 を削除しました。\n");
    } else {
        printf("99 は見つかりませんでした（正常）。\n");
    }

    // 5. 後片付け（メモリの解放）
    // すべてのノードを削除するまで remove_value を繰り返すのが一番楽です
    while (head != NULL) {
        remove_value(&head, head->value);
    }

    printf("\nすべてのメモリを解放しました。\n");
    return 0;
}
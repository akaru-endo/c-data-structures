#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
}TreeNode;

TreeNode *bst_search(TreeNode *root, int value){
    TreeNode *p = root;

    while(p != NULL){
        if(value < p->value){
            p = p->left;
        } else if(value > p->value){
            p = p->right;
        }else{
            printf("結果%d\n", p->value);
            return p;
        }
    }

    return NULL;
}

static TreeNode *create_tree_node(int value){
    TreeNode *node = malloc(sizeof *node);

    if(node == NULL){
        return NULL;

    }

    node->value = value;
    node->left = NULL;
    node->right = NULL;

    return node;
}

int bst_insert(TreeNode **root, int value){
    TreeNode **link = root;

    while(*link != NULL){
        if(value < (*link)->value){
            link = &(*link)->left;
        }else if(value > (*link)->value){
            link = &(*link)->right;
        }else{
            return 0;
        }
    }

    TreeNode *node = create_tree_node(value);

    if (node == NULL){
        return 0;
    }

    *link = node;

    return 1;
}

static TreeNode *detach_min(TreeNode **root){
    TreeNode **link = root;

    while((*link)->left != NULL){
        link = &(*link)->left;
    }
    TreeNode *min_node = *link;

    *link = min_node->right;

    return min_node;
}

int bst_delete(TreeNode **root, int value){
    TreeNode **link = root;

    while(*link != NULL && (*link)->value != value){
        if(value < (*link)->value){
            link = &(*link)->left;
        }else{
            link = &(*link)->right;
        }
    }

    if(*link == NULL){
        return 0;
    }

    TreeNode *target = *link;

    if(target->left == NULL){
        *link = target->right;
    }else if(target->right == NULL){
        *link = target->left;
    }else{
        TreeNode *successor = detach_min(&target->right);

        successor->left = target->left;
        successor->right = target->right;

        *link = successor;
    }

    free(target);

    return 1;
}

void bst_print(TreeNode *root){
    if(root == NULL){
        return;
    }

    bst_print(root->left);
    printf("%d\n",root->value);
    bst_print(root->right);
}





int main(int argc, char *argv[]){
    TreeNode *root = NULL;

    int result = bst_insert(&root, 20);
    if (result == 1) {
        printf("成功\n");
    } else {
        printf("失敗\n");
    }

    int val;

    while(1){
        printf("追加したい値を入力:");
        if(scanf("%d", &val) != 1){
            printf("入力終了\n\n");
            break;
        }
        bst_insert(&root, val);
    }
    //bst_insert(&root, 10);
    //bst_insert(&root, 30);
    bst_search(root, 20);
    int re = bst_delete(&root, 20);
    if (re == 1) {
        printf("成功\n");
    } else {
        printf("失敗\n");
    }

    bst_print(root);


    return 0;
}
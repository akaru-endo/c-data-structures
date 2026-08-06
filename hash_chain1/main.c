#include <stdio.h>
#include <stdlib.h>

size_t hash_int(char key, size_t table_size){
    return (size_t)key % table_size;
}

typedef struct HashNode{
    int key;
    int value;
    struct HashNode *next;
}HashNode;

typedef struct{
    HashNode **buckets;
    size_t size;

}HashTable;

int hash_table_init(HashTable *table, size_t size){
    table->buckets = calloc(size, sizeof *table->buckets);

    if(table->buckets == NULL){
        return 0;
    }

    table->size = size;

    return 1;
}

HashNode *hash_find(HashTable *table, int key){
    size_t index = hash_int(key, table->size);
    HashNode *p = table->buckets[index];

    while(p != NULL){
        if(p->key == key){
            return p;
        }

        p = p->next;
    }

    return NULL;
}

int hash_insert(HashTable *table, int key, int value){
    size_t index = hash_int(key, table->size);
    HashNode *p = table->buckets[index];

    while(p != NULL){
        if(p->key == key){
            p->value = value;
            return 1;
        }

        p = p->next;
    }

    HashNode *node = malloc(sizeof *node);

    if(node == NULL){
        return 0;
    }

    node->key = key;
    node->value = value;

    node->next = table->buckets[index];
    table->buckets[index] = node;

    return 1;
}

int hash_remove(HashTable *table, int key){
    size_t index = hash_int(key, table->size);

    HashNode **link = &table->buckets[index];

    while(*link != NULL && (*link)->key != key){
        link = &(*link)->next;

    }
    if(*link == NULL){
        return 0;
    }

    HashNode *target = *link;
    *link = target->next;
    free(target);

    return 1;
}

void hash_table_destroy(HashTable *table){
    for(size_t i = 0; i < table->size; i++){
        HashNode *p = table->buckets[i];

        while(p != NULL){
            HashNode *next = p->next;
            free(p);
            p = next;
        }
    }

    free(table->buckets);

    table->buckets = NULL;
    table->size = 0;
}
#include <stdio.h>
#include <stdlib.h>

size_t hash_int(char key, size_t table_size){
    return (size_t)key % table_size;
}


typedef enum {
    BUCKET_EMPTY,
    BUCKET_USED,
    BUCKET_DELETED
}BucketState;

typedef struct{
    BucketState state;
    int key;
    int value;

}OpenBucket;

size_t probe_index(size_t start , size_t step, size_t table_size){
    return (start + step) % table_size;
}

OpenBucket *open_find(OpenBucket table[],
size_t table_size,
int key){
    size_t start = hash_int(key, table_size);
    for(size_t step = 0; step < table_size; step++){
        size_t index = probe_index(start, step, table_size);
        if(table[index].state == BUCKET_EMPTY){
            retrun NULL;
        }
        if(table[index].state == BUCKET_USED &&
           table[index].key == key){
            return &table[index];
        }
    }
    return NULL;

}
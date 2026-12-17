#ifndef BLOCKLIST_H
#define BLOCKLIST_H


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>



typedef struct enum {
     BLOCK_CAT_NONE= 0,
     BLOCK_CAT_ADS,
     BLOCK_CAT_TELEMETRY,
     BLOCK_CAT_EXFIL

} block_category_t;


typedef struct block_node {
     char *domain;
     block_category_t category;
     struct block_node *next;

}block_node_t;

typedef struct {
     size_t bucket_count;
     size_t entry_count;
     block_node_t **buckets;

} blocklist_t;

bool blocklist_create ();
bool blocklist_add ();
bool blocklist_check();
bool blocklist_destroy();







#endif




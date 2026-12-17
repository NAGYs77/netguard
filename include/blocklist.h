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

blocklist_t *blocklist_create (size_t bucket_count);
bool blocklist_add (blocklist_t *list, const char *target,block_category_t cat);
bool blocklist_check(const blocklist_t *list, const char *domain, block_category_t *out_cat);
bool blocklist_destroy(blocklist_t *list);







#endif




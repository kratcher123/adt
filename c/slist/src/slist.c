/*
 * slist.c - SList ADT implementation (STUB).
 *
 * Every function below compiles but does no real work, so the test harness
 * builds and then fails. Replace each stub body with a real implementation
 * until `make test` passes.
 *
 * Define the node and list types here. A common choice:
 *
 *     typedef struct Node {
 *         void        *item;
 *         struct Node *next;
 *     } Node;
 *
 *     struct SList {
 *         Node  *head;   first node, or NULL when empty
 *         Node  *tail;   last node, so push_back and back are O(1)
 *         size_t size;   so size is O(1)
 *     };
 *
 * Invariants to keep after every operation:
 *   - size == 0  <=>  head == NULL  <=>  tail == NULL
 *   - tail->next == NULL
 *   - following next from head reaches tail after size - 1 steps
 *
 * Callers never see these definitions, so you can change them without
 * changing slist.h or the tests.
 */
 
#include "slist.h"

#include <stdlib.h>


typedef struct Node {
    void        *item;   /* the caller's pointer; we never free it */
    struct Node *next;   /* next node, or NULL at the end */
} Node;

struct SList {
    Node  *head;   /* first node, or NULL when empty */
    Node  *tail;   /* last node, so push_back is O(1) */
    size_t size;
};
/* TODO: define Node and struct SList. */
        
/* ---- lifecycle ---------------------------------------------------------- */

SList *slist_create(void)
{
    SList *l = malloc(sizeof *l);
    if (l == NULL)
        return NULL;          /* contract: NULL if allocation fails */
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
    return l;
}
void slist_destroy(SList *l)
{
    if (l == NULL)
        return;
    Node *node = l->head;
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    free(l);
}

/* ---- adding ------------------------------------------------------------- */


    /* TODO */
SListStatus slist_push_front(SList *l, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;      

    Node *n = malloc(sizeof *n);   
    if (n == NULL)
        return SLIST_ERR_NOMEM;     

    n->item = item;                 
    n->next = l->head;              
    l->head = n;                    

    if (l->tail == NULL)            
        l->tail = n;

    l->size++;                      
    return SLIST_OK;
}


SListStatus slist_push_back(SList *l, void *item)
{
    if (l == NULL)
        return SLIST_ERR_NULL;      

    Node *n = malloc(sizeof *n);    
    if (n == NULL)
        return SLIST_ERR_NOMEM;    

    n->item = item;                 
    n->next = NULL;                 

    if (l->tail == NULL)            
        l->head = n;
    else                            
        l->tail->next = n;

    l->tail = n;                   
    l->size++;                      
    return SLIST_OK;
}

SListStatus slist_insert(SList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- removing ----------------------------------------------------------- */

SListStatus slist_pop_front(SList *l, void **out)
{
    if (l == NULL || out == NULL)
        return SLIST_ERR_NULL;      /* 1. need a list and somewhere to write */
    if (l->head == NULL)
        return SLIST_ERR_EMPTY;     /* 2. nothing to pop; *out left unchanged */

    Node *n = l->head;              /* 3. remember the first node */
    *out = n->item;                 /* 4. hand its item to the caller */
    l->head = n->next;              /* 5. second node becomes the head */

    if (l->head == NULL)            /* 6. that was the only node... */
        l->tail = NULL;             /*    ...so the list is now empty */

    free(n);                        /* 7. free the node, NOT the item */
    l->size--;
    return SLIST_OK;
}

SListStatus slist_pop_back(SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_remove(SList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

void slist_clear(SList *l)
{
    /* TODO */
    (void)l;
}

/* ---- reading and replacing ---------------------------------------------- */

SListStatus slist_front(const SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_back(const SList *l, void **out)
{
    /* TODO */
    (void)l;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_get(const SList *l, size_t index, void **out)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)out;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_set(SList *l, size_t index, void *item)
{
    /* TODO */
    (void)l;
    (void)index;
    (void)item;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

/* ---- searching and traversal -------------------------------------------- */

SListStatus slist_find(const SList *l, const void *key, SListCompare cmp,
                       size_t *index)
{
    /* TODO */
    (void)l;
    (void)key;
    (void)cmp;
    (void)index;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

SListStatus slist_foreach(const SList *l, SListVisit visit, void *ctx)
{
    /* TODO */
    (void)l;
    (void)visit;
    (void)ctx;
    return SLIST_ERR_NOT_IMPLEMENTED;
}

void slist_reverse(SList *l)
{
    /* TODO: reverse the links in place; remember to update head and tail. */
    (void)l;
}

/* ---- size --------------------------------------------------------------- */

size_t slist_size(const SList *l)
{
    return l == NULL ? 0 : l->size;
}

bool slist_is_empty(const SList *l)
{
    return slist_size(l) == 0;
}
